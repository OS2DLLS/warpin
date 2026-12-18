
/*
 * wicpm.h
 *  Header file for wicpm.c
 *
 *  This file contains declarations wich are platform-specific, in
 *  this case specific to OS/2 Presentation Manager (PM).
 *
 *  Copyright (C) 1998-1999 Teemu Ahola.
 *
 */


#ifndef _WICPM_H_
#define _WICPM_H_


// Semaphore name
#define SEM_MAINWNDINIT             "\\SEM32\\THREAD1\\MAINWNDINITIALIZED"
#define SEM_STATUSDLGREADY          "\\SEM32\\THREAD1\\STATUSDLGREADY"

// WicPM profile keys for OS2.ini file.
#define INIAPP_WICPM                "WicPM"
#define INIKEY_WICPMPATH            "WicPM Path"
#define INIKEY_MAINWINSIZEPOS       "Main window size and position"
#define INIKEY_MAINWINSPLITBARPOS   "Main window split bar position"

#define WPOBJID_WARPINFOLDER        "<WARPIN_FOLDER>"
#define WPOBJID_WICPMEXE            "<WICPM_EXE>"


#define THREADSTACKSIZE             20960

// WicPM gui modes.
#define WICPM_MODE_NOMODE               0
#define WICPM_MODE_TRADITIONAL          1


typedef struct _NLSSTRINGS
    {
    PSZ                 pszMainWinTitle;
    PSZ                 pszMainWndPckCont;
    PSZ                 pszMainWndFileCont;

    // Add package dialog notebook strings.
    PSZ                 pszTitleGeneral;
    PSZ                 pszTabGeneral;
    PSZ                 pszTitleDescription;
    PSZ                 pszTabDescription;
    PSZ                 pszTitleKeywords;
    PSZ                 pszTabKeywords;
    PSZ                 pszTitleConfigSys;
    PSZ                 pszTabConfigSys;
    PSZ                 pszTitleObject;
    PSZ                 pszTabObject;
    PSZ                 pszTitleWPSClassRegister;
    PSZ                 pszTabWPSClassRegister;
    PSZ                 pszTitleWPSClassReplace;
    PSZ                 pszTabWPSClassReplace;
    PSZ                 pszTitleRequires;
    PSZ                 pszTabRequires;
    PSZ                 pszTitleExecute;
    PSZ                 pszTabExecute;
    PSZ                 pszTitleClearProfile;
    PSZ                 pszTabClearProfile;
    PSZ                 pszTitleWriteProfile;
    PSZ                 pszTabWriteProfile;
    PSZ                 pszTitleBrowser;
    PSZ                 pszTabBrowser;
    PSZ                 pszOpenFile;
    PSZ                 pszTabWarpIN;
    PSZ                 pszTitleWarpIN;
    PSZ                 pszTabHead;
    PSZ                 pszTitleHead;
    PSZ                 pszTabGroup;
    PSZ                 pszTitleGroup;
    PSZ                 pszTabBody;
    PSZ                 pszTitleBody;
    PSZ                 pszTabPage;
    PSZ                 pszTitlePage;

    _NLSSTRINGS()
        {
        pszMainWinTitle = NULL;
        pszMainWndPckCont = NULL;
        pszMainWndFileCont = NULL;
        pszTitleGeneral = NULL;
        pszTabGeneral = NULL;
        pszTitleDescription = NULL;
        pszTabDescription = NULL;
        pszTitleKeywords = NULL;
        pszTabKeywords = NULL;
        pszTitleConfigSys = NULL;
        pszTabConfigSys = NULL;
        pszTitleObject = NULL;
        pszTabObject = NULL;
        pszTitleWPSClassRegister = NULL;
        pszTabWPSClassRegister = NULL;
        pszTitleWPSClassReplace = NULL;
        pszTabWPSClassReplace = NULL;
        pszTitleRequires = NULL;
        pszTabRequires = NULL;
        pszTitleExecute = NULL;
        pszTabExecute = NULL;
        pszTitleClearProfile = NULL;
        pszTabClearProfile = NULL;
        pszTitleWriteProfile = NULL;
        pszTabWriteProfile = NULL;
        pszTitleBrowser = NULL;
        pszTabBrowser = NULL;
        pszOpenFile = NULL;
        pszTabWarpIN = NULL;
        pszTitleWarpIN = NULL;
        pszTabHead = NULL;
        pszTitleHead = NULL;
        pszTabGroup = NULL;
        pszTitleGroup = NULL;
        pszTabBody = NULL;
        pszTitleBody = NULL;
        pszTabPage = NULL;
        pszTitlePage = NULL;
        }
    } NLSSTRINGS, *PNLSSTRINGS;

#endif

