/*
 * gui_trad_nb_dlgproc.h
 *  Header file for gui_notebook.cpp
 *
 *  Copyright (C) 1999-2000 Teemu Ahola.
 *
 */



#ifndef _GUI_TRAD_NB_DLGPROC_H_
#define _GUI_TRAD_NB_DLGPROC_H_


#define USER_CREATESCRIPTTEXT               WM_USER + 200
#define USER_CFGSYS_SETDLGITEMS             WM_USER + 201
#define USER_CFGSYS_SETCNTRLSTATES          WM_USER + 202
#define USER_OBJECT_SETDLGITEMS             WM_USER + 203
#define USER_REGCLASS_SETDLGITEMS           WM_USER + 204
#define USER_REPCLASS_SETDLGITEMS           WM_USER + 205
#define USER_REQUIRES_SETDLGITEMS           WM_USER + 206
#define USER_EXECUTE_SETDLGITEMS            WM_USER + 207
#define USER_CLEARPROFILE_SETDLGITEMS       WM_USER + 208
#define USER_WRITEPROFILE_SETDLGITEMS       WM_USER + 209
#define USER_CREATESCRIPTBROWSERTEXT        WM_USER + 210


// Predefined text strings.
    // Location combo box.
#define TEXT_SYSTEMFOLDER_WPNOWHERE         "<WP_NOWHERE>"
#define TEXT_SYSTEMFOLDER_WPDESKTOP         "<WP_DESKTOP>"
#define TEXT_SYSTEMFOLDER_WPOS2SYS          "<WP_OS2SYS>"
#define TEXT_SYSTEMFOLDER_WPTEMPS           "<WP_TEMPS>"
#define TEXT_SYSTEMFOLDER_WPCONFIG          "<WP_CONFIG>"
#define TEXT_SYSTEMFOLDER_WPSTART           "<WP_START>"
#define TEXT_SYSTEMFOLDER_WPINFO            "<WP_INFO>"
#define TEXT_SYSTEMFOLDER_WPDRIVERS         "<WP_DRIVERS>"
#define TEXT_SYSTEMFOLDER_PROMPTS           "<WP_PROMPTS>"
#define TEXT_SYSTEMFOLDER_TOOLS             "<WP_TOOLS>"
#define TEXT_SYSTEMFOLDER_GAMES             "<WP_GAMES>"
    // Config combo box.
#define TEXT_SETUPSTRING_EXENAME            "EXENAME="
#define TEXT_SETUPSTRING_OBJECTID           "OBJECTID="
    // Target combo box.
#define TEXT_TARGET_DEFAPPPATH              "$(WARPIN_DEFAULTAPPSPATH)\\"
#define TEXT_TARGET_DEFTOOLPATH             "$(WARPIN_DEFAULTTOOLSPATH)\\"
#define TEXT_TARGET_BOOTDRIVER              "?:\\"
#define TEXT_TARGET_PCKINDEX                "$(i)"
#define TEXT_TARGET_PCK                     "$(vendor\\application\\package)"
#define TEXT_TARGET_ENV                     "$(environment variable)"



typedef struct _PCKDLGINFO
    {
    ScriptPackage *pPackage;
    USHORT usSelectedItem;
    HWND hwndObjWnd;
    } PCKDLGINFO, *PPCKDLGINFO;


typedef struct
    {
    ScriptWarpIN *pWarpIN;
    USHORT usSelectedItem;
    HWND hwndObjWnd;
    } SCRIPTDLGINFO, *PSCRIPTDLGINFO;

typedef struct
    {
    PFNWP OldProc;
    } OLDPROC;




MRESULT EXPENTRY fnTradGeneralNBPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1, MPARAM mp2);
MRESULT EXPENTRY fnTradDescriptionNBPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                             MPARAM mp2);
MRESULT EXPENTRY fnTradKeywordsNBPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                          MPARAM mp2);
MRESULT EXPENTRY fnTradConfigsysPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                         MPARAM mp2);
MRESULT EXPENTRY fnTradObjectPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1, MPARAM mp2);
MRESULT EXPENTRY fnTradBrowserNBPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                          MPARAM mp2);
MRESULT EXPENTRY fnTradRegisterClassPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                              MPARAM mp2);
MRESULT EXPENTRY fnTradReplaceClassPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                             MPARAM mp2);
MRESULT EXPENTRY fnTradRequiresPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                         MPARAM mp2);
MRESULT EXPENTRY fnTradExecutePageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                        MPARAM mp2);
MRESULT EXPENTRY fnTradClearProfilePageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                            MPARAM mp2);
MRESULT EXPENTRY fnTradWriteProfilePageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                            MPARAM mp2);
MRESULT EXPENTRY fnTradWarpINPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                       MPARAM mp2);
MRESULT EXPENTRY fnTradScriptPageProc(HWND hwndDlg, ULONG msg, MPARAM mp1,
                                      MPARAM mp2);
MRESULT EXPENTRY fnTradScriptBrowserPageProc (HWND hwndDlg, ULONG msg, MPARAM mp1,
                                              MPARAM mp2);
MRESULT EXPENTRY fnTradTextDlgProc(HWND hwndDlg, ULONG msg, MPARAM mp1, MPARAM mp2);
MRESULT EXPENTRY fnTradReadmeDlgProc(HWND hwndDlg, ULONG msg, MPARAM mp1, MPARAM mp2);
MRESULT EXPENTRY fnTradCntrDlgProc(HWND hwndDlg, ULONG msg, MPARAM mp1, MPARAM mp2);
MRESULT EXPENTRY fnTradCnfgDlgProc(HWND hwndDlg, ULONG msg, MPARAM mp1, MPARAM mp2);
MRESULT EXPENTRY fnCnfgLbox(HWND hwndWnd, ULONG msg, MPARAM mp1, MPARAM mp2);




#endif

