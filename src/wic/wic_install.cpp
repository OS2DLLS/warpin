
/*
 *@@sourcefile wic_install.cpp:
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

#define OS2EMX_PLAIN_CHAR
    // this is needed for "os2emx.h"; if this is defined,
    // emx will define PSZ as _signed_ char, otherwise
    // as unsigned char

#define INCL_DOS
#define INCL_DOSERRORS
#define INCL_REXXSAA
#include <os2.h>
#ifdef __IBMCPP__
    #include <rexxsaa.h>    // EMX has this in os2.h already
#endif

#include <stdio.h>
#include <limits.h>
#include <stdarg.h>
#include <time.h>               // needed for WIFileHeader
#include <io.h>
#include <signal.h>             // added V0.9.12 (2001-06-11) [bird]

#ifdef __IBMCPP__
    #include <direct.h>
#endif

#include "setup.h"              // added V0.9.2 (2000-03-15) [umoeller]

#include "helpers\ansiscrn.h"
#include "helpers\configsys.h"
#include "helpers\dosh.h"
#include "helpers\nls.h"
#include "helpers\standards.h"
#include "helpers\xprf.h"
#include "helpers\xstring.h"

#include "cppbase\bs_base.h"
#include "cppbase\bs_list.h"
#include "cppbase\bs_string.h"
#include "cppbase\bs_errors.h"
#include "cppbase\bs_logger.h"
#include "cppbase\bs_config.h"
#include "cppbase\bs_config_impl.h"
#include "cppbase\bs_tokenizer.h"

#include "bldlevel.h"

#include "wiarchive\wiarchive.h"

// front-end includes
#include "engine\fe_base.h"

#include "engine\fe_script.h"

#include "engine\fe_package.h"
#include "engine\fe_package_arc.h"
#include "engine\fe_package_db.h"
#include "engine\fe_archive.h"
#include "engine\fe_job.h"
#include "engine\fe_database.h"

#include "engine\fe_engine.h"
#include "engine\fe_cid.h"
#include "engine\fe_rexx.h"

#include "wic.h"

#pragma hdrstop

#define CONVERT(l,s,p) \
    string str ## s(l ## pCodecProcess, p ## s); \
    PCSZ pcsz ## s = str ## s.c_str()

/* ******************************************************************
 *
 *  WICLocals
 *
 ********************************************************************/

/*
 *@@ WICLocals:
 *
 *@@added V0.9.18 (2002-03-03) [umoeller]
 */

class WICLocals : virtual public FELocals
{
    public:
        WICLocals(HAB habThread1,
                  CHAR cThousands)
            : FELocals(habThread1,
                       cThousands,
                       NULL,
                       0)
        {
            FELocals::GetSettingsFromEnvironment();
                // V1.0.0 (2002-11-23) [umoeller]
        };

        virtual ULONG ShowMessage(const ustring &ustrTitle,
                                  const ustring &ustrMessage,
                                  ULONG fl)
        {
            // V1.0.21 (2015-01-31) [pr]
            CONVERT(_, Title, ustr);
            CONVERT(_, Message, ustr);
            printf("%s: %s\n",
                   pcszTitle,
                   pcszMessage);

            // V1.0.22 (2015-12-03) [pr]: fix missing options
            switch(fl & 0xF)
            {
                case MB_OK:
                case MB_OKCANCEL:
                    return(MBID_OK);

                case MB_RETRYCANCEL:
                case MB_CANCEL:
                    return(MBID_CANCEL);

                case MB_ABORTRETRYIGNORE:
                    return(MBID_ABORT);

                case MB_YESNO:
                case MB_YESNOCANCEL:
                     return(MBID_YES);

                case MB_ENTER:
                case MB_ENTERCANCEL:
                     return(MBID_ENTER);
            }

            throw WICExcpt(CID_UNEXPECTED_CONDITION);
        }

        virtual BOOL ConfirmRexxAllowed(const ustring &ustrScript)
        {
            // fail if -R wasn't specified
            if (!G_fRexxAllowed)
            {
                Error(CID_INCORRECT_INVOCATION,
                      "This script contains active REXX code. For safety, Wic will not install\n"
                      "such scripts unless you also specify the -R option to allow the REXX code\n"
                      "to execute.\n"
                      );
                return FALSE;
            }

            return TRUE;
        }

        virtual VOID OnJobSelectionChanged(FEJobBase *pJob)
        {
        }

        virtual VOID Sleep(ULONG ul)
        {
            DosSleep(ul);
        }

        virtual APIRET Execute(BSExecute *pExec)
        {
            ULONG   ulrc = 0;

            // V1.0.7 (2005-05-23) [pr]: Added implementation
            try
            {
                pExec->Execute(*_pCodecProcess,
                               NULL);
            }
            catch(const BSConfigExcpt& X)
            {
                // error occurred:
                ulrc = X._iData;        // APIRET
            }

            if (ulrc)
            {
                PSZ pszSysError = doshQuerySysErrorMsg(ulrc);
                ustring aStrings[2];
                aStrings[0] = pExec->_ustrExecutable;
                aStrings[1].assignCP(_pCodecProcess, pszSysError);

                MessageBox(102,   // "WarpIN: Error"
                           177,   // "error executing program"
                           MSG_WARNING_OK,
                           aStrings, 2);
            }

            return (ulrc == 0);
        }

        virtual BSUniCodec& QueryGuiCodec()
        {
            return *_pCodecProcess;
        }
};

/*
 *@@ WICDatabaseStatus:
 *
 *@@added V1.0.7 (2005-05-23) [pr]
 */

class WICDatabaseStatus : virtual public FEDatabaseStatus
{
    public:
        ULONG           _ulTask;
                        // one of the following:
                        // -- DBT_VERIFY: do verify on PackagesList
                        // -- DBT_DEINSTALL: deinstall PackagesList

        ULONG           _flDeinstall;
                        // for DBT_DEINSTALL: any or none of the following:
                        // -- DBT_DELETEFILES
                        // -- DBT_UNDOCONFIG

        // See GUIDatabaseStatus::Callback for more details
        virtual ULONG Callback(ULONG ulReportCode,
                               ULONG ulExtra)
        {
            ULONG       ulrc = 0;
            switch (ulReportCode)
            {
                case DBC_DELETE_EXISTINGFILENEWER:
                    ulrc = TRUE;
                break;

                case DBC_FILELOCKED:
                    ulrc = TRUE;
                break;
            }

            return ulrc;
        }

        virtual void OnObjectDeleted(BSDeleteWPSObject *pCfg,
                                     BOOL fSuccess)
        {
            if (!fSuccess)
            {
                CONVERT(_Locals._, ObjectID, pCfg->_ustr);
                printf("Error deleting object \"%s\"\n",
                       pcszObjectID);
            }
        }

        virtual void OnClassUnreplaced(BSUnreplaceClass *pCfg,
                                       BOOL fSuccess)
        {
            if (!fSuccess)
            {
                CONVERT(_Locals._, OldClassName, pCfg->_ustr);
                CONVERT(_Locals._, NewClassName, pCfg->_ustr);
                printf("Error undoing replacement of WPS class \"%s\" with \"%s\"\n",
                       pcszOldClassName,
                       pcszNewClassName);
            }
        }

        virtual void OnClassDeregistered(BSDeregisterClass *pCfg,
                                         BOOL fSuccess)
        {
            if (!fSuccess)
            {
                CONVERT(_Locals._, ClassName, pCfg->_ustr);
                printf("Error deregistering WPS class \"%s\"\n",
                       pcszClassName);
            }
        }

        virtual void OnCfgSysUndone(BSCfgSysManip *pCfg,
                                    BOOL fSuccess)
        {
            if (!fSuccess)
            {
                CONVERT(_Locals._, NewLine, pCfg->_ustr);
                printf("Error undoing CONFIG.SYS change (line: \"%s\")\n",
                       pcszNewLine);
            }
        }

        virtual void OnProfileCleared(BSClearProfile *pCfg,
                                      BOOL fSuccess)
        {
            if (!fSuccess)
            {
                string strKey;
                strKey = pCfg->DescribePrfKey(*((FELocals *)&_Locals)->_pCodecProcess);

                printf("Error clearing profile entry (\"%s\")\n",
                       strKey.c_str());
            }
        }

        virtual void OnDeExecute(BSDeExecute *pCfg,
                                 int iCode)
        {
            switch (iCode)
            {
                case -1:
                case 0:
                break;

                default:
                    CONVERT(_Locals._, Executable, pCfg->_ustr);
                    CONVERT(_Locals._, Params, pCfg->_ustr);
                    printf("Error %d occurred running de-install exec \"%s\", params \"%s\"!\n",
                           pcszExecutable,
                           pcszParams);
                break;
            }
        }

        virtual void OnCannotDeleteDirError(const ustring &ustrDirectory,
                                            ULONG cDirsInDir,
                                            ULONG cFilesInDir)
        {
             CONVERT(_Locals._, Directory, ustr);
             printf("Directory \"%s\" could not be removed because there is/are %d "
                    "directory(ies) and %d file(s) left in it. Remove it manually.\n",
                    pcszDirectory,
                    cDirsInDir,         // V1.0.7 (2005-05-30) [pr]
                    cFilesInDir);
        }

        WICDatabaseStatus(WICLocals &Locals,
                          ULONG ulTask,
                          ULONG flDeinstall)
            : FEDatabaseStatus(Locals),
              _ulTask(ulTask),
              _flDeinstall(flDeinstall)
        {
        };
};

/*
 *@@ WICInstallEngine:
 *
 *@@added V0.9.20 (2002-07-03) [umoeller]
 */

class WICInstallEngine : public FEInstallEngine
{
    public:
        WICInstallEngine(FEDatabase &Database,
                         WICLocals &Locals)
            : FEInstallEngine(&Database,  // V1.0.18 (2008-12-07) @@fixes 1142
                              Locals)
        {
        }

        string      _strCurrentJobPath,
                    _strLastLockedFile;

        /*
         *@@ UpdateGlobalStatus:
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual VOID UpdateGlobalStatus(BYTE bStatus)
        {
            PCSZ pcsz = NULL;

            switch (bStatus)
            {
                case GSTAT_LOADINGARCHIVE:
                    pcsz = "Loading archive...";
                break;

                case GSTAT_COLLECTING:
                    pcsz = "Retrieving information...";
                break;

                case GSTAT_REMOVING:
                    pcsz = "Deinstalling packages...";
                break;

                case GSTAT_UNPACKING:
                    pcsz = "Unpacking files...";
                break;

                case GSTAT_CONFIGSYS:
                    pcsz = "Updating CONFIG.SYS...";
                break;

                case GSTAT_WPSCLASSES:
                    pcsz = "Registering WPS classes...";
                break;

                case GSTAT_WPSOBJECTS:
                    pcsz = "Creating WPS objects...";
                break;

                case GSTAT_UPDATINGDATABASE:
                    pcsz = "Updating database...";
                break;

                case GSTAT_DONEWITHALL:
                    pcsz = "Done!";
                break;
            }

            if (pcsz)
                printf("### %s\n", pcsz);
        }

        /*
         *@@ VarPrompt:
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual PSZ VarPrompt(FEVarPrompt &VarPrompt)
        {
            Error(CID_INCORRECT_INVOCATION,
                  "Environment variable \"%s\"referenced, but not defined.",
                  VarPrompt._strVarName.c_str());

            return 0;       // keep compiler happy
        }

        /*
         *@@ UpdatePackage:
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual VOID UpdatePackage(FEInstallJob *pJob,
                                   ULONG ulPckThis,
                                   ULONG ulPcksTotal)
        {
            const ustring &ustrPackageID(pJob->QueryPckPackageID());

            CONVERT(_Locals._, PackageID, ustr);
            _strCurrentJobPath.assignUtf8(_Locals._pCodecProcess, pJob->QueryTargetPath());
            printf("Extracting package %d/%d (%s)\nto \"%s\"\n",
                   ulPckThis,
                   ulPcksTotal,
                   pcszPackageID,
                   _strCurrentJobPath.c_str());
        }

        /*
         *@@ UpdateFile:
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual VOID UpdateFile(WIFileHeader *pwifh,
                                ULONG ulFileThis,
                                ULONG ulFilesTotal)
        {
            string str;
            str._itoa10(pwifh->origsize,
                        _Locals._cThousands);
            printf("  %s\\%s (%s bytes)\n",
                   _strCurrentJobPath.c_str(),
                   pwifh->name,
                   str.c_str());
        }

        /*
         *@@ OnFileExists:
         *      callback from FEInstallEngine::Install to confirm
         *      whether a file should be replaced.
         *
         *      This only gets called if EngineWICallback has
         *      determined that the user should be prompted
         *      for what to do, depending on the overwrite
         *      settings in FELocals.
         *
         *      This must return one of the following:
         *
         *      --  CBRC_PROCEED:   replace this file
         *
         *      --  CBRC_SKIP:      skip this file
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual int OnFileExists(FEFileError *pfi)
        {
            Error(CID_UNEXPECTED_CONDITION,
                  "File \"%s\" exists and cannot be overwritten according to the current "
                  "settings. Set the environment variables WARPIN_IFEXISTINGNEWER, "
                  "WARPIN_IFEXISTINGOLDER, and WARPIN_IFSAMEDATE to alter this behavior.",
                  pfi->_strFilename.c_str());

            return 0;       // keep compiler happy
        }

        /*
         *@@ OnFileError:
         *      callback from FEInstallEngine::Install when
         *      some major error occurs.
         *
         *      FEInstallEngine now composes a meaningful
         *      error message for us, which we only need to
         *      display.
         *
         *      iErrorRsp signals if the error is recoverable:
         *
         *      --  CBREC_RETRYCANCEL
         *
         *      --  CBREC_ABORTRETRYIGNORE
         *
         *      --  CBREC_CANCEL
         *
         *      This must return one of the following:
         *
         *      --  CBRC_RETRY     retry the failing operation
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual int OnFileError(FEInstallJob *pJob,    // in: current install job, ptr can be NULL!
                                const ustring &ustrErrorMsg,
                                int iErrorRsp)      // in: possible response (ERSP_* flags)
        {
            CONVERT(_Locals._, ErrorMsg, ustr);
            Error(CID_UNEXPECTED_CONDITION,
                  pcszErrorMsg);

            return 0;       // keep compiler happy
        }

        /*
         *@@ OnDiskFull:
         *      callback from FEInstallEngine::Install when
         *      the disk is full. This is fatal, and we
         *      cannot recover. This should display a
         *      message to the user; the engine will
         *      exit afterwards.
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual VOID OnDiskFull(char cDriveLetter)
        {
            Error(CID_NOT_ENOUGH_DISK_SPACE,
                  "Disk %c: is full.",
                  cDriveLetter);
        }

        /*
         *@@ OnFileLockedError:
         *      this is a special case of file error when
         *      the FEInstallEngine::Install has detected
         *      that a file should be overwritten which is
         *      currently in use by another process.
         *
         *      This must return one of these:
         *
         *      --  CBRC_SKIP:    ignore the error, go on (skip the file).
         *
         *      --  CBRC_RETRY:   have the engine retry.
         *
         *      --  CBRC_UNLOCK:  have the engine unlock the file (DosReplaceModule).
         *
         *      --  CBRC_DEFER:   have the engine defer processing thru CONFIG.SYS.
         *
         *@@added V0.9.20 (2002-07-03) [umoeller]
         */

        virtual int OnFileLockedError(FEFileError *pfi,
                                      int iErrorCode)
        {
            // check if we got here for the second time
            // for the same file; that means
            // DosReplaceModule failed
            if (pfi->_strFilename == _strLastLockedFile)
                Error(CID_UNEXPECTED_CONDITION,
                      "Unlocking of file \"%s\" FAILED",
                      pfi->_strFilename.c_str());

            _strLastLockedFile = pfi->_strFilename;

            printf("    File \"%s\" is locked, unlocking\n",
                   pfi->_strFilename.c_str());

            return CBRC_UNLOCK;
        }

        virtual void DoneWithInstall(void)
        {
        }
};

/*
 *@@ WICNoInstallEngine:
 *
 *@@added V1.0.21 (2015-01-24) [pr]
 */

class WICNoInstallEngine : public FEInstallEngine
{
    public:
        WICNoInstallEngine(FEDatabase &Database,
                           WICLocals &Locals)
            : FEInstallEngine(&Database,
                              Locals)
        {
        }

        virtual VOID UpdateGlobalStatus(BYTE bStatus)
        {
        }

        virtual PSZ VarPrompt(FEVarPrompt &VarPrompt)
        {
            return 0;
        }

        virtual VOID UpdatePackage(FEInstallJob *pJob,
                                   ULONG ulPckThis,
                                   ULONG ulPcksTotal)
        {
        }

        virtual VOID UpdateFile(WIFileHeader *pwifh,
                                ULONG ulFileThis,
                                ULONG ulFilesTotal)
        {
        }

        virtual int OnFileExists(FEFileError *pfi)
        {
            return 0;
        }

        virtual int OnFileError(FEInstallJob *pJob,    // in: current install job, ptr can be NULL!
                                const ustring &ustrErrorMsg,
                                int iErrorRsp)      // in: possible response (ERSP_* flags)
        {
            return 0;
        }

        virtual VOID OnDiskFull(char cDriveLetter)
        {
        }

        virtual int OnFileLockedError(FEFileError *pfi,
                                      int iErrorCode)
        {
            return CBRC_UNLOCK;
        }

        virtual void DoneWithInstall(void)
        {
        }
};

/* ******************************************************************
 *
 *  Test Mode (-t)
 *
 ********************************************************************/

/*
 *@@ TestScriptMode:
 *
 *@@added V0.9.14 (2001-08-25) [umoeller]
 *@@changed V1.0.12 (2006-09-07) [pr]: added error message
 */

VOID TestScriptMode(PCSZ pcszScriptName,
                    const string &strWICPath,
                    CHAR cThousands)
{
    PSZ     pszScript = NULL;
    APIRET  arc = NO_ERROR;

    if (!(arc = doshLoadTextFile(pcszScriptName,
                                 &pszScript,
                                 NULL)))
    {
        HAB         hab = WinInitialize(0);
        WICLocals   Locals(hab,
                           cThousands); // V1.0.7 (2005-05-22) [pr]

        try
        {
            FERexx rexx(Locals);
            FEScriptBase *pScript = FEScriptBase::CreateScript(pszScript,
                                                               Locals,
                                                               rexx);
            // validate the pages and such
            // (new method V0.9.15 (2001-08-26) [umoeller])
            pScript->Validate();
        }
        catch(const BSExcptBase &X)
        {
            // base exception class: all exception classes
            // are derived from this
            // V1.0.21 (2015-01-31) [pr]
            CONVERT(Locals._, Description, X._ustr);
            printf("%s\n", pcszDescription);
            throw WICExcpt(CID_UNEXPECTED_CONDITION);
        }

        free(pszScript);

        printf("wic: Script looks OK.\n");
    }
    else  // V1.0.12 (2006-09-07) [pr]: added error message
        Error(CID_RESOURCENOTFOUND,
              "Script file \"%s\" not found.",
              pcszScriptName);
}

/* ******************************************************************
 *
 *  Install Mode (-i)
 *
 ********************************************************************/

/*
 * InstallMode:
 *      implementation for install mode ("wic -i").
 *
 *@@added V0.9.16 (2001-09-20) [umoeller]
 *@@changed V1.0.13 (2006-11-19) [pr]: @@fixes 851 and 890
 *@@changed V1.0.15 (2007-03-24) [pr]: Add Engine pointer to FERexx instance @@fixes 909
 *@@changed V1.0.23 (2019-01-17) [pr]: send exception messages to stderr
 */

VOID InstallMode(PCSZ pcszCID,          // in: CID file name
                 const string &strWICPath,    // in: WIC path
                 CHAR cThousands)
{
    HAB         hab = WinInitialize(0);

    WICLocals   Locals(hab,
                       cThousands); // V1.0.7 (2005-05-22) [pr]
    Locals._ulIfExistingNewer = FE_OVERWRITE; // V1.0.13 (2006-11-14) [pr]: @@fixes 890
    Locals._ulIfLocked = FE_UNLOCK; // V1.0.19 (2009-05-25) [pr]: @@fixes 1026

    ustring     ustrDatabasePath;
    ustrDatabasePath.assignCP(Locals._pCodecProcess, strWICPath);

    try
    {
        // initialize the database
        FEDatabase Database(Locals,
                            ustrDatabasePath);

        // set log file name V0.9.20 (2002-07-03) [umoeller]
        ustring ustrLogFilename(ustrDatabasePath);
                            // use database path also
        ustrLogFilename.appendUtf8("\\install.log");
        Locals.SetLogFilename(ustrLogFilename);

        // create an instance of the install engine
        WICInstallEngine Engine(Database,
                                Locals);
        Engine._pRexx->SetEngine(Engine);  // V1.0.15 (2007-03-24) [pr]: @@fixes 909

        ustring ustrCID;
        ustrCID.assignCP(Locals._pCodecProcess,
                         pcszCID);

        // apply the cid file on the engine
        FECID cid(Engine,
                  ustrCID);

        // V1.0.13 (2006-11-19) [pr]: @@fixes 851
        // This is a bit of a bodge, but it's necessary to make the CID deinstall
        // stuff work without needing the "archive" and "path" elements without a
        // rewrite.
        // Normally, when the archive is present the CID engine can create an
        // FEInstallJob object, but you can't do that when there is no archive.
        // So, we hack in the deinstall jobs directory to the deinstall packages
        // list below. We then have to pass the fact that we've done that to the
        // VerifySelections() and CreateDeinstallPackagesList() functions.
        // Note that there is no dependency checking for packages removed this
        // way using CID.
        list<FEDBPackage*> DeinstallPackagesList(STORE);
        cid.Apply(DeinstallPackagesList);

        // check if the selections are OK
        BOOL fGotDeinstallPackage = DeinstallPackagesList.count() ? TRUE : FALSE;
        if (Engine.VerifySelections(FALSE,   // do not prompt for missing dirs
                                    fGotDeinstallPackage)
           )
        {
            // 1) process KILLPROCESS attributes
            Engine.ConfigKillProcesses();

            // create a list of FEDBPackage instances
            // from all the FEArcPackages which have
            // been selected for de-installation

            if (Engine.CreateDeinstallPackagesList(DeinstallPackagesList))
            {
                // anything to be deinstalled:
                Engine.UpdateGlobalStatus(GSTAT_REMOVING);

                // V1.0.7 (2005-05-23) [pr]: Added this missing chunk to make deinstall work
                WICDatabaseStatus Status(Locals,
                                         DBT_DEINSTALL,
                                         DBT_DELETEFILES | DBT_UNDOCONFIG);
                Database.DeinstallOrVerify(hab,
                                           Status,
                                           DeinstallPackagesList,
                                           Status._ulTask,
                                           Status._flDeinstall);
            }

            // clean up list
            DeinstallPackagesList.clear();

            // 2) unpack files

            // TRUE means go ahead:
            Engine.Install(NULL);              // use FEInstallEngine's WICallback

            FEInstallJob *pWarpINSelfInstallJob = NULL;

            // success so far:
            // configure (CONFIG.SYS, WPS classes, objects)
            Engine.Configure(hab);

            // store packages in database
            Engine.Store(&pWarpINSelfInstallJob);
        }
    }
    catch(const BSExcptBase &X)
    {
        // base exception class: all exception classes
        // are derived from this
        // V1.0.7 (2005-05-23) [pr]: Changed for consistency
        CONVERT(Locals._, Description, X._ustr);
        fprintf(stderr, "%s\n", pcszDescription);
        throw WICExcpt(CID_UNEXPECTED_CONDITION);
    }

    WinTerminate(hab);
}

/*
 *@@ QueryArcMode:
 *      implementation for query mode ("wic -q").
 *
 *@@added V0.9.16 (2001-01-23) [umoeller]
 *@@changed V1.0.22 (2015-11-30) [pr]: added _fNoInstall
 *@@changed V1.0.22 (2015-12-03) [pr]: fix crash when unknown/not installed
 */

VOID QueryArcMode(PCSZ pcszArchive,
                  const string &strWICPath,
                  CHAR cThousands)
{
    HAB         hab = WinInitialize(0);

    WICLocals   Locals(hab,
                       cThousands); // V1.0.7 (2005-05-22) [pr]

    ustring     ustrDatabasePath;
    ustrDatabasePath.assignCP(Locals._pCodecProcess, strWICPath);

    Locals._fNoInstall = TRUE;
    try
    {
        // initialize the database
        FEDatabase Database(Locals,
                            ustrDatabasePath);

        ustring ustrArchiveFile;
        ustrArchiveFile.assignCP(Locals._pCodecProcess, pcszArchive);

        // create an instance of the install engine
        WICNoInstallEngine Engine(Database,
                                  Locals);

        // go parse the script
        Engine.AppendArchive(ustrArchiveFile);

        // now go dump the packages in the archive

        list<FEJobBase*>::iterator JobStart = Engine._pAllJobsList->begin(),
                                   JobEnd = Engine._pAllJobsList->end();
        for (;
             JobStart != JobEnd;
             JobStart++)
        {
            FEJobBase *pTemp = *JobStart;
            FEInstallJob *pJobThis;
            if (pJobThis = pTemp->IsInstallJob())
            {
                // tidied conversion V1.0.21 (2015-01-31) [pr]
                ustring ustrSix;
                pJobThis->_ArcPackage._PckID.CreateStringSix(ustrSix);

                CONVERT(Locals._, Six, ustr);
                printf("%s\n", pcszSix);
                switch (pJobThis->_ulInstallStatus)
                {
                    case INSTALLED_NO:
                        printf("  Not installed\n");
                    break;

                    // V1.0.22 (2015-12-03) [pr]: fix crash when unknown/not installed
                    case INSTALLED_IS_OLDER:
                    case INSTALLED_IS_NEWER:
                    case INSTALLED_IS_SAME:
                    {
                        const ustring &ustrTargetPath(pJobThis->_pDBPackageInstalled->QueryTargetPath());

                        CONVERT(Locals._, TargetPath, ustr);
                        switch (pJobThis->_ulInstallStatus)
                        {
                            case INSTALLED_IS_OLDER:
                                printf("  Installed version in \"%s\" is older (%s)\n",
                                       pcszTargetPath,
                                       pJobThis->_pDBPackageInstalled->_PckID._strVersion.c_str());
                            break;

                            case INSTALLED_IS_NEWER:
                                printf("  Installed version in \"%s\" is newer (%s)\n",
                                       pcszTargetPath,
                                       pJobThis->_pDBPackageInstalled->_PckID._strVersion.c_str());
                            break;

                            case INSTALLED_IS_SAME:
                                printf("  Current version installed in \"%s\"\n",
                                       pcszTargetPath);
                            break;
                        }

                        break;
                    }

                    default:
                        printf("  Unknown install status\n");
                    break;
                }
            }
        }
    }
    catch(const BSExcptBase &X)
    {
        // base exception class: all exception classes
        // are derived from this
        CONVERT(Locals._, Description, X._ustr);
        printf("%s\n", pcszDescription);
        throw WICExcpt(CID_UNEXPECTED_CONDITION);
    }

    WinTerminate(hab);
}

/*
 *@@ QueryPkgMode:
 *      implementation for query package mode ("wic -p").
 *
 *@@added V1.0.16 (2007-11-06) [pr]: @@fixes 1017
 *@@changed V1.0.23 (2019-01-17) [pr]: send exception messages to stderr
 */

int QueryPkgMode(PCSZ pcszPackage,
                 const string &strWICPath,
                 CHAR cThousands)
{
    int         rc = -1;
    HAB         hab = WinInitialize(0);

    WICLocals   Locals(hab,
                       cThousands);

    ustring     ustrDatabasePath;
    ustrDatabasePath.assignCP(Locals._pCodecProcess, strWICPath);

    try
    {
        // initialize the database
        FEDatabase Database(Locals,
                            ustrDatabasePath);
        ustring ustrID;
        ustrID.assignUtf8(pcszPackage);
        FEPackageID PckID(Locals,
                          ustrID,
                          TRUE);    // allow short format!
        const FEDBPackage *pDBPackage;

        if (pDBPackage = Database.FindDBPackage(PckID))
        {
            WIVersion v = pDBPackage->_PckID._version;
            const ustring &ustrPackageID(pDBPackage->QueryPackageID());

            CONVERT(Locals._, PackageID, ustr);
            printf("%s=%u.%u.%u.%u\n", pcszPackageID,
                   v._ulMajor, v._ulMinor, v._ulRevision, v._ulFixlevel);
            rc = 0;
        }
    }
    catch(const BSExcptBase &X)
    {
        // base exception class: all exception classes
        // are derived from this
        CONVERT(Locals._, Description, X._ustr);
        fprintf(stderr, "%s\n", pcszDescription);
        throw WICExcpt(CID_UNEXPECTED_CONDITION);
    }

    WinTerminate(hab);
    return rc;
}

/*
 * GenerateXCDMode:
 *      implementation for install mode ("wic -g").
 *
 *@@added V1.0.16 (2007-12-13) [pr]
 *@@changed V1.0.18 (2008-09-27) [pr]: default filename never worked @@fixes 1129
 *@@changed V1.0.23 (2019-01-17) [pr]: send exception messages to stderr
 */

VOID GenerateXCDMode(PCSZ pcszArchive,
                     PCSZ pcszScript,
                     const string &strWICPath,
                     CHAR cThousands)
{
    HAB         hab = WinInitialize(0);

    WICLocals   Locals(hab, cThousands);

    ustring     ustrDatabasePath;
    ustrDatabasePath.assignCP(Locals._pCodecProcess, strWICPath);

    // V1.0.18
    char        szScript[MAXPATHLEN];
    if (pcszScript[0] == 0)
    {
        // no CID script filename given:
        // use archive file with different extension
        CHAR    szDrive[_MAX_DRIVE],        // "C:"
                szDir[_MAX_DIR],            // "\test\"
                szFilestem[_MAX_FNAME],     // "*"
                szExt[_MAX_EXT];            // ".xcd"
        _splitpath((char *) pcszArchive, szDrive, szDir, szFilestem, szExt);
        strcpy(szExt, ".xcd");
        // strip directory information of source .WPI file;
        // write output to current directory
        sprintf(szScript, "%s%s", szFilestem, szExt);
        pcszScript = szScript;
    }

    printf("wic: Writing CID script to text file \"%s\"\n", pcszScript);
    try
    {
        // initialize the database
        FEDatabase Database(Locals,
                            ustrDatabasePath);

        ustring ustrArchiveFile;
        ustrArchiveFile.assignCP(Locals._pCodecProcess, pcszArchive);

        // create an instance of the install engine
        WICNoInstallEngine Engine(Database,
                                  Locals);
        Engine._pRexx->SetEngine(Engine);
        // go parse the script
        Engine.AppendArchive(ustrArchiveFile);

        ustring ustrCID;
        ustrCID.assignCP(Locals._pCodecProcess, pcszScript);

        // generate the cid file
        FECID cid(Engine,
                  ustrCID);
        cid.Write();
    }
    catch(const BSExcptBase &X)
    {
        // base exception class: all exception classes
        // are derived from this
        CONVERT(Locals._, Description, X._ustr);
        fprintf(stderr, "%s\n", pcszDescription);
        throw WICExcpt(CID_UNEXPECTED_CONDITION);
    }

    WinTerminate(hab);
}

typedef struct ReposCallBackInfo {
    WICLocals   *pLocals;
    FERexx      *pRexx;
    PCSZ        pcszArchivePath;
    PCSZ        pcszHostPath;
} ReposCallBackInfo;

/*
 *@@ MakeReposCallback:
 *
 *@@added V1.0.21 (2015-01-24) [pr]
 *@@changed V1.0.22 (2015-12-13) [pr]: prevent errors from exiting
 *@@changed V1.0.22 (2015-12-24) [pr]: handle external archives
 *@@changed V1.0.23 (2019-01-18) [pr]: send script exception messages to stderr
 */

APIRET XWPENTRY MakeReposCallback(const FILEFINDBUF3 *pfb3,
                                  PVOID pvCallback)
{
    ReposCallBackInfo *pInfo = (ReposCallBackInfo *) pvCallback;
    ustring ustrArchiveFile(pInfo->pLocals->_pCodecProcess, pInfo->pcszArchivePath);

    ustrArchiveFile.appendCP(pInfo->pLocals->_pCodecProcess, pfb3->achName);
    FEArchive *pArchive = NULL;

    try
    {
        pArchive = new FEArchive(*pInfo->pLocals,
                                 ustrArchiveFile);

        pArchive->ParseScript(*pInfo->pRexx);
    }
    catch(const FEScriptExcpt &X)
    {
        CONVERT(pInfo->pLocals->_, Description, X._ustr);
        CONVERT(pInfo->pLocals->_, ArchiveFile, ustr);
        fprintf(stderr, "%s:%s\n", pcszArchiveFile, pcszDescription);
    }
    catch(const FEFatalErrorExcpt &X)
    {
    }

    if (pArchive)
    {
        list<FEArcPackageBase*>::iterator PckStart = pArchive->_pPackagesList->begin(),
                                          PckEnd = pArchive->_pPackagesList->end();
        for (; PckStart != PckEnd; ++PckStart)
        {
            FEArcPackageBase *pPackageThis = *PckStart;

            DYNAMIC_CAST(FEArcPackagePck, pPckPckThis, pPackageThis);

            if (pPckPckThis)
            {
                ustring ustrSix;
                pPckPckThis->_PckID.CreateStringSix(ustrSix);

                printf("\"%s\"\t\"%s", ustrSix.GetBuffer(), pInfo->pcszHostPath);
                if (pPckPckThis->_pDecl->_Type == INTERNAL)
                    printf("%s\"\n", pfb3->achName);
                else
                {
                    const ustring ustrExternal(pPckPckThis->_pDecl->_ustrExternalArchive);

                    CONVERT(pInfo->pLocals->_, External, ustr);
                    printf("%s\"\n", pcszExternal);
                }
            }
        }

        delete pArchive;
    }

    return NO_ERROR;
}

/*
 *@@ MakeReposMode:
 *      implementation for Make Repository mode ("wic -m").
 *
 *@@added V1.0.21 (2015-01-24) [pr]
 *@@changed V1.0.22 (2015-11-30) [pr]: added _fNoInstall
 *@@changed V1.0.22 (2015-12-12) [pr]: fixed archive file/path name mess
 *@@changed V1.0.23 (2019-01-17) [pr]: send exception messages to stderr
 */

VOID MakeReposMode(PCSZ pcszArchive,
                   CHAR cThousands,
                   PCSZ pcszHostPath)
{
    HAB         hab = WinInitialize(0);
    WICLocals   Locals(hab, cThousands);
    string      strArchive(pcszArchive), strArchivePath;
    FERexx      *pRexx = NULL;
    char        c;

    Locals._fNoInstall = TRUE;
    c = strArchive[strArchive.length() - 1];
    if (c == '\\' || c == ':')
        strArchive.append("*.wpi");

    if (!strchr(strArchive.c_str(), '*') && !strchr(strArchive.c_str(), '?'))
        if (doshQueryDirExist(strArchive.c_str()))
            strArchive.append("\\*.wpi");

    strArchivePath = strArchive;
    for (size_t i = strArchivePath.length(); i; --i)
        if (strArchivePath[i - 1] != '\\' && strArchivePath[i - 1] != ':')
            strArchivePath.erase(i - 1);
        else
            break;

    try
    {
        pRexx = new FERexx(Locals);
        ReposCallBackInfo Info;

        Info.pLocals = &Locals;
        Info.pRexx = pRexx;
        Info.pcszArchivePath = strArchivePath.c_str();
        Info.pcszHostPath = pcszHostPath;
        doshForAllFiles(strArchive.c_str(),
                        FILE_ARCHIVED | FILE_READONLY,
                        MakeReposCallback,
                        &Info);
        delete pRexx;
    }
    catch(const BSExcptBase &X)
    {
        // base exception class: all exception classes
        // are derived from this
        CONVERT(Locals._, Description, X._ustr);
        fprintf(stderr, "%s\n", pcszDescription);
        delete pRexx;
        throw WICExcpt(CID_UNEXPECTED_CONDITION);
    }

    WinTerminate(hab);
}

/*
 *@@ NewUpdatesMode:
 *      implementation for New Updates mode ("wic -n").
 *
 *@@added V1.0.21 (2015-01-24) [pr]
 *@@changed V1.0.23 (2019-01-17) [pr]: send exception messages to stderr
 */

int NewUpdatesMode(PCSZ pcszRepository,
                   const string &strWICPath,
                   CHAR cThousands)
{
    int         rc = -1;
    HAB         hab = WinInitialize(0);
    APIRET      arc;
    PSZ         pszContent;
    ULONG       cbRead;

    WICLocals   Locals(hab,
                       cThousands);

    arc = doshLoadTextFile(pcszRepository,
                           &pszContent,
                           &cbRead);
    if (!arc)
    {
        try
        {
            ustring     ustrDatabasePath(Locals._pCodecProcess, strWICPath);

            // initialize the database
            FEDatabase Database(Locals,
                                ustrDatabasePath);

            string strContent(pszContent), strLastArchive;
            BSTokenizer tokLines(strContent, "\r\n");

            free(pszContent);
            list<string *>::iterator start = tokLines.begin(),
                                     end = tokLines.end();
            for (; start != end; ++start)
            {
                BSTokenizer tokString(**start, "\t", TRUE);

                if (tokString.Size() > 1)  // 2019-10-22 allow >2
                {
                    ustring ustrID;
                    ustrID.assignUtf8(tokString.GetString(0));
                    PCSZ pcszArchive = tokString.GetString(1);
                    FEPackageID PckID(Locals,
                                      ustrID,
                                      TRUE);    // allow short format!
                    const FEDBPackage *pDBPackage;

                    if (pDBPackage = Database.FindDBPackage(PckID))
                    {
                        WIVersion vDB = pDBPackage->_PckID._version,
                                  vUpdate = PckID._version;

                        if (   (vUpdate.Compare(vDB) == IDCOMP_THISNEWER)
                            && (strcmp(strLastArchive.c_str(), pcszArchive))
                           )
                        {
                            strLastArchive.assign(pcszArchive);
                            printf(strchr(pcszArchive, ' ') ? "\"%s\"\n" : "%s\n",
                                   pcszArchive);
                            rc = 0;
                        }
                    }
                }
            }
        }
        catch(const BSExcptBase &X)
        {
            // base exception class: all exception classes
            // are derived from this
            CONVERT(Locals._, Description, X._ustr);
            fprintf(stderr, "%s\n", pcszDescription);
            throw WICExcpt(CID_UNEXPECTED_CONDITION);
        }
    }
    else
        Error(CID_IOERROR,
              "Error reading repository list \"%s\".",
              pcszRepository);

    WinTerminate(hab);
    return rc;
}

/*
 *@@ ListInstalledMode:
 *      implementation for List Installed mode ("wic -L").
 *
 *@@added V1.0.23 (2016-09-22) [pr]
 *@@changed V1.0.23 (2019-01-17) [pr]: send exception messages to stderr
 */

VOID ListInstalledMode(const string &strWICPath,
                       CHAR cThousands)
{
    int         rc = -1;
    HAB         hab = WinInitialize(0);

    WICLocals   Locals(hab,
                       cThousands);

    ustring     ustrDatabasePath;
    ustrDatabasePath.assignCP(Locals._pCodecProcess, strWICPath);

    try
    {
        // initialize the database
        FEDatabase Database(Locals,
                            ustrDatabasePath);

        list<FEDBPackage*>::iterator pckBegin = Database._DBPackagesList.begin(),
                                     pckEnd = Database._DBPackagesList.end();

        for(; pckBegin != pckEnd; ++pckBegin)
        {
            ustring ustrIDSix;

            (*pckBegin)->_PckID.CreateStringSix(ustrIDSix);
            CONVERT(Locals._, IDSix, ustr);
            printf("%s\n", pcszIDSix);
        }
    }
    catch(const BSExcptBase &X)
    {
        // base exception class: all exception classes
        // are derived from this
        CONVERT(Locals._, Description, X._ustr);
        fprintf(stderr, "%s\n", pcszDescription);
        throw WICExcpt(CID_UNEXPECTED_CONDITION);
    }

    WinTerminate(hab);
}

