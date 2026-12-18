
/*
 *@@sourcefile wic.h:
 *      header file for the WIC sources.
 *
 */

/*
 *      This file Copyright (C) 1998-2019 Ulrich M”ller.
 *      This program is free software; you can redistribute it and/or modify
 *      it under the terms of the GNU General Public License as published by
 *      the Free Software Foundation, in version 2 as it comes in the COPYING
 *      file of this distribution.
 *      This program is distributed in the hope that it will be useful,
 *      but WITHOUT ANY WARRANTY; without even the implied warranty of
 *      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *      GNU General Public License for more details.
 */

/*
 *@@ WICExcpt:
 *      exception thrown by GetEnvironment (warpin.cpp)
 *      if an invalid environment variable value
 *      has been encountered.
 */

class WICExcpt : public BSExcptBase
{
    public:
        int     _rc;

        WICExcpt(int rc)
        {
            _rc = rc;
        }
};

/*
 *@@ PackageMaskSpec:
 *      structure created for each package passed
 *      on the command line in "add" mode.
 *
 *      These things are created in main() and passed to AddMode().
 */

struct PackageMaskSpec : public BSRoot
{
    public:
        DECLARE_CLASS(PackageMaskSpec);

    public:
        LONG        lPackage;           // package no. to add to (as on cmd line)
        string      strSubdir;          // if != NULL: directory where to search
                                        // for files ("-c" switch)
        BOOL        fRecurse;           // if TRUE: recurse into subdirectories ("-r" switch)
        list<string*>   listFileMasks;  // list of file masks to add to package, as
                                        // specified on command line
        ULONG       cFileMasks;         // count of file masks in listFileMasks

        // constructor
        PackageMaskSpec()
            : BSRoot(tPackageMaskSpec), listFileMasks(STORE)
        {
            lPackage = 0;
            fRecurse = FALSE;
            cFileMasks = 0;
        }
};

// mode options
#define MODE_ADD            1
#define MODE_DELETE         2
#define MODE_LIST           3
#define MODE_SETSCRIPT      4
#define MODE_EXTRACT        5
#define MODE_EXTRACTSCRIPT  6
#define MODE_TESTSCRIPT     7
#define MODE_QUERY_ARC      8
#define MODE_QUERY_PKG      9
#define MODE_GENERATE_XCD   10
#define MODE_INSTALL        11
#define MODE_MAKE_REPOS     12
#define MODE_NEW_UPDATES    13
#define MODE_LIST_INSTALLED 14

VOID Error(APIRET arc,          // out: error code to exit with
           PCSZ pcszFormat,
           ...);

VOID TestScriptMode(PCSZ pcszScriptName,
                    const string &strWICPath,
                    CHAR cThousands);

extern BOOL G_fRexxAllowed;

VOID InstallMode(PCSZ pcszCID,
                 const string &strWICPath,
                 CHAR cThousands);

VOID QueryArcMode(PCSZ pcszArchive,
                  const string &strWICPath,
                  CHAR cThousands);

int QueryPkgMode(PCSZ pcszArchive,
                 const string &strWICPath,
                 CHAR cThousands);

VOID GenerateXCDMode(PCSZ pcszArchive,
                     PCSZ pcszScript,
                     const string &strWICPath,
                     CHAR cThousands);

VOID MakeReposMode(PCSZ pcszArchive,
                   CHAR cThousands,
                   PCSZ pcszHostPath);

int NewUpdatesMode(PCSZ pcszRepository,
                   const string &strWICPath,
                   CHAR cThousands);

VOID ListInstalledMode(const string &strWICPath,
                       CHAR cThousands);

