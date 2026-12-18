
/*
 *@@wicpmres.h
 *  Header file for resources
 *
 *  This file contains declarations wich are platform-specific, in
 *  this case specific to OS/2 Presentation Manager (PM).
 *
 *  Copyright (C) 1998-2000 Teemu Ahola.
 *
 */

#ifndef _WICPMRES_H
#define _WICPMRES_H

#define DID_HELP                                        267

/* Assoctable ID */
#define ID_ASSOCTBL_WICPM                               3000


/* Object window */
#define IDD_OBJECTWND                                   1000

/* Main dialog window */
#define IDD_MAIN_DIALOG                                 1001
#define IDD_MAIN_CONTAINER                              1002
#define IDD_MAIN_AUTHOR                                 1003
#define IDD_MAIN_APPLICATION                            1004
#define IDD_MAIN_FILECONTAINER                          1005
#define IDD_MAIN_SPLITBAR                               1006
#define IDD_MAIN_PCKCONTAINER                           1007

/* Main dialog menu */
#define IDM_MAIN                                        1100
#define IDM_MAIN_FILE                                   1101
#define IDM_MAIN_FILE_OPEN                              1102
#define IDM_MAIN_FILE_SAVEAS                            1103
#define IDM_MAIN_FILE_NEW                               1104
#define IDM_MAIN_FILE_EXIT                              1105
#define IDM_MAIN_FILE_SAVESCRIPT                        1106
#define IDM_MAIN_FILE_OPENSCRIPT                        1107
#define IDM_MAIN_FILE_PRINT                             1108
#define IDM_MAIN_FILE_PRINTERSETUP                      1109
#define IDM_MAIN_HELP                                   1110
#define IDM_MAIN_HELP_INFO                              1111
#define IDM_MAIN_EDIT                                   1120
#define IDM_MAIN_EDIT_ADD                               1121
#define IDM_MAIN_EDIT_ADD_PCK                           1122
#define IDM_MAIN_EDIT_ADD_FILE                          1123
#define IDM_MAIN_EDIT_ADD_FILE_FILEDLG                  1124
#define IDM_MAIN_EDIT_ADD_FILE_MANUAL                   1125
#define IDM_MAIN_EDIT_REMOVE                            1126
#define IDM_MAIN_EDIT_REMOVE_PCK                        1127
#define IDM_MAIN_EDIT_REMOVE_FILE                       1128
#define IDM_MAIN_EDIT_EDITSCRIPT                        1129

#define IDM_MAIN_FILE_MAKEEXE                           1200
        // was missing V0.9.12 (2001-05-31) [umoeller]

/* About dialog */
#define IDD_ABOUT_DIALOG                                1200
#define ID_ICON                                         1201
#define IDD_ABOUT_VERSION                               1202
#define IDD_ABOUT_COMPILEDDATETIME                      1203

/* Creating package dialog */
#define IDD_CREATING_DIALOG                             1300
#define IDD_CREATING_STATUS                             1301
#define IDD_CREATING_FILE                               1302
#define IDD_CREATING_COMPLETED                          1303
#define IDD_CREATING_FILESLEFT                          1304
#define IDD_CREATING_REPORT                             1305
#define IDD_CREATING_SAVEREPORT                         1306
#define IDD_CREATING_PACKAGE                            1307

/* Container menus */
    /* Main package and file containers */
#define IDM_PCKCONTAINER_MENU                           1400
#define IDM_PCKCONTAINER_ADD                            1401
#define IDM_FILECONTAINER_ADD                           1402
#define IDM_FILECONTAINER_ADD_FILEDLG                   1403
#define IDM_FILECONTAINER_ADD_MANUAL                    1404
#define IDM_FILECONTAINER_MENU                          1405
#define IDM_PCKCONTAINER_REMOVE                         1406
#define IDM_FILECONTAINER_REMOVE                        1407
#define IDM_PCKCONTAINER_EDIT                           1408
#define IDM_FILECONTAINER_EDITINSTALLPATH               1409

    /* PAGE tag popup menu */
#define IDM_PAGE_MENU                                   1410
#define IDM_PAGE_ADDTEXT                                1411
#define IDM_PAGE_ADDREADME                              1412
#define IDM_PAGE_ADDCONTAINER                           1413
#define IDM_PAGE_ADDCONFIGURE                           1414
#define IDM_PAGE_EDITPAGE                               1415

    /* GROUP tag popup menu */
#define IDM_GROUP_MENU                                  1420
#define IDM_GROUP_ADDTAG                                1421
#define IDM_GROUP_REMOVETAG                             1422


/* Add package dialog */
#define IDD_ADDPCK_DIALOG                               1500
#define IDD_ADDPCK_NOTEBOOK                             1501


/* Confirm path dialog */
#define IDD_CONFIRMPATH_DIALOG                          1610
#define IDD_CONFIRMPATH_PATH                            1611

/* Type file path dialog */
#define IDD_QUERYFILEPATH_DIALOG                        1612
#define IDD_QUERYFILEPATH_PATH                          1613
#define IDD_QUERYFILEPATH_RECURSIVE                     1614

/* Collect files dialog */
#define IDD_COLLECTFILES_DIALOG                         1790
#define IDD_COLLECTFILES_CNTR                           1791
#define IDD_COLLECTFILES_FILECOUNT                      1792
#define IDD_COLLECTFILES_DIRCOUNT                       1793
#define IDD_COLLECTFILES_TOTALSIZE                      1794
#define IDD_COLLECTFILES_DELETE                         1795


/* Add package dialog notebook page dialogs */
    /* General page */
#define IDD_NB_GENERAL_DIALOG                           1510
#define IDD_NB_GENERAL_PCKNAME                          1511
#define IDD_NB_GENERAL_AUTHORNAME                       1512
#define IDD_NB_GENERAL_APPNAME                          1513
#define IDD_NB_GENERAL_TITLE                            1514
#define IDD_NB_GENERAL_VERSIONMAJOR                     1515
#define IDD_NB_GENERAL_TARGETPATH                       1516
#define IDD_NB_GENERAL_VERSIONMINOR                     1517
#define IDD_NB_GENERAL_INDEX                            1518
#define IDD_NB_GENERAL_VERSIONREVISION                  1519

    /* Script brownser page */
#define IDD_NB_BROWSER_DIALOG                           1520
#define IDD_NB_BROWSER_MLE                              1521

    /* Config.sys options page */
#define IDD_NB_CONFIGSYS_DIALOG                         1530
#define IDD_NB_CONFIGSYS_STATEMENTEF                    1531
#define IDD_NB_CONFIGSYS_STATEMENTLIST                  1532
#define IDD_NB_CONFIGSYS_MOD_UNIQUE                     1533
#define IDD_NB_CONFIGSYS_MOD_ADDRIGHT                   1534
#define IDD_NB_CONFIGSYS_MOD_ADDLEFT                    1535
#define IDD_NB_CONFIGSYS_MOD_ADDTOP                     1536
#define IDD_NB_CONFIGSYS_MOD_ADDAFTER                   1537
#define IDD_NB_CONFIGSYS_MOD_ADDBEFORE                  1538
#define IDD_NB_CONFIGSYS_MOD_REMOVELINE                 1539
#define IDD_NB_CONFIGSYS_MOD_REMOVEPART                 1540
#define IDD_NB_CONFIGSYS_ADD                            1541
#define IDD_NB_CONFIGSYS_REMOVE                         1542
#define IDD_NB_CONFIGSYS_SEARCHSTRING                   1543
#define IDD_NB_CONFIGSYS_CLEAR                          1544

    /* General keywords page */
#define IDD_NB_GENERAL_KEYWORDS                         1550
#define IDD_NB_GENERAL_KW_BASE                          1551
#define IDD_NB_GENERAL_KW_FIXED                         1552
#define IDD_NB_GENERAL_KW_SELECT                        1553
#define IDD_NB_GENERAL_KW_NODESELECT                    1554

    /* WPS Class handling page */
        /* Register class */
#define IDD_NB_CLASS_REGISTERCLASS_DIALOG               1560
#define IDD_NB_CLASS_REGISTERCLASS_CLASSNAME            1561
#define IDD_NB_CLASS_REGISTERCLASS_REGISTERLIST         1563
#define IDD_NB_CLASS_REGISTERCLASS_REGISTERADD          1565
#define IDD_NB_CLASS_REGISTERCLASS_REGISTERREMOVE       1567
#define IDD_NB_CLASS_REGISTERCLASS_DLLPATH              1569
        /* Replace class */
#define IDD_NB_CLASS_REPLACECLASS_DIALOG                1770
#define IDD_NB_CLASS_REPLACECLASS_OLDCLASSNAME          1562
#define IDD_NB_CLASS_REPLACECLASS_NEWCLASSNAME          1570
#define IDD_NB_CLASS_REPLACECLASS_REPLACELIST           1564
#define IDD_NB_CLASS_REPLACECLASS_REPLACEADD            1566
#define IDD_NB_CLASS_REPLACECLASS_REPLACEREMOVE         1568

    /* Create object page */
#define IDD_NB_OBJECT_DIALOG                            1571
#define IDD_NB_OBJECT_REPLACE                           1572
#define IDD_NB_OBJECT_CLASSNAME                         1573
#define IDD_NB_OBJECT_TITLE                             1574
#define IDD_NB_OBJECT_LOCATION                          1575
#define IDD_NB_OBJECT_CONFIG                            1576
#define IDD_NB_OBJECT_ADD                               1577
#define IDD_NB_OBJECT_REMOVE                            1578
#define IDD_NB_OBJECT_LIST                              1579
#define IDD_NB_OBJECT_UP                                1760
#define IDD_NB_OBJECT_DOWN                              1761

    /* Additional attributes page */
#define IDD_NB_ADDITIONAL_EXEC_DIALOG                   1580
#define IDD_NB_ADDITIONAL_EXEC_EXECUTE                  1581
#define IDD_NB_ADDITIONAL_EXEC_EXECUTEADD               1582
#define IDD_NB_ADDITIONAL_EXEC_EXECUTEREMOVE            1583
#define IDD_NB_ADDITIONAL_EXEC_EXECUTELIST              1584
#define IDD_NB_ADDITIONAL_EXEC_CONTEXT_CONFIGSYS        1780
#define IDD_NB_ADDITIONAL_EXEC_CONTEXT_REGISTERCLASS    1781
#define IDD_NB_ADDITIONAL_EXEC_CONTEXT_CREATEOBJECT     1782

    /* Additional clear profile page */
#define IDD_NB_ADDITIONAL_CLEARPROFILE_DIALOG           1585
#define IDD_NB_ADDITIONAL_CLEARPROFILE_PROFILESTRING    1586
#define IDD_NB_ADDITIONAL_CLEARPROFILE_PROFILEADD       1587
#define IDD_NB_ADDITIONAL_CLEARPROFILE_PROFILEREMOVE    1588
#define IDD_NB_ADDITIONAL_CLEARPROFILE_PROFILELIST      1589
#define IDD_NB_ADDITIONAL_CLEARPROFILE_PROFILEAPP       1590
#define IDD_NB_ADDITIONAL_CLEARPROFILE_PROFILEKEY       1750

    /* Additional write profile page */
#define IDD_NB_ADDITIONAL_WRITEPROFILE_DIALOG           1751
#define IDD_NB_ADDITIONAL_WRITEPROFILE_PROFILESTRING    1752
#define IDD_NB_ADDITIONAL_WRITEPROFILE_PROFILEADD       1753
#define IDD_NB_ADDITIONAL_WRITEPROFILE_PROFILEREMOVE    1754
#define IDD_NB_ADDITIONAL_WRITEPROFILE_PROFILELIST      1755
#define IDD_NB_ADDITIONAL_WRITEPROFILE_PROFILEAPP       1756
#define IDD_NB_ADDITIONAL_WRITEPROFILE_PROFILEKEY       1757
#define IDD_NB_ADDITIONAL_WRITEPROFILE_STRING           1758


    /* Package description page */
#define IDD_NB_GENERAL_DESCRIPTION                      1591
#define IDD_NB_GENERAL_DESCR_MLE                        1592
#define IDD_NB_GENERAL_DESCR_IMPORT                     1593

    /* Requires page */
#define IDD_NB_REQUIRES_DIALOG                          1595
#define IDD_NB_REQUIRES_VENDOR                          1596
#define IDD_NB_REQUIRES_APPLICATION                     1597
#define IDD_NB_REQUIRES_PACKAGE                         1598
#define IDD_NB_REQUIRES_VERSIONMAJOR                    1599
#define IDD_NB_REQUIRES_LIST                            1600
#define IDD_NB_REQUIRES_ADD                             1601
#define IDD_NB_REQUIRES_REMOVE                          1602
#define IDD_NB_REQUIRES_VERSIONMINOR                    1603
#define IDD_NB_REQUIRES_VERSIONREVISION                 1604
    // was missing V0.9.12 (2001-05-31) [umoeller]
#define IDD_NB_REQUIRES_SHORTCUT                        1605
    // was missing V0.9.12 (2001-05-31) [umoeller]
#define IDD_NB_REQUIRES_SHORTCUT_INDEX                  1606
    // was missing V0.9.12 (2001-05-31) [umoeller]


/* Add script dialog */
#define IDD_ADDSCRIPT_DIALOG                            1620
#define IDD_ADDSCRIPT_NOTEBOOK                          1621

/* Add script dialog notebook page dialogs */
    /* WARPIN tag dialog */
#define IDD_ASNB_WARPIN_DIALOG                          1630
#define IDD_ASNB_WARPIN_MAJOR                           1631
#define IDD_ASNB_WARPIN_OS22X                           1632
#define IDD_ASNB_WARPIN_MINOR                           1633
#define IDD_ASNB_WARPIN_OS23X                           1634
#define IDD_ASNB_WARPIN_OS24X                           1635
#define IDD_ASNB_WARPIN_CODEPAGE                        1636

    /* HEAD tag dialog */
#define IDD_ASNB_HEAD_DIALOG                            1640

    /* GROUP tag dialog */
#define IDD_ASNB_GROUP_DIALOG                           1650
#define IDD_ASNB_GROUP_CONTAINER                        1651
#define IDD_ASNB_GROUP_ADDGROUP                         1652
#define IDD_ASNB_GROUP_REMOVEGROUP                      1653
#define IDD_ASNB_GROUP_MOVEUP                           1654
#define IDD_ASNB_GROUP_MOVEDOWN                         1655
#define IDD_ASNB_GROUP_CLEARGROUPS                      1656

    /* BODY tag dialog */
#define IDD_ASNB_BODY_DIALOG                            1660

    /* PAGE tag dialog */
#define IDD_ASNB_PAGE_DIALOG                            1670
#define IDD_ASNB_PAGE_CONTAINER                         1671
#define IDD_ASNB_PAGE_ADD                               1672
#define IDD_ASNB_PAGE_REMOVE                            1673

    /* TEXT tag page dialog */
#define IDD_PAGE_TEXT_DIALOG                            1680
#define IDD_PAGE_TEXT_INDEX                             1681
#define IDD_PAGE_TEXT_TEXT                              1682
#define IDD_PAGE_TEXT_NEXTBTNINDEX                      1683
#define IDD_PAGE_TEXT_NEXTBTNTEXT                       1684
#define IDD_PAGE_TEXT_IMPORT                            1685

    /* README tag page dialog */
#define IDD_PAGE_README_DIALOG                          1690
#define IDD_PAGE_README_INDEX                           1691
#define IDD_PAGE_README_TEXT                            1692
#define IDD_PAGE_README_READMETEXT                      1693
#define IDD_PAGE_README_NEXTBTNINDEX                    1694
#define IDD_PAGE_README_NEXTBTNTEXT                     1695
#define IDD_PAGE_README_IMPORT                          1696
#define IDD_PAGE_README_FORMAT_PLAIN                    1697
#define IDD_PAGE_README_FORMAT_FLOW                     1698
#define IDD_PAGE_README_FORMAT_HTML                     1699

    /* CONTAINER tag page dialog */
#define IDD_PAGE_CONTAINER_DIALOG                       1700
#define IDD_PAGE_CONTAINER_INDEX                        1701
#define IDD_PAGE_CONTAINER_TEXT                         1702
#define IDD_PAGE_CONTAINER_NEXTBTNINDEX                 1703
#define IDD_PAGE_CONTAINER_NEXTBTNTEXT                  1704

    /*CONFIGURE tag page dialog */
#define IDD_PAGE_CONFIGURE_DIALOG                       1710
#define IDD_PAGE_CONFIGURE_INDEX                        1711
#define IDD_PAGE_CONFIGURE_TEXT                         1712
#define IDD_PAGE_CONFIGURE_NEXTBTNINDEX                 1713
#define IDD_PAGE_CONFIGURE_NEXTBTNTEXT                  1714

    /* Script browser page dialog */
#define IDD_ASNB_BROWSER_DIALOG                         1720
#define IDD_ASNB_BROWSER_MLE                            1721

/* ID numbers reserved from 1750 to 1800 */


/* Archive information dialog */
#define IDD_ARCINFO_DIALOG                              2000
#define IDD_ARCINFO_APPLNAME                            2001
#define IDD_ARCINFO_DEVNAME                             2002
#define IDD_ARCINFO_INETADDRESS                         2003


/* Script generating information */
#define IDD_SCRIPTGENERATING_DIALOG                     2020
#define IDD_SCRIPTGENERATING_STATUS                     2021
#define IDD_SCRIPTGENERATING_PROCESSING                 2022
#define IDD_SCRIPTGENERATING_SUMMARY                    2023
#define IDD_SCRIPTGENERATING_INFORMATION                2024
#define IDD_SCRIPTGENERATING_SAVEAS                     2025

#define WPMSI_MAINWND_TITLE                             2100
#define WPMSI_MAINWND_PACKAGES                          2101
#define WPMSI_MAINWND_FILES                             2102
#define WPMSI_TITLE_GENERAL                             2103
#define WPMSI_TAB_GENERAL                               2104
#define WPMSI_TITLE_DESCR                               2105
#define WPMSI_TAB_DESCR                                 2106
#define WPMSI_TITLE_KEYWORDS                            2107
#define WPMSI_TAB_KEYWORDS                              2108
#define WPMSI_TITLE_CONFIGSYS                           2109
#define WPMSI_TAB_CONFIGSYS                             2110
#define WPMSI_TITLE_OBJECT                              2111
#define WPMSI_TAB_OBJECT                                2112
#define WPMSI_TITLE_CLASSREG                            2113
#define WPMSI_TAB_CLASSREG                              2114
#define WPMSI_TITLE_CLASSREPL                           2115
#define WPMSI_TAB_CLASSREPL                             2116
#define WPMSI_TITLE_REQUIRES                            2117
#define WPMSI_TAB_REQUIRES                              2118
#define WPMSI_TITLE_EXECUTE                             2119
#define WPMSI_TAB_EXECUTE                               2120
#define WPMSI_TITLE_PRFCLEAR                            2121
#define WPMSI_TAB_PRFCLEAR                              2122
#define WPMSI_TITLE_PRFWRITE                            2123
#define WPMSI_TAB_PRWWRITE                              2124
#define WPMSI_TITLE_BROWSER                             2125
#define WPMSI_TAB_BROWSER                               2126
#define WPMSI_OPENFILE                                  2127
#define WPMSI_TITLE_WARPIN                              2128
#define WPMSI_TITLE_HEAD                                2129
#define WPMSI_TITLE_GROUP                               2130
#define WPMSI_TITLE_BODY                                2131
#define WPMSI_TITLE_PAGE                                2132

#define WPMSI_CNR_PACKAGE                               2133
#define WPMSI_CNR_PACKAGEID                             2134
#define WPMSI_CNR_APPNAME                               2135
#define WPMSI_CNR_AUTHOR                                2136
#define WPMSI_CNR_VERSION                               2137
#define WPMSI_CNR_TARGETPATH                            2138
#define WPMSI_CNR_FILES                                 2139
#define WPMSI_CNR_TOTALSIZE                             2140
#define WPMSI_CNR_TITLE_PACKAGES                        2141
#define WPMSI_CNR_FILENAME                              2142
#define WPMSI_CNR_FILEPATH                              2143
#define WPMSI_CNR_INSTALLPATH                           2144
#define WPMSI_CNR_FILESIZE                              2145
#define WPMSI_CNR_TITLE_FILES                           2146
#define WPMSI_CNR_PAGEINDEX                             2147
#define WPMSI_CNR_PAGETYPE                              2148

#define WPMSI_PATH_NAME_ERROR                           2149
#define WPMSI_PATH_NAME_ERROR_MSG                       2150
#define WPMSI_WRITE_ERROR                               2151
#define WPMSI_WRITE_ERROR_SCRIPT                        2152
#define WPMSI_READY                                     2153
#define WPMSI_COMPRESSING_FILES                         2154
#define WPMSI_PROCESS_PACKAGE                           2155
#define WPMSI_FILE_COMPRESSED                           2156
#define WPMSI_ADD_FILE                                  2157
#define WPMSI_GENERATE_SCRIPT                           2158
#define WPMSI_SCRIPT_MESSAGE1                           2159
#define WPMSI_SCRIPT_MESSAGE2                           2160
#define WPMSI_TRAPMESSAGE1                              2161
#define WPMSI_TRAPMESSAGE2                              2162
#define WPMSI_TRAPMESSAGE3                              2163
#define WPMSI_TRAPMESSAGE4                              2164

#endif

