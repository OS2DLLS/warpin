
/*
 *@@sourcefile wiarchiverw.cpp:
 *      this has the WIArchiveRW class, derived from
 *      WIArchive, for both compression and decompression.
 *
 *@@header "wiarchive/wiarchive.h"
 *@@added V0.9.14 (2001-07-24) [umoeller]
 */

/*
 *
 *  This file Copyright (C) 1998-2021 Jens B„ckman, Ulrich M”ller.
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, in version 2 as it comes in the COPYING
 *  file of this distribution.
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 */

#include <io.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/utime.h>

#include <stdio.h>
#include <limits.h>
#include <time.h>               // needed for WIFileHeader
#include <limits.h>
#include <time.h>               // needed for WIFileHeader

// the following is required for VAC++
#ifdef __IBMCPP__
#include <direct.h>
#endif

#ifdef __DEBUG__
    #include <os2.h>            // otherwise pmpf won't work V0.9.14 (2001-07-24) [umoeller]
#endif

#include "setup.h"              // added V0.9.2 (2000-03-15) [umoeller]

#include "libbz2/bzlib.h"

#include "cppbase/bs_base.h"
#include "cppbase/bs_list.h"

#define WIARCHIVE_INTERNAL
#include "wiarchive/wiarchive.h"

#pragma hdrstop

DEFINE_CLASS(WIArchiveRW, WIArchive);

/* ******************************************************************
 *
 *  WIArchiveRW
 *
 ********************************************************************/

/*
 *@@ WIArchiveRW:
 *
 */

WIArchiveRW::WIArchiveRW()
    : WIArchive(),
      _ToDoList(STORE)
{
    _fOpenForReadOnly = 0;
    _hfOldArchive = -1;
    _TempArchiveName[0] = 0;
}

/*
 *@@ ~WIArchiveRW:
 *
 */

WIArchiveRW::~WIArchiveRW()
{
    _ToDoList.clear();
    closeAbort();
}

/*
 *@@ OpenTemp:
 *      creates a temporary archive filename and opens it.
 *
 *      Returns a C-library file or NULL on errors.
 *
 *@@changed V0.9.6 (2000-11-23) [umoeller]: now also storing temp file in member data
 *@@changed V0.9.13 (2001-06-23) [paperino]: adjustments for stub support
 */

int WIArchiveRW::OpenTemp(const char *filename)  // in: archive file name
{
    char    TempName[MAXPATHLEN];
    char    *cp;

    strcpy (TempName, filename);
    cp = strrchr(TempName, '\\');
    if (cp == NULL)
    {
        if (TempName[1] == ':')
            cp = &TempName[2];
        else
            cp = TempName;
    }
    else
        cp++;
    strcpy (cp, "_witemp_");

    int hfTempFile = open(TempName,
                          O_CREAT | O_RDWR | O_TRUNC | O_BINARY,
                          S_IREAD | S_IWRITE);
    if (hfTempFile != -1)
    {
        // opening of the temporary file went fine, say that we use it
        strcpy(_TempArchiveName, TempName);
    }

    return (hfTempFile);
}

/*
 *@@ WriteChecked:
 *      wrapper around write() from the C runtime which
 *      checks if the write was successful and returns
 *      0 (NO_ERROR) in that case.
 *
 *      If we have a problem, we call the callback,if
 *      defined, and return WIERR_IO_WRITE.
 *
 *@@added V0.9.19 (2002-07-01) [umoeller]
 *@@moved V1.0.25 (2021-09-24 [pr]: moved from WIArchive
 */

int WIArchiveRW::WriteChecked(int handle,
                            const void *buffer,
                            unsigned int count)
{
    if (::write(handle, buffer, count)
        < count)
    {
#ifndef BUILDING_STUB_CODE
        if (_pfnCallback)
            _pfnCallback(CBM_ERR_WRITE,
                         CBREC_CANCEL,
                         NULL,
                         _pvCallbackArg);
#endif
        return WIERR_IO_WRITE;
    }

    return 0;
}

/*
 *@@ Update:
 *      this updates the archive (which must be in "write" mode)
 *      with everything that must be updated: adds and removes files
 *      and such.
 *
 *      Preconditions:
 *
 *      -- The archive must have been opened in "write" mode.
 *
 *      V1.0.5 (2005-01-28) [pr]:
 *      Rewrote a lot of this to correct all the problems with empty packages
 *      corrupting the archive - it could have written a different number of
 *      package headers compared to the number of packages if you had either
 *      tried to delete a package or you added an empty package.
 *      This should enable the 'update archive' options to be re-enabled.
 *
 *@@changed V0.9.19 (2002-07-01) [umoeller]: now returning error code
 *@@changed V1.0.5 (2005-01-28) [pr]: rewrote this mess. @@fixes 169.
 *@@changed V1.0.9 (2006-02-07) [pr]: truncate excess file @@fixes 699
 *@@changed V1.0.15 (2007-02-10) [pr]: fix invalid file creation time @@fixes 922
 *@@changed V1.0.15 (2007-03-27) [pr]: allow NUL file @@fixes 938
 *@@changed V1.0.18 (2008-10-04) [pr]: allow stub copy from old archive @@fixes 1093
 *@@changed V1.0.25 (2021-09-26) [pr]: fixed error checking
 */

int WIArchiveRW::Update()
{
    int rc = 0;     // V0.9.19 (2002-07-01) [umoeller]

    WIFileHeader filehead;
    memset(&filehead, 0, sizeof(filehead));
    unsigned short s;
    long pos, pos2, packpos;

    unsigned short sMax = 0;

    list<WIFileLI*>::iterator start, end;
    // find the highest package index in the archive
    list<WIPackHeaderLI*>::iterator pstart = _PackList.begin(),
                                    pend = _PackList.end(),
                                    pnext;
    for (; pstart != pend; pstart = pnext)
    {
        WIPackHeader *pPckThis = (*pstart)->_p;

        pnext = pstart; // V1.0.6 (2005-04-22) [pr]
        pnext++;
        bool fFound = 0;
        // see if we have a file on the to-do list which
        // uses the package with index s
        start = _ToDoList.begin();
        end = _ToDoList.end();
        for (; start != end; start++)
        {
            WIFile *p = (**start)._p;
            if (p->package == pPckThis->number)
            {
                fFound = 1;
                break;
            }
        }

        if (fFound == 0)
        {
            // no file on the to-do list is using the package with index s:
            // then check if maybe a file on the list
            // of existing files uses it
            start = _FileList.begin();
            end = _FileList.end();
            for (; start != end; start++)
            {
                WIFile *p = (**start)._p;
                if (p->package == pPckThis->number)
                {
                    fFound = 1;
                    break;
                }
            }
        }

        if (fFound == 0)
        {
            // no file is using this package (neither on
            // to-do list nor on existing list):
            // delete this package then, we don't need this
            _PackList.erase(pstart);
        }
        else
        {
            if (pPckThis->number > sMax)
                sMax = pPckThis->number;
        }
    }

    // sMax now has the highest package index in use
    if (!(rc = WriteArcHeader(_hfArchive, TRUE)))  // V1.0.18
        rc = WritePackHeaders(_hfArchive);

    if (!rc)        // V0.9.19 (2002-07-01) [umoeller]
    {
        // check for every package there is
        _ArcHeader.sPackages = 0;
        for (s = 1;
             s <= sMax;
             s++)
        {
            WIPackHeader *pPackHeaderThis = NULL;
            pstart = _PackList.begin();
            pend = _PackList.end();
            for (; pstart != pend; pstart++)
            {
                WIPackHeader *p = (**pstart)._p;
                if (p->number == s)
                {
                    pPackHeaderThis = p;
                    break;
                }
            }

            if (!pPackHeaderThis)
                continue;

            ++(_ArcHeader.sPackages);
            packpos = _tell(_hfArchive);
            pPackHeaderThis->files = 0;
            pPackHeaderThis->origsize = pPackHeaderThis->compsize = 0;

            // Process the files on our to-do list
            start = _ToDoList.begin();
            end = _ToDoList.end();
            for (; start != end; start++)
            {
                WIFile *pFileThis = (**start)._p;    // V0.9.3 (2000-05-11) [umoeller]

                if (pFileThis->package != s)
                    // incorrect pack number
                    continue;

                pos = _tell(_hfArchive);      // remember current position

                // copy data, store file header and open the source file
                strcpy (filehead.name, pFileThis->name);
                filehead.package = pFileThis->package;
                _hfFile = open(pFileThis->extra,
                               O_RDONLY | O_BINARY,
                               0);
                if (_hfFile == -1)      // V1.0.6 (2005-03-16) [pr]
                {
                    rc = WIERR_IO_OPEN;
                    break;
                }

                filehead.origsize = _filelength(_hfFile); // V1.0.6 (2005-03-16) [pr]
                if (filehead.origsize == -1)  // V1.0.15 (2007-03-27) [pr]: allow NUL file @@fixes 938
                    filehead.origsize = 0;

                filehead.extended = 0;
                filehead.magic = WIFH_MAGIC;

                // get file date/time
                struct stat StatBuf;
                fstat(_hfFile, &StatBuf);     // gets file info
                // store last write date and creation date in file header
                // V1.0.15 (2007-02-10) [pr]: @@fixes 922
                // V1.0.20 (2012-09-09) [pr]
                filehead.lastwrite = (StatBuf.st_mtime == -1) ? (86400L * 3652L) : StatBuf.st_mtime;
                filehead.creation  = (StatBuf.st_ctime == -1) ? filehead.lastwrite : StatBuf.st_ctime;

                // write file header
                if (rc = WriteChecked(_hfArchive,
                                      (char*)&filehead,
                                      sizeof(WIFileHeader)))
                    // V0.9.19 (2002-07-01) [umoeller]
                    break;

                // Compress this thingie!
                if (rc = Compress(&filehead))
                    break;

                if (filehead.compsize > filehead.origsize)
                {
                    // compressed version is larger than original one:
                    // rewind then and write the file as-is
                    lseek(_hfArchive,
                          pos + sizeof(WIFileHeader),
                          SEEK_SET);
                    // V1.0.9 (2006-02-07) [pr]: truncate excess file @@fixes 699
                    _chsize(_hfArchive, pos + sizeof(WIFileHeader) + filehead.origsize);
                    lseek(_hfFile, 0, SEEK_SET);
                    if (rc = Store(&filehead))
                        break;
                }

                close(_hfFile); // V1.0.6 (2005-03-16) [pr]: How did this ever get missed till now? @@fixes 636
                if (_pfnCallback)
                    _pfnCallback(CBM_UPDATING,
                                 CalcPercentage(filehead.compsize, filehead.origsize),
                                 &filehead,
                                 _pvCallbackArg);

                // remember position _after_ compressed file
                // (this is for the next file header)
                pos2 = _tell(_hfArchive);
                // go to beginning of _this_ file and rewrite the
                // updated file header (compressed size etc.)
                lseek(_hfArchive, pos, SEEK_SET);
                if (rc = WriteChecked(_hfArchive,
                                      (char *)&filehead,
                                      sizeof(WIFileHeader)))
                    // V0.9.19 (2002-07-01) [umoeller]
                    break;

                // and go back to _after_ this file for the next file header
                lseek(_hfArchive,
                      pos2,
                      SEEK_SET);
                pPackHeaderThis->files++;
                pPackHeaderThis->origsize += filehead.origsize;
                pPackHeaderThis->compsize += filehead.compsize;
            } // for (; start != end; start++)

            if (rc)
                break; // V0.9.19 (2002-07-01) [umoeller]

            // copy all the old files for package index s

            // set file pointer to what the package header has
            // as the beginning of files.  Only do this if we use a temp file
            // (i.e, updating an old archive)
            if (_hfOldArchive != -1)
            {
                lseek(_hfOldArchive,
                      pPackHeaderThis->pos,
                      SEEK_SET);
                for (;;)
                {
                    pos = _tell(_hfOldArchive);
                    // read the file name and see if it's in the list
                    int stRead = read(_hfOldArchive,
                                      (char*)&filehead,
                                      sizeof(WIFileHeader));
                    if (stRead < sizeof(WIFileHeader))
                        break;

                    // search the list now
                    start = _FileList.begin();
                    end = _FileList.end();
                    for (; start != end; start++)
                    {
                        WIFile *pFileThis = (**start)._p;    // V0.9.3 (2000-05-11) [umoeller]

                        if (    (strcmp(filehead.name, pFileThis->name) == 0)
                             && (filehead.package == pFileThis->package)
                             && (filehead.package == s)
                           )
                        {
                            // this is the file, let's copy it
                            // 1)   copy file header we got above
                            if (rc = WriteChecked(_hfArchive,
                                                  (char*)&filehead,
                                                  sizeof(WIFileHeader)))
                                break;

                            // 2)   copy data in chunks of BLOCKSIZE
                            unsigned char *text = (unsigned char *)malloc(BUFFERSIZE);
                            long lBytesToGo = filehead.compsize;

                            while (lBytesToGo > 0)
                            {
                                long lBytesThis = lBytesToGo;
                                if (lBytesThis > BUFFERSIZE)
                                    lBytesThis = BUFFERSIZE;

                                read(_hfOldArchive,
                                     text,
                                     lBytesThis);

                                if (rc = WriteChecked(_hfArchive,
                                                      text,
                                                      lBytesThis))  // no. of blocks
                                    // V0.9.19 (2002-07-01) [umoeller]
                                    break;

                                lBytesToGo -= BUFFERSIZE;
                            }

                            free(text);

                            // update package header
                            pPackHeaderThis->files++;
                            pPackHeaderThis->origsize += filehead.origsize;
                            pPackHeaderThis->compsize += filehead.compsize;
                            break; // for (; start != end; start++)

                            // the source file pointer is now on the next file header
                        }
                    } // for (; start != end; start++)

                    if (rc)
                        break;  // V0.9.19 (2002-07-01) [umoeller]

                    // if we didn't find the file, advance the pointer
                    if (start == end)
                    {
                        lseek(_hfOldArchive,
                              filehead.compsize,
                              SEEK_CUR);
                    }
                }
            }
            pPackHeaderThis->pos = packpos;
        } // end for (s = 1; ...
    } // if (!rc)        // V0.9.19 (2002-07-01) [umoeller]

    if (!rc)    // V0.9.19 (2002-07-01) [umoeller]
    {
        // append headers to the _end_ of this archive so
        // that we can find them even if we have a stub
        // V0.9.13 (2001-06-23) [paperino]
        if (!(rc = AppendArcHeader(_hfArchive)))
        {
            // write the correct headers (with the updated offsets)
            if (!(rc = WriteArcHeader(_hfArchive, FALSE)))
                rc = WritePackHeaders(_hfArchive);
        }

        // done now, close file
        close(_hfArchive);
        _hfArchive = -1;

        // Remove the old archive and replace it with the new one.
        if (_hfOldArchive != -1)
        {
            close(_hfOldArchive);
            _hfOldArchive = -1;

            remove(_ArchiveName);       // old archive
            if (!rename(_TempArchiveName, _ArchiveName))
                _TempArchiveName[0] = 0;
        }
    } // if (!rc)    // V0.9.19 (2002-07-01) [umoeller]

    return rc;
}

/*
 *@@ WriteArcHeader:
 *      writes out the current member archive header into the
 *      specified file.
 *
 *@@changed V0.9.13 (2001-07-02) [umoeller]: fixed wrong "revision needed"
 *@@changed V0.9.19 (2002-07-01) [umoeller]: now returning error code
 *@@changed V1.0.18 (2008-10-04) [pr]: allow stub copy from old archive @@fixes 1093
 *@@changed V1.0.23 (2016-12-21) [pr]: fix lack of error for oversized script
 */

int WIArchiveRW::WriteArcHeader(int hf, int bWriteStub)
{
    int         rc = 0;
    bz_stream   z;
    char        *pTempBuffer = 0;

    // First of all, set the archive identifiation and such thingies
    _ArcHeader.v1 = WI_VERIFY1;
    _ArcHeader.v2 = WI_VERIFY2;
    _ArcHeader.v3 = WI_VERIFY3;
    _ArcHeader.v4 = WI_VERIFY4;

    _ArcHeader.wi_revision_needed = WIARCHIVE_REVISION_3;
                // V0.9.13 (2001-07-06) [umoeller]

    _ArcHeader.lExtended = 0;        // V0.9.14 (2001-08-23) [umoeller]

    _ArcHeader.os = WI_OS_OS2;
    if (_pszScript == NULL)
        // no script:
        _ArcHeader.usScriptCompr = _ArcHeader.usScriptOrig = 0;
    else
    {
        // we have a script:
        // write it, but compressed
        ULONG ulScriptLen = strlen(_pszScript) + 1;

        // check size of script... if it's more than 64K, issue an error
        // V0.9.19 (2002-07-01) [umoeller]
        if (ulScriptLen > 0xFFFF)
            rc = WIERR_SCRIPT_TOO_BIG;
        else
        {
            int ScriptBufSize = ulScriptLen;
            _ArcHeader.usScriptOrig = (unsigned short) ulScriptLen;
            if (!(pTempBuffer = (char*)malloc(ScriptBufSize)))
                rc = WIERR_NOT_ENOUGH_MEMORY;   // V0.9.19 (2002-07-01) [umoeller]
            else
            {
                z.bzalloc = 0;
                z.bzfree  = 0;
                z.opaque = NULL;
                z.bzalloc = NULL;
                z.bzfree = NULL;
                z.next_in = _pszScript;
                z.avail_in = _ArcHeader.usScriptOrig;
                z.next_out = pTempBuffer;
                z.avail_out = ScriptBufSize;
                BZ2_bzCompressInit(&z,
                                   1,          // blockSize100k
                                   0,          // verbosity
                                   60);        // workFactor
                BZ2_bzCompress(&z, BZ_FINISH);
                _ArcHeader.usScriptCompr = ScriptBufSize - z.avail_out;
                BZ2_bzCompressEnd(&z);
            }
        }
    }

    if (!rc)
    {
        // V0.9.13 (2001-06-23) [paperino]
        _ArcExtHeader4.cbSize = sizeof(_ArcExtHeader4);

        // V1.0.18
        if (bWriteStub && (_StubArchiveName[0] || _fHasStub))
        {
            int hfStub;
            char *buffer;
            long pos;

            if (_StubArchiveName[0])
            {
                // we have a stub exe: read and copy
                hfStub = open(_StubArchiveName,
                              O_RDONLY | O_BINARY,
                              0);
                if (hfStub == -1)
                    rc = WIERR_CANNOT_READ_STUB;    // V0.9.19 (2002-07-01) [umoeller]
                else
                {
                    struct stat statbuf;

                    // read stub size
                    stat(_StubArchiveName, &statbuf);
                    _ArcExtHeader4.stubSize = statbuf.st_size;
                }
            }
            else
            {
                hfStub = _hfOldArchive;
                pos = _tell(hfStub);      // remember current position
                lseek(hfStub, 0, SEEK_SET);
            }

            if (!rc)
            {
                buffer = (char *) malloc(_ArcExtHeader4.stubSize);
                memset(buffer, 0, _ArcExtHeader4.stubSize);
                // copy stub data
                if (read(hfStub, buffer, _ArcExtHeader4.stubSize)
                    < _ArcExtHeader4.stubSize)
                    rc = WIERR_CANNOT_READ_STUB;
                else
                {
                    lseek(hf, 0, SEEK_SET);
                    rc = WriteChecked(hf, buffer, _ArcExtHeader4.stubSize);
                }

                free(buffer);       // was missing, V0.9.13 (2001-07-02) [umoeller]
                if (_StubArchiveName[0])
                    close(hfStub);
                else
                    lseek(hfStub, pos, SEEK_SET);

                // require WarpIN 0.9.13 or higher
                _ArcHeader.wi_revision_needed = WIARCHIVE_REVISION_4;
            }
        }
        else
            lseek(hf, _ArcExtHeader4.stubSize, SEEK_SET);

        if (    (!rc)
             && (!(rc = WriteChecked(hf,
                                     (char*)&_ArcHeader,
                                     sizeof(WIArcHeader))))
           )
        {
            // write out extended header, if we have one
            if (_fHasStub)
                rc = WriteChecked(hf,
                                  (char*)&_ArcExtHeader4,
                                  sizeof(WIArcExtHeader4));

            if ((!rc) && (_pszScript != NULL))
                rc = WriteChecked(hf, pTempBuffer, _ArcHeader.usScriptCompr);

            if ((!rc) && (_pExtended != NULL))
                rc = WriteChecked(hf, _pExtended, _ArcHeader.lExtended);
        }
    }

    if (pTempBuffer)
        free(pTempBuffer);

    return rc;
}

/*
 *@@ AppendArcHeader:
 *      appends the archive headers to the _end_ of the
 *      WPI file. For backwards compatibility, we will
 *      only do this if the archive really has a stub.
 *
 *@@added V0.9.13 (2001-06-23) [paperino]
 *@@changed V0.9.19 (2002-07-01) [umoeller]: now returning error code
 */

int WIArchiveRW::AppendArcHeader(int hf)
{
    int rc = 0;         // V0.9.19 (2002-07-01) [umoeller]

    if (_fHasStub)
    {
        long pos;
        // seek end of last sector
        lseek(hf, 0, SEEK_END);
        pos = _tell(hf);
        if (pos % 512)
            pos = (pos / 512 + 1) * 512;  // start at beginning of last sector

        lseek(hf, pos, SEEK_SET);

        _ArcHeader.wi_revision_needed = WIARCHIVE_REVISION_4;

        // append header
        if (!(rc = WriteChecked(hf,
                                (char*)&_ArcHeader,
                                sizeof(WIArcHeader))))
            // append extended header
            rc = WriteChecked(hf,
                              (char*)&_ArcExtHeader4,
                              sizeof(WIArcExtHeader4));
    }

    return rc;
}

/*
 *@@ WritePackHeaders:
 *      writes all package headers into the specified archive
 *      file.
 *
 *      Writes to the current position!
 *
 *@@changed V0.9.19 (2002-07-01) [umoeller]: now returning error code
 */

int WIArchiveRW::WritePackHeaders(int hf)
{
    int rc = 0;

    list<WIPackHeaderLI*>::iterator start, end;
    start = _PackList.begin();
    end = _PackList.end();
    for (; start != end; start++)
    {
        WIPackHeader *p = (**start)._p;

        if (rc = WriteChecked(hf,
                              (char*)p,
                              sizeof(WIPackHeader)))
            // V0.9.19 (2002-07-01) [umoeller]
            break;
    }

    return rc;
}

/*
 *@@ add:
 *      public method for adding a file to the to-do list.
 *
 *@@changed V1.0.6 (2005-04-22) [pr]: Remove existing files before adding. @@fixes 638
 *@@changed V1.0.19 (2009-08-09) [pr]: Made filename test case insensitive. @@fixes 1170
 */

void WIArchiveRW::add(const char *filename,  // in: file to add
                      const char *arcname,   // in: name of file to store in archive
                      short package)         // in: package index to add to
{
    WIFile *f = new WIFile;
    list<WIFileLI*>::iterator start, end, next;

    start = _FileList.begin(); // V1.0.6 (2005-04-22) [pr]
    end = _FileList.end();
    for (; start != end; start = next)
    {
        WIFile *pFileThis = (**start)._p;

        next = start;
        next++;
        if (    (stricmp(arcname, pFileThis->name) == 0)  // V1.0.19
             && (package == pFileThis->package)
           )
        {
            _FileList.erase(start);
            break;
        }
    }

    f->extra = new char[strlen(filename) + 1];
    f->name = new char[strlen(arcname) + 1];
    strcpy(f->extra, filename);
    strcpy(f->name, arcname);
    f->package = package;
    _ToDoList.push_back(new WIFileLI(f));
}

/*
 *@@ setStubFile:
 *      Adds a stub exe
 *      Arguments - filename: Name of the stub file
 *
 *@@added V0.9.13 (2001-06-23) [paperino]
 */

void WIArchiveRW::setStubFile (char *filename)
{
    if (filename && strlen(filename))
    {
        strcpy(_StubArchiveName, filename);
        _fHasStub = 1;      // V0.9.13 (2001-07-06) [umoeller]
    }
}

/*
 *@@ remove:
 *      removes the specified file from the specified package.
 *
 *@@changed V1.0.5 (2005-01-30) [pr]: rewrote this mess and added callback to enable
 *                                    front-end to do wildcard matching
 */

void WIArchiveRW::Remove(const char *filename,
                         short package)
{
    // first of all, check if the file exists in the to-do list
    list<WIFileLI*>::iterator start, end, next;
    start = _ToDoList.begin();
    end = _ToDoList.end();
    for (; start != end; start = next)
    {
        WIFile *pFileThis = (*start)->_p;

        next = start; // V1.0.6 (2005-04-22) [pr]
        next++;
        if (pFileThis->package == package)
        {
            int iCallbackRC;

            if (_pfnCallback)
            {
                iCallbackRC = _pfnCallback(CBM_DELETEFILE,
                                           0,
                                           pFileThis,
                                           _pvCallbackArg);
            }
            else
                iCallbackRC = (strcmp (pFileThis->name, filename) == 0
                    ? CBRC_PROCEED : CBRC_SKIP);

            if (iCallbackRC == CBRC_PROCEED)
                _ToDoList.erase(start);
        }
    }

    // was not on to-do list:
    // OK, remove it from the file list...
    start = _FileList.begin();
    end = _FileList.end();
    for (; start != end; start = next)
    {
        WIFile *pFileThis = (*start)->_p;

        next = start; // V1.0.6 (2005-04-22) [pr]
        next++;
        if (pFileThis->package == package)
        {
            int iCallbackRC;

            if (_pfnCallback)
            {
                iCallbackRC = _pfnCallback(CBM_DELETEFILE,
                                           0,
                                           (WIFileHeader *) pFileThis,
                                           _pvCallbackArg);
            }
            else
                iCallbackRC = (strcmp (pFileThis->name, filename) == 0
                    ? CBRC_PROCEED : CBRC_SKIP);

            if (iCallbackRC == CBRC_PROCEED)
                _FileList.erase(start);
        }
    }
}

/*
 *@@ setArcHeader:
 *      copies the specified archive header data
 *      to the member archive header and fixes
 *      the data, if necessary.
 */

void WIArchiveRW::setArcHeader(const WIArcHeader &head)
{
    // _ArcHeader.wi_revision_needed = WIARCHIVE_REVISION_4;

    strcpy(_ArcHeader.szInternetAddr, head.szInternetAddr);
    strcpy(_ArcHeader.szAppName, head.szAppName);
    strcpy(_ArcHeader.szDeveloper, head.szDeveloper);
    strcpy(_ArcHeader.szPath, head.szPath);
    _ArcHeader.sAppRevision = head.sAppRevision;
    _ArcHeader.os = head.os;
    _ArcHeader.lExtended = 0;        // V0.9.14 (2001-08-23) [umoeller]

    // fix archive filename;
    // if it has a trailing "\", remove that
    char *cp = _ArcHeader.szPath;
    if (*cp != 0)
    {
        while (*cp != '\0')
            cp++;
        cp--;
        if (*cp != '\\')
        {
            cp++;  *cp = '\\';
            cp++;  *cp = '\0';
        }
    }
}

/*
 *@@ setPackage:
 *      sets some basic information about a package.
 *
 *      If no package with the specified index exists
 *      yet, a new package is created. Otherwise, the
 *      existing package is updated.
 *
 *@@changed V1.0.5 (2005-01-28) [pr]: tidied up
 */

void WIArchiveRW::setPackage(short package,
                             const char *name)
{
    WIPackHeader *p = 0;

    // see if we already have a package with this number
    list<WIPackHeaderLI*>::iterator start = _PackList.begin(),
                                    end = _PackList.end ();
    for (; start != end; start++)
    {
        WIPackHeader *p2 = (**start)._p;
        if (p2->number == package)
        {
            p = p2;
            break;
        }
    }

    if (!p)
    {
        p = new WIPackHeader;
        memset (p, '\0', sizeof(WIPackHeader));
        // Store this information
        strcpy(p->name, name);
        p->number = package;
        _PackList.push_back(new WIPackHeaderLI(p));
    }
}

/*
 *@@ setScript:
 *      copies an installation script to the archive.
 *      If a script exists already, it is replaced.
 */

void WIArchiveRW::setScript(const char *cp)
{
    int i = strlen(cp);
    if (_pszScript != NULL)
        // exists already:
        free(_pszScript);      // V0.9.19 (2002-07-01) [umoeller]
    _pszScript = (char*)malloc(i + 1);
    memcpy(_pszScript, cp, i + 1);
}

/*
 *@@ Open:
 *      opens the archive and reads the basic stuff in.
 *
 *      This calls WIArchive::ReadArcHeader, WIArchive::ReadPackHeaders,
 *      and WIArchive::ReadFilenames in turn.
 *
 *      If (mode == 0), the archive is opened in "read-only" mode.
 *
 *      If (mode == 1), the archive is opened in "read-write" mode.
 *      In that case, this method calls WIArchive::OpenTemp to create
 *      a temporary file.
 *
 *      Returns 0 if no error. Warning, this has changed with 0.9.13.
 *
 *@@changed V0.9.13 (2001-07-02) [umoeller]: finally returning better error codes
 *@@changed V1.0.18 (2008-10-04) [pr]: allow stub copy from old archive @@fixes 1093
 *@@changed V1.0.18 (2008-10-04) [pr]: remove redundant file close/open
 */

int WIArchiveRW::Open(const char *filename,
                      int mode)
{
    _fOpenForReadOnly = (mode == 0);     // we need to remember
                                         // whether the file was read-only for Close()

    _Pmpf(("WIArchiveRW::Open(%s)", filename));

    strcpy(_ArchiveName, filename);
    _hfArchive = open(filename,
                      O_RDONLY | O_BINARY,
                      0);

    if (_hfArchive != -1)
    {
        // The file exists - check if it's a valid archive
        int i;
        if (i = ReadArcHeader(_hfArchive))
            return i;               // return error code V0.9.13 (2001-07-02) [umoeller]
        else
        {
            // Read all the files and packages in this archive
            if (i = ReadPackHeaders(_hfArchive))
                return i;           // return error code V0.9.13 (2001-07-02) [umoeller]

            if (i = ReadFilenames(_hfArchive))
                return i;           // return error code V0.9.13 (2001-07-02) [umoeller]

            _fHasStub = (_ArcExtHeader4.stubSize != 0);  // V1.0.18
        }
        // If we are allowed to r/w, then create a new archive
        if (mode == 1)
        {
            // V1.0.18
            _hfOldArchive = _hfArchive;
            _hfArchive = OpenTemp(filename);
            if (_hfArchive == -1)
            {
                // OK, so we couldn't create a new archive. Run away!
                close(_hfOldArchive);
                _hfOldArchive = -1;
                return WIERR_CANNOT_CREATE;       // V0.9.13 (2001-07-02) [umoeller]
            }
        }
    }
    else
    {
        // file doesn't exist:
        // are we in read-only mode?
        if (mode == 0)
            // yes: that's an error then
            return WIERR_FILENOTFOUND;

        // else read-write mode: create new archive
        _hfArchive = open(filename,
                          O_CREAT | O_RDWR | O_TRUNC | O_BINARY,
                          S_IREAD | S_IWRITE);
        if (_hfArchive == -1)
            // cannot create:
            return WIERR_CANNOT_CREATE;       // V0.9.14 (2001-07-24) [umoeller]
    }

    return 0;               // V0.9.13 (2001-07-02) [umoeller]
}

/*
 *@@ Close:
 *      closes the archive. This calls WIArchive::Update in turn.
 *
 *@@changed V0.9.19 (2002-07-01) [umoeller]: now returning error code
 *@@changed V1.0.5 (2005-01-28) [pr]: rewritten for proper cleanup
 */

int WIArchiveRW::Close()
{
    int rc = 0;

    if (!_fOpenForReadOnly)
        if (rc = Update())
            closeAbort();

    return rc;
}

/*
 *@@ closeAbort:
 *      closes the archive without performing an archive
 *      update. Use this for signal handlers to quickly
 *      close open files.
 *
 *@@added V0.9.4 (2000-07-22) [umoeller]
 *@@changed V1.0.5 (2005-01-28) [pr]: rewritten for proper cleanup
 */

void WIArchiveRW::closeAbort()
{
    if (_hfArchive != -1)
    {
        close(_hfArchive);
        _hfArchive = -1;
    }

    if (_hfOldArchive != -1)
    {
        close(_hfOldArchive);
        _hfOldArchive = -1;
    }

    if (*_TempArchiveName)
    {
        remove(_TempArchiveName);
        _TempArchiveName[0] = 0;
    }
}

