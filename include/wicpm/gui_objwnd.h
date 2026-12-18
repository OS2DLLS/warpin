

#ifndef _GUI_OBJWND_H_
#define _GUI_OBJWND_H_


#define IDD_OBJWND

#define REMOVE_PREV_RECORDS                     100

#define USER_INITMAINCNTRS                      WM_USER + 1111
#define USER_MAINCNTRSINITIALIZED               WM_USER + 1112
#define USER_THREADINITIALIZED                  WM_USER + 1113
#define USER_ADDFILES                           WM_USER + 1114
#define USER_INIT_OBJECT_LISTBOX                WM_USER + 1115
#define USER_OBJECT_LISTBOX_INITIALIZED         WM_USER + 1116
#define USER_INIT_REGCLASS_LISTBOX              WM_USER + 1117
#define USER_REGCLASS_LISTBOX_INITIALIZED       WM_USER + 1118
#define USER_INIT_REPCLASS_LISTBOX              WM_USER + 1119
#define USER_REPCLASS_LISTBOX_INITIALIZED       WM_USER + 1120
#define USER_INIT_REQUIRES_LISTBOX              WM_USER + 1121
#define USER_REQUIRES_LISTBOX_INITIALIZED       WM_USER + 1122
#define USER_INIT_EXECUTE_LISTBOX               WM_USER + 1123
#define USER_EXECUTE_LISTBOX_INITIALIZED        WM_USER + 1124
#define USER_INIT_CLEARPROFILE_LISTBOX          WM_USER + 1125
#define USER_CLEARPROFILE_LISTBOX_INITIALIZED   WM_USER + 1126
#define USER_INIT_WRITEPROFILE_LISTBOX          WM_USER + 1127
#define USER_WRITEPROFILE_LISTBOX_INITIALIZED   WM_USER + 1128
#define USER_ADDRECORDS_PACKAGECNTR             WM_USER + 1129
#define USER_PACKAGECNTR_RECORDSADDED           WM_USER + 1130
#define USER_UPDATERECORD_PACKAGECNTR           WM_USER + 1131
#define USER_PACKAGECNTR_RECORDUPDATED          WM_USER + 1132
#define USER_ADDRECORDS_FILECNTR                WM_USER + 1135
#define USER_FILECNTR_RECORDSADDED              WM_USER + 1136
#define USER_ADDFILES_DBRECCNTR                 WM_USER + 1137
#define USER_DBRECCNTR_FILESADDED               WM_USER + 1138
#define USER_REMOVEFILE_DBRECCNTR               WM_USER + 1139
#define USER_DBRECCNTR_FILEREMOVED              WM_USER + 1140
#define USER_INIT_PAGE_CONTAINER                WM_USER + 1141
#define USER_PAGE_CONTAINER_INITIALIZED         WM_USER + 1142



/* OBJWNDTHREADINFO
 *  Structure for object window thread.
 */
typedef struct _OBJWNDTHREADINFO
    {
        // Initialized by the main thread
    HWND            hwndMainWndClient;
    //HWND            hwndMainMenu;
    //HWND            hwndSplitWnd;
    //HWND            hwndPckContainer;
    //HWND            hwndFileContainer;
    BOOL            bKillThread;
    HEV             hevEventMainInitialized;
        // Initialized by the thread itself
    HAB             habThread;
    HMQ             hmqThread;
    HWND            hwndObjectWnd;
                // Is TRUE when the thread is finished its initialization
    BOOL            bThreadInitialized;
                // Is TRUE when the thread is killed itself
    BOOL            bThreadKilled;
                // Is TRUE while the thread is processing message
    BOOL            bThreadBusy;
                // If error occurred during message processing this is != 0
    USHORT          usThreadError;

    _OBJWNDTHREADINFO()
        {
        //hwndMainWnd = NULLHANDLE;
        hwndMainWndClient = NULLHANDLE;
        bKillThread = FALSE;
        hevEventMainInitialized = 0;
        habThread = NULLHANDLE;
        hmqThread = NULLHANDLE;
        hwndObjectWnd = NULLHANDLE;
        bThreadInitialized = FALSE;
        bThreadKilled = FALSE;
        bThreadBusy = FALSE;
        usThreadError = FALSE;
        }

    } OBJWNDTHREADINFO, *POBJWNDTHREADINFO;


typedef struct _MSGDATA
    {
    HWND hwndSender;
    HWND hwndObject;
    HWND hwndObject2;
    MPARAM mp1;
    MPARAM mp2;
    ULONG ulData;
    PVOID pData;

    _MSGDATA()
        {
        hwndSender = NULLHANDLE;
        hwndObject = NULLHANDLE;
        hwndObject2 = NULLHANDLE;
        mp1 = 0;
        mp2 = 0;
        ulData = 0;
        pData = NULL;
        }
    } MSGDATA, *PMSGDATA;


VOID _Optlink thObjectWndThread (PVOID);



#endif
