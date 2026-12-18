# $Id: makefile 571 2021-05-16 23:16:03Z pr $

#
# makefile:
#       makefile for src/main directory.
#       For use with IBM NMAKE, which comes with the IBM compilers,
#       the Developer's Toolkit, and the DDK.
#
#       All the makefiles have been restructured with V1.0.0.
#
#       Called from:    main makefile
#
#       Input:          ./*.c
#
#       Output:         ../bin/*.obj
#
#       Edit "setup.in" to set up the make process.
#

# Say hello to yourself.
!if [@echo +++++ Entering $(MAKEDIR)]
!endif

# include setup (compiler options etc.)
!include ..\..\config.in
!include ..\..\make\setup.in

# FIXED MACROS
# ------------
#
# You probably need not change the following.
#

# Define the suffixes for files which NMAKE will work on.
# .SUFFIXES is a reserved NMAKE keyword ("pseudotarget") for
# defining file extensions that NMAKE will recognize in inference
# rules.
.SUFFIXES: .cpp .obj .h

# OUTPUTDIR specifies the directory where all the output .OBJ
# files will be created in.
OUTPUTDIR = $(PROJECT_OUTPUT_DIR)

!if [@md $(OUTPUTDIR) 2> NUL]
!endif
!if [@md $(NLSMODULESDIR) 2> NUL]
!endif

TARGETNAME=warpin

# The OBJS macro contains all the .OBJ files which need to be
# created from the files in this directory.
# These will be put into BIN\.
OBJS = \
$(OUTPUTDIR)\gui.obj \
$(OUTPUTDIR)\gui_db.obj \
$(OUTPUTDIR)\gui_db_thread.obj \
$(OUTPUTDIR)\gui_drive_info.obj \
$(OUTPUTDIR)\gui_installing.obj \
$(OUTPUTDIR)\gui_shared.obj \
$(OUTPUTDIR)\$(TARGETNAME).obj

# all objects and libs for WARPIN.EXE
WARPINOBJS = \
# naked frontend objects:
$(OBJS) \
$(HELPERSLIB) \
!ifdef WPI_DEBUG
$(HELPERS_BASE_DIR)\src\helpers\pmprintf.lib
!endif

# The main target:
# If we're called from the main makefile, MAINMAKERUNNING is defined,
# and we'll set $(OBJS) as our targets (which will go on).
# Otherwise, we call the main makefile, which will again call ourselves later.
all:   \
!ifndef MAINMAKERUNNING
    callmainmake
!else
    $(NLSMODULESDIR)\$(TARGETNAME).exe
# V0.9.14 (2001-07-26) [umoeller]
!endif
    @echo ----- Leaving $(MAKEDIR)

callmainmake:
    @echo $(MAKEDIR)\makefile: Recursing to main makefile.
    @cd ..\..
    @$(MAKE)
    @echo $(MAKEDIR)\makefile: Returned from main makefile. Done.

# The "dep" target: run fastdep on the sources.
# "nmake dep" gets called from src\makefile if nmake dep
# is running on the main makefile.
dep:
    $(RUN_FASTDEP) *.cpp
    @echo ----- Leaving $(MAKEDIR)

# Now define inference rules for what to do with certain file
# types, based on their file extension.
# The syntax we need here is ".fromext.toext".
# So whenever NMAKE encounters a .toext file, it
# executes what we specify here.
# The ugly {} brackets are some awkward syntax for specifying
# files in other directories.

# Special macros used here: $(@B) is the current target w/out ext.

# -- compile C files to .OBJ files, using the CC macro above.
#    The output will be placed in the directory specified by
#    the MODULESDIR variable (set above).

.cpp.{$(OUTPUTDIR)}.obj:
        @echo $(MAKEDIR)\makefile: Compiling $(@B).cpp
!ifdef EMX
        $(CC_MT) -o $@ $(@B).cpp
!else
!ifndef PRECH
        $(CC_MT) /Fo$@ $(@B).cpp
!else
        $(CC_MT) /fi"$(PRECH)\$(@B).pch" /si"$(PRECH)\$(@B).pch" /Fo$@ $(@B).cpp
!endif
!endif

# The .OBJ-from-sources dependencies are now automatically
# created by "nmake dep" into the .depend include file.
# V0.9.12 (2001-05-30) [umoeller]

!ifndef NOINCLUDEDEPEND
!include .depend
!endif

# update DEF files if buildlevel has changed
$(TARGETNAME).def: ..\..\include\bldlevel.h
    $(RUN_BLDLEVEL) $@ ..\..\include\bldlevel.h "WarpIN installer"

$(TARGETNAME)_emx.def: ..\..\include\bldlevel.h
    $(RUN_BLDLEVEL) $@ ..\..\include\bldlevel.h "WarpIN installer (EMX)"

# compose warpin.exe
$(MODULESDIR)\$(TARGETNAME).exe: $(WARPINOBJS) $(@B).def $(@B)_emx.def makefile
    @echo $(MAKEDIR)\makefile: Now linking "$(@B).exe"
!ifdef EMX
    $(LINK_EXE) -i -o $@ $(WARPINOBJS) $(@B)_emx.def
# changed (99-10-23) [umoeller]: we need a more extensive def file for EMX
!else
    $(LINK_EXE) /NODEFAULT os2386.lib cppom30o.lib /OUT:$@ $(@B).def $(WARPINOBJS)
!endif
!ifndef EMX
    @cd $(MODULESDIR)
    mapsym -l $(MAPDIR)\$(@B).map
    @cd $(MAKEDIR)
!endif

# compose NLS warpin.exe
$(NLSMODULESDIR)\$(TARGETNAME).exe: $(MODULESDIR)\$(@B).exe $(NLSMODULESDIR)\$(@B).res makefile
    @echo $(MAKEDIR)\makefile: Now binding "$(@B).exe"
    $(COPY) $(MODULESDIR)\$(@B).exe $@
    $(RC) $(NLSMODULESDIR)\$(@B).res $@
!ifndef WPI_DEBUG
!ifdef LXLITEPATH
    $(LXLITEPATH)\lxlite $@
!endif
!endif
