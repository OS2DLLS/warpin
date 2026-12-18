#pragma once

// Minimal compatibility layer for WarpIN's cppbase dependency.
// The original cppbase is an OS/2 helper library; only these few pieces are
// used by the WIArchive backend.
typedef int BSClassID;
const int STORE = 1;

#ifndef XWPENTRY
    #define XWPENTRY
#endif
#ifndef _Export
    #define _Export
#endif
#ifndef TRUE
    #define TRUE 1
#endif
#ifndef FALSE
    #define FALSE 0
#endif

#include <cstddef>
#include <cctype>
#include <cstring>
#include <strings.h>

typedef unsigned long ULONG;

inline int stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
inline int memicmp(const void *a, const void *b, std::size_t length)
{
    const unsigned char *left = (const unsigned char *)a;
    const unsigned char *right = (const unsigned char *)b;
    for (std::size_t i = 0; i < length; ++i)
    {
        const int diff = std::tolower(left[i]) - std::tolower(right[i]);
        if (diff)
            return diff;
    }
    return 0;
}

class BSRoot
{
    public:
        explicit BSRoot(BSClassID id = 0) : _bsClassID(id) {}
        virtual ~BSRoot() {}
        BSClassID _bsClassID;
};

#define DECLARE_CLASS(cls) static BSClassID t##cls
#define DEFINE_CLASS(cls, base) BSClassID cls::t##cls = 0
