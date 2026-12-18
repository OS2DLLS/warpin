/*
 * wic-linux: a small Linux command-line front end for WarpIN's own archive
 * backend (WIArchiveRW).  It produces real .wpi files with the same structures
 * and compression as wic.exe, without requiring an OS/2 host.
 *
 * Usage:
 *   wic-linux OUTPUT.wpi -c DIR -s SCRIPT.wis [-a PKG] [-n NAME] [mask ...]
 */

#include <cppbase/bs_base.h>
#include <cppbase/bs_list.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fnmatch.h>
#include <wiarchive/wiarchive.h>
#include <string>
#include <vector>

static void usage(const char *program)
{
    std::fprintf(stderr,
        "Usage: %s OUTPUT.wpi -c DIR -s SCRIPT.wis [-a PKG] [-n NAME] [-x TOPDIR] [-q] [mask ...]\n",
        program);
}

static std::string slashes(const std::string &value)
{
    std::string result = value;
    for (std::size_t i = 0; i < result.size(); ++i)
        if (result[i] == '/')
            result[i] = '\\';
    return result;
}

static void collect(const std::string &base, const std::string &relative,
                    const std::vector<std::string> &masks,
                    const std::vector<std::string> &excludes,
                    std::vector<std::pair<std::string, std::string> > &files)
{
    const std::string directory = relative.empty() ? base : base + "/" + relative;
    DIR *handle = opendir(directory.c_str());
    if (!handle)
        return;
    struct dirent *entry;
    while ((entry = readdir(handle)) != 0)
    {
        const std::string name(entry->d_name);
        if (name == "." || name == "..")
            continue;
        const std::string rel = relative.empty() ? name : relative + "/" + name;
        const std::string top = rel.substr(0, rel.find('/'));
        bool excluded = false;
        for (std::size_t i = 0; i < excludes.size(); ++i)
            if (top == excludes[i])
                excluded = true;
        if (excluded)
            continue;
        const std::string full = base + "/" + rel;
        if (entry->d_type == DT_DIR)
        {
            collect(base, rel, masks, excludes, files);
        }
        else if (entry->d_type == DT_REG || entry->d_type == DT_UNKNOWN)
        {
            for (std::size_t i = 0; i < masks.size(); ++i)
            {
                if (fnmatch(masks[i].c_str(), name.c_str(), FNM_PATHNAME) == 0 ||
                    fnmatch(masks[i].c_str(), rel.c_str(), FNM_PATHNAME) == 0)
                {
                    files.push_back(std::make_pair(slashes(rel), full));
                    break;
                }
            }
        }
    }
    closedir(handle);
}

static char *read_script(const char *path, unsigned long &length)
{
    std::FILE *file = std::fopen(path, "rb");
    if (!file)
        return 0;
    std::fseek(file, 0, SEEK_END);
    const long size = std::ftell(file);
    std::fseek(file, 0, SEEK_SET);
    char *buffer = (char *)std::malloc((std::size_t)size + 1);
    if (!buffer || std::fread(buffer, 1, (std::size_t)size, file) != (std::size_t)size)
    {
        std::free(buffer);
        std::fclose(file);
        return 0;
    }
    buffer[size] = '\0';

    // WarpIN scripts conventionally use CRLF; normalize lone LF so the parser
    // sees the same line endings as wic.exe-produced archives.
    std::string normalized;
    normalized.reserve((std::size_t)size + 16);
    for (long i = 0; i < size; ++i)
    {
        if (buffer[i] == '\n' && (i == 0 || buffer[i - 1] != '\r'))
            normalized += '\r';
        normalized += buffer[i];
    }
    std::free(buffer);
    buffer = (char *)std::malloc(normalized.size() + 1);
    if (!buffer)
    {
        std::fclose(file);
        return 0;
    }
    std::memcpy(buffer, normalized.c_str(), normalized.size() + 1);
    std::fclose(file);
    length = (unsigned long)normalized.size() + 1;
    return buffer;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        usage(argv[0]);
        return 2;
    }
    const std::string output(argv[1]);
    std::string base(".");
    std::string script_path;
    std::string package_name("Vacuum");
    short package = 1;
    bool quiet = false;
    std::vector<std::string> masks;
    std::vector<std::string> excludes;

    for (int i = 2; i < argc; ++i)
    {
        const std::string arg(argv[i]);
        if (arg == "-c" && i + 1 < argc)
            base = argv[++i];
        else if (arg == "-s" && i + 1 < argc)
            script_path = argv[++i];
        else if (arg == "-n" && i + 1 < argc)
            package_name = argv[++i];
        else if (arg == "-a" && i + 1 < argc)
            package = (short)std::atoi(argv[++i]);
        else if (arg == "-q")
            quiet = true;
        else if (arg == "-x" && i + 1 < argc)
            excludes.push_back(argv[++i]);
        else if (arg == "-h" || arg == "--help")
        {
            usage(argv[0]);
            return 0;
        }
        else
            masks.push_back(arg);
    }
    if (script_path.empty())
    {
        std::fprintf(stderr, "wic-linux: -s SCRIPT.wis is required\n");
        return 2;
    }
    if (masks.empty())
        masks.push_back("*");

    unsigned long script_length = 0;
    char *script = read_script(script_path.c_str(), script_length);
    if (!script)
    {
        std::fprintf(stderr, "wic-linux: cannot read script %s\n", script_path.c_str());
        return 1;
    }
    if (script_length > 0xFFFF)
    {
        std::fprintf(stderr, "wic-linux: script exceeds 64 KiB\n");
        std::free(script);
        return 1;
    }

    std::vector<std::pair<std::string, std::string> > files;
    collect(base, "", masks, excludes, files);

    WIArchiveRW archive;
    int rc = archive.Open(output.c_str(), 1);
    if (rc)
    {
        std::fprintf(stderr, "wic-linux: cannot create %s (error %d)\n", output.c_str(), rc);
        std::free(script);
        return 1;
    }

    WIArcHeader header;
    std::memset(&header, 0, sizeof(header));
    std::strcpy(header.szAppName, "WIC Linux (WarpIN backend)");
    std::strcpy(header.szDeveloper, "OS/2 DLL workspace");
    std::strcpy(header.szInternetAddr, "https://github.com/OS2DLLS");
    header.sAppRevision = 1;
    archive.setArcHeader(header);
    archive.setPackage(package, package_name.c_str());
    archive.setScript(script);

    for (std::size_t i = 0; i < files.size(); ++i)
        archive.add(files[i].second.c_str(), files[i].first.c_str(), package);

    rc = archive.Close();
    std::free(script);
    if (rc)
    {
        std::fprintf(stderr, "wic-linux: archive update failed (error %d)\n", rc);
        return 1;
    }
    if (!quiet)
        std::printf("wic-linux: %s: %d files, package %d\n",
                    output.c_str(), (int)files.size(), (int)package);
    return 0;
}
