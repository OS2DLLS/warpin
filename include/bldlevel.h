
/*
 * bldlevel.h:
 *      BUILDLEVEL header.
 *
 *      This is the only file which specifies the version level
 *      for WARPIN.EXE. This is used in two contexts:
 *
 *      -- for ..\tools\BuildLevel.cmd; this will be written into the
 *         .DEF file and therefore visible in the output executables.
 *
 *      -- This is also #include'd by sources which want to display
 *         the version number.
 *
 *      Copyright (C) 1999-2022 Ulrich M”ller.
 *      This program is free software; you can redistribute it and/or modify
 *      it under the terms of the GNU General Public License as published by
 *      the Free Software Foundation, in version 2 as it comes in the COPYING
 *      file of the XFolder main distribution.
 *      This program is distributed in the hope that it will be useful,
 *      but WITHOUT ANY WARRANTY; without even the implied warranty of
 *      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *      GNU General Public License for more details.
 */

#define BLDLEVEL_VENDOR         "OS/2 Netlabs"
#define BLDLEVEL_VERSION        "1.0.26"
#define BLDLEVEL_INFO           "to be overridden"

#define VERSION_MAJOR           1
#define VERSION_MINOR           0
#define VERSION_REVISION        24

