
/*
 *              WicPM - WarpIN Archive Creator for PM
 *                  (c) Copyright Teemu Ahola 2000
 *
 *@@ sourcefile: wicpm.cpp
 *  Main source code file for wicpm.
 *  This file contains PM-specific stuff for WarpIN Archive Creator for PM.
 *
 *  Other project files:
 *      wicpm.h
 *          .
 *          .
 *          .
 *      wicpmres.h
 *      wicpm.dlg
 *      wicpm.rc
 *      helpers\winh.h          // created by Ulrich M”ller
 *      helpers\comctl.h        // created by Ulrich M”ller
 *      wiarchive\wiarchive.h   // created by Jens B„ckman and Ulrich M”ller
 *
 *  File descriptions: (Detailed descriptions can be found from specific files)
 *
 *
 *  This program belongs to WarpIN project founded by Jens B„ckman and Ulrich
 *  M”ller. I joined in the project on July 1999 and my job is to develope
 *  PM version of wic.exe which is WarpIN archive creator utility created by
 *  Ulrich M”ller. With this program end user can easily create WarpIN archives
 *  and he/she doesn't have to bother to learn WarpIN script language althought
 *  it is not very complex. This program uses WIArchive class created by
 *  Jens B„ckman and Ulrich M”ller and compression library is libbzip created
 *  by Julian R Seward.
 *
 *  The frontend and the backend of the program is now rewritted which enables
 *  further developement of the gui. I have planned to add some kind of wizard mode
 *  like WinZip in M$ Window$ environment. This new frontend and backend design makes
 *  it easier to add different user interfaces.
 *
 *
 *  Copyright (C) 1999-2000 Teemu Ahola.
 *      This program is free software; you can redistribute it and/or modify
 *      it under the terms of the GNU General Public License as published by
 *      the Free Software Foundation, in version 2 as it comes in the COPYING
 *      file of this distribution.
 *      This program is distributed in the hope that it will be useful,
 *      but WITHOUT ANY WARRANTY; without even the implied warranty of
 *      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *      GNU General Public License for more details.
 *
 *  Major incidents are listed here:
 *
 *  History: DD.MM.YYYY - the name of the modifier
 *      ??.07.1999-22.11.1999 - Teemu Ahola
 *          WicPM was under HEAVY developement so no history is available.
 *          Sorry.
 *      23.11.1999 - Teemu Ahola
 *          There is still a lot to do. I have problems with page script container
 *          and I had debuggin problems because I couldn't add any break points to the
 *          code because VACPP debugged complained about PM resource interlock althought
 *          program itself (almost) worked :(. I solved the problem by reinstalling OS/2.
 *          This problem seems to occur when Fixpack 10 is installed. I am not sure about
 *          other Fixpaks. Problems with WarpIN too. WarpIN sometimes can install archives
 *          created by WicPM but sometimes doesn't. It seems that when files are selected
 *          from default directory and installation path is same WarpIN seems to install
 *          files althought it actually doesn't. Sometimes WarpIN complains:
 *              OS/2 reported following error:
 *                  The system cannot open the device or file specified.
 *          Very strange indeed.
 *      11.12.1999 - Teemu Ahola
 *          I am working with split bars. Now there is two containers one for
 *          packages and one for files.
 *      22.12.1999 - Teemu Ahola
 *          Splitbar works now althought strange vertical line appears if the
 *          splitbar is moved to right. Now there is an object window in separate
 *          thread which will process all lenghty and hard jobs. This way main
 *          thread is free to respond user input. I think that WarpIN compatibility
 *          problems with archives created by WicPM are caused by script problems in
 *          WicPM because if I just add files to archive and later add script
 *          with wic.exe then WarpIN seems to install packages.
 *      1.1.2000  (notice: NEW MILLENNIUM!) - Teemu Ahola
 *          Yep. It is year 2000 now. I added more comments. Nothing special.
 *      4.1.2000 - Teemu Ahola
 *          I made some modifications to thObjectWndThread function so
 *          initialization of the main window's containers works now always.
 *          And I added more comments too. I am still wondering why WarpIN
 *          doesn't accept script created by WicPM. Script looks OK to me.
 *      10.1.2000 - Teemu Ahola
 *          The compatibility problem did not script related. First char in
 *          path string in WIArcHeader structure must be set NUL. Otherwice
 *          there can be scrap in path string and WIArchive try create such path
 *          and WarpIN will crash.
 *      16.1.2000 - Teemu Ahola
 *          More jobs are now delegated to the object window thread. New improved
 *          method for changing container records is on use.
 *      22.1.2000 - Teemu Ahola
 *          I started to develope new WarpIN script class to simplify creating
 *          of script and for database use.
 *      7.2.2000 - Teemu Ahola
 *          WarpIN script class is still under heavy developement. Huh! It is
 *          harder than I expected.
 *      19.2.2000 - Teemu Ahola
 *          Still working with the class and help files.
 *      29.3.2000 - Teemu Ahola
 *          Working with the class. I had some computer related problems which
 *          caused some delay.
 *      31.3.2000 - Teemu Ahola
 *          I made installation path validation check routine to thArcCreatingThread.
 *      1.4.2000 - Teemu Ahola
 *          WicPM can now install itself. (But the option is disabled. 31.5.2000 - TA)
 *      11.4.2000 - Teemu Ahola
 *          I started to rework source codes.
 *      5.5.2000 - Teemu Ahola
 *          There was a little delay on developement.
 *      18.5.2000 - Teemu Ahola
 *          I am still reworking the sources.
 *      21.5.2000 - Teemu Ahola
 *          For some reason I had to made my own assign operator for ScriptCreateObject
 *          class althought as far as I know that would not be necessary.
 *      31.5.2000 - Teemu Ahola
 *          Working with ScriptGroup class.
 *      14.6.2000 - Teemu Ahola
 *          I don't get list<> thing to work so I have to use linklist.c functions
 *          instead.
 *      6.7.2000 - Teemu Ahola
 *          Script handling is ready. Error handling and some other stuff still missing
 *          but most of the thing is working so I can use it now in WicPM.
 *      9.7.2000 - Teemu Ahola
 *          I had to limit class configuration entry field text length in OBJECT page
 *          to 256 because original 1024 seemed to be too long. Strage static variable
 *          overwriting was occurred when adding OBJECT.
 *      21.7.2000 - Teemu Ahola
 *          I found a critical bug. Message data structure in object window procedure
 *          was destroyed too soon and that caused strange craches.
 *      25.7.2000 - Teemu Ahola
 *          Some kind of exception handling is working now. Not very sophisticated but
 *          still...
 *      26.7.2000 - Teemu Ahola
 *          List<> from STLPort works now so I start to use it.
 *
 *
 *
 *  Contact:
 *  Teemu Ahola
 *      E-MAIL: teahola@ratol.fi
 *              (tahola@dlc.fi)
 *
 */

 /* Bugs:

    ToDo:

  */


#define INCL_PM
#define INCL_WIN
#define INCL_DOSFILEMGR
#define INCL_DOSERRORS
#define INCL_DOSPROCESS
#define INCL_DOSSEMAPHORES
#define INCL_WINSHELLDATA
#define INCL_DOSEXCEPTIONS
#include <os2.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include <time.h>               // needed for WIFileHeader

#include "setup.h"

#include <setjmp.h>                 // needed for except.h.
#include <assert.h>                 // needed for except.h.

#include "helpers\dosh.h"           // Helper functions.
#include "helpers\comctl.h"         // progress bar from Ulrich M”ller.
#include "helpers\linklist.h"
#include "helpers\nlscache.h"
#include "helpers\xstring.h"        // V0.9.12 (2001-05-31) [umoeller]

#include "cppbase\bs_base.h"           // V0.9.14 (2001-07-07) [umoeller]
#include "cppbase\bs_string.h"         // V0.9.12 (2001-05-31) [umoeller]
#include "cppbase\bs_list.h"           // V0.9.14 (2001-07-07) [umoeller]

#include "wicpm\script.hpp"

#include "wiarchive\wiarchive.h"    // WIArchive class created by Jens B„ckman.

#include "wicpm\wicpm.h"
#include "wicpm\gui_objwnd.h"
#include "wicpm\gui_trad_cntr.h"
#include "wicpm\gui_wicpm.h"
#include "wicpm\wicpmres.h"
#include "wicpm\gui_helpers.h"

#include "bl_wicpm.h"

#include "helpers\except.h"


// Function prototypes.
FILE* APIENTRY ExceptOpenLogFile(VOID);
USHORT InitializeSemaphores(HEV *);
USHORT InitializeNLSStrings(NLSSTRINGS *);
USHORT DeleteSemaphores(HEV);
VOID ReadSettings(PWICPMINFO);
VOID SaveSettings(PWICPMINFO);

/****************************************************************************
 *@@ main
 *  Program entry point. First there is some initializations and object window
 *  thread creating. After that main window is created.
 */
INT main(INT argc, CHAR *argv[])
    {
    QMSG qmsg;
    WICPMINFO wicPMInfo;
    //EXCEPTSTRUCT exept1;

    // register exception hooks for helpers\except.c


    TRY_LOUD(exept1)
        {
        // First get anchor block handle.
        if (!(wicPMInfo.hab = WinInitialize(0)))
            return 1;

        wicPMInfo.usMode = WICPM_MODE_TRADITIONAL;
        // wicPMInfo.usMode = ParseArguments(argc, argv);

        //ReadSettings(&wicPMInfo);

        // InstallWicPM(&wicPMInfo);
        strcpy(wicPMInfo.szWicPMPath, argv[0]);


        // Initialize semaphores.
        if (InitializeSemaphores(&wicPMInfo.hevEventMainWndInited))
            return 3;
        // Set semaphore to object window thread info.
        wicPMInfo.objWndThreadInfo.
            hevEventMainInitialized = wicPMInfo.hevEventMainWndInited;

        // Initialize string table.
        nlsInitStrings(wicPMInfo.hab, NULLHANDLE, NULL, 0);
        InitializeNLSStrings(&wicPMInfo.nlsStrings);

        // Initialize object window thread and store returned thread ID value.
        wicPMInfo.pidObjWndThread =
            guiInitializeObjWndThread(&wicPMInfo.objWndThreadInfo);

        // Initialize gui.
        if (guiInitialize(wicPMInfo.hab, wicPMInfo.usMode, wicPMInfo.nlsStrings,
                         &wicPMInfo.hmq))
            return 4;

        // Depending arguments go different mode:
        switch (wicPMInfo.usMode)
            {
            case WICPM_MODE_NOMODE:
                {
                // Show warning message
                break;
                }
            case WICPM_MODE_TRADITIONAL:
                {
                guiBeginTraditionalMode(wicPMInfo.hab,
                                        wicPMInfo.objWndThreadInfo.hwndObjectWnd,
                                        wicPMInfo.szArchiveFile,
                                        wicPMInfo.hevEventMainWndInited,
                                        &wicPMInfo.objWndThreadInfo.hwndMainWndClient,
                                        &wicPMInfo.hmq);
                break;
                }
            }
        }
    CATCH(exept1)
        {
        } END_CATCH();

    //SaveSettings(&wicPMInfo);
    guiClearUp(&wicPMInfo);
    // Delete semaphores.
    DeleteSemaphores(wicPMInfo.hevEventMainWndInited);
    // Release anchor block.
    WinTerminate(wicPMInfo.hab);
    return 0;
    }




/************************************************************************************
 *@@ ExceptOpenLogFile:
 *  A hook for exceptions, registered with excRegisterHooks.
 *  Derived from WarpIN.
 */

FILE* APIENTRY ExceptOpenLogFile(VOID)
{
    CHAR        szFileName[CCHMAXPATH];
    FILE        *file;
    DATETIME    DT;

    // ULONG ulCopied;

    sprintf(szFileName, "%c:\\%s", doshQueryBootDrive(), "wicpmtrp.log");
    file = fopen(szFileName, "a");
    if (file)
    {
        string fmtStr;
        for(ULONG i = WPMSI_TRAPMESSAGE1; i <= WPMSI_TRAPMESSAGE4; ++i)
            fmtStr += nlsGetString(i);

        DosGetDateTime(&DT);
        fprintf(file, fmtStr.c_str(),
            DT.year, DT.month, DT.day,
            DT.hours, DT.minutes, DT.seconds,
            szFileName, BLDLEVEL_VERSION, __DATE__);
    }
    return (file);
}




/*********************************************************************************
 *@@InitializeSemaphores
 *  Initializes semaphores used in this program.
 *
 */
USHORT InitializeSemaphores(HEV *hevEvent)
    {
    return DosCreateEventSem (SEM_MAINWNDINIT, hevEvent,
        DC_SEM_SHARED, FALSE);
    }


/*********************************************************************************
 *@@InitializeNLSStrings
 *  Initializes NLS strings. Strings are loaded from message file.
 *
 */
USHORT InitializeNLSStrings(NLSSTRINGS *nlsStrings)
    {
    (*nlsStrings).pszMainWinTitle = (PSZ) nlsGetString(WPMSI_MAINWND_TITLE);
    (*nlsStrings).pszMainWndPckCont = (PSZ) nlsGetString(WPMSI_MAINWND_PACKAGES);
    (*nlsStrings).pszMainWndFileCont = (PSZ) nlsGetString(WPMSI_MAINWND_FILES);
    (*nlsStrings).pszTitleGeneral = (PSZ) nlsGetString(WPMSI_TITLE_GENERAL);
    (*nlsStrings).pszTabGeneral = (PSZ) nlsGetString(WPMSI_TAB_GENERAL);
    (*nlsStrings).pszTitleDescription = (PSZ) nlsGetString(WPMSI_TITLE_DESCR);
    (*nlsStrings).pszTabDescription = (PSZ) nlsGetString(WPMSI_TAB_DESCR);
    (*nlsStrings).pszTitleKeywords = (PSZ) nlsGetString(WPMSI_TITLE_KEYWORDS);
    (*nlsStrings).pszTabKeywords = (PSZ) nlsGetString(WPMSI_TAB_KEYWORDS);
    (*nlsStrings).pszTitleConfigSys = (PSZ) nlsGetString(WPMSI_TITLE_CONFIGSYS);
    (*nlsStrings).pszTabConfigSys = (PSZ) nlsGetString(WPMSI_TAB_CONFIGSYS);
    (*nlsStrings).pszTitleObject = (PSZ) nlsGetString(WPMSI_TITLE_OBJECT);
    (*nlsStrings).pszTabObject = (PSZ) nlsGetString(WPMSI_TAB_OBJECT);
    (*nlsStrings).pszTitleWPSClassRegister = (PSZ) nlsGetString(WPMSI_TITLE_CLASSREG);
    (*nlsStrings).pszTabWPSClassRegister = (PSZ) nlsGetString(WPMSI_TAB_CLASSREG);
    (*nlsStrings).pszTitleWPSClassReplace = (PSZ) nlsGetString(WPMSI_TITLE_CLASSREPL);
    (*nlsStrings).pszTabWPSClassReplace = (PSZ) nlsGetString(WPMSI_TAB_CLASSREPL);
    (*nlsStrings).pszTitleRequires = (PSZ) nlsGetString(WPMSI_TITLE_REQUIRES);
    (*nlsStrings).pszTabRequires = (PSZ) nlsGetString(WPMSI_TAB_REQUIRES);
    (*nlsStrings).pszTitleExecute = (PSZ) nlsGetString(WPMSI_TITLE_EXECUTE);
    (*nlsStrings).pszTabExecute = (PSZ) nlsGetString(WPMSI_TAB_EXECUTE);
    (*nlsStrings).pszTitleClearProfile = (PSZ) nlsGetString(WPMSI_TITLE_PRFCLEAR);
    (*nlsStrings).pszTabClearProfile = (PSZ) nlsGetString(WPMSI_TAB_PRFCLEAR);
    (*nlsStrings).pszTitleWriteProfile = (PSZ) nlsGetString(WPMSI_TITLE_PRFWRITE);
    (*nlsStrings).pszTabWriteProfile = (PSZ) nlsGetString(WPMSI_TAB_PRWWRITE);
    (*nlsStrings).pszTitleBrowser = (PSZ) nlsGetString(WPMSI_TITLE_BROWSER);
    (*nlsStrings).pszTabBrowser = (PSZ) nlsGetString(WPMSI_TAB_BROWSER);
    (*nlsStrings).pszOpenFile = (PSZ) nlsGetString(WPMSI_OPENFILE);
    (*nlsStrings).pszTabWarpIN = "WARPIN";
    (*nlsStrings).pszTitleWarpIN = (PSZ) nlsGetString(WPMSI_TITLE_WARPIN);
    (*nlsStrings).pszTabHead = "HEAD";
    (*nlsStrings).pszTitleHead = (PSZ) nlsGetString(WPMSI_TITLE_HEAD);
    (*nlsStrings).pszTabGroup = "GROUP";
    (*nlsStrings).pszTitleGroup = (PSZ) nlsGetString(WPMSI_TITLE_GROUP);
    (*nlsStrings).pszTabBody = "BODY";
    (*nlsStrings).pszTitleBody = (PSZ) nlsGetString(WPMSI_TITLE_BODY);
    (*nlsStrings).pszTabPage = "PAGE";
    (*nlsStrings).pszTitlePage = (PSZ) nlsGetString(WPMSI_TITLE_PAGE);

    return 0;
    }



/*********************************************************************************
 *@@DeleteSemaphores
 *  Deletes semaphores used in this program.
 *
 */
USHORT DeleteSemaphores(HEV hevEvent)
    {
    return DosCloseEventSem (hevEvent);
    }





/*
 *@@ReadSettings
 *  Read user settings from OS2.INI file.
 */

VOID ReadSettings(PWICPMINFO pWicPMInfo)
{
    ULONG ulMaxSize = CCHMAXPATH;
    PrfQueryProfileString(HINI_USERPROFILE, INIAPP_WICPM, INIKEY_WICPMPATH,
                          "C:\\", (PVOID)pWicPMInfo->szWicPMPath, ulMaxSize);
}

/*
 *@@ gshrSaveSettings:
 *      this saves the user settings back into WARPIN.INI.
 */

VOID SaveSettings(PWICPMINFO pWicPMInfo)
{
    PrfWriteProfileString(HINI_USERPROFILE, INIAPP_WICPM, INIKEY_WICPMPATH,
                          pWicPMInfo->szWicPMPath);
}

