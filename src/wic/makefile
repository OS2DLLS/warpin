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
#       Output:         wic.exe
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

TARGETNAME=wic

# LINKOBJS contains the objects to be linked into stub.exe.
LINKOBJS = \
$(OUTPUTDIR)\wic.obj \
$(OUTPUTDIR)\wic_install.obj \
$(HELPERSLIB)

# The main target:
# If we're called from the main makefile, MAINMAKERUNNING is defined,
# and we'll set $(OBJS) as our targets (which will go on).
# Otherwise, we call the main makefile, which will again call ourselves later.
all:   \
!ifndef MAINMAKERUNNING
    callmainmake
!else
    $(MODULESDIR)\$(TARGETNAME).exe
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
#    the OUTPUTDIR variable (set above).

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

$(TARGETNAME).def: ..\..\include\bldlevel.h
    $(RUN_BLDLEVEL) $@ ..\..\include\bldlevel.h "WarpIN archive creator"

$(TARGETNAME)_emx.def: ..\..\include\bldlevel.h
    $(RUN_BLDLEVEL) $@ ..\..\include\bldlevel.h "WarpIN archive creator (EMX)"

# compose wic.exe
$(MODULESDIR)\$(TARGETNAME).exe: $(LINKOBJS) $(@B).def $(@B)_emx.def makefile
    @echo $(MAKEDIR)\makefile: Now linking "$(@B)"
!ifdef EMX
    $(LINK) -o $(@B).exe $(LINKOBJS) $(@B)_emx.def
!else
    $(LINK_EXE) /NODEFAULT os2386.lib cppom30o.lib /OUT:$@ $(@B).def $(LINKOBJS)
!endif
!ifndef EMX
    @cd $(MODULESDIR)
    mapsym -l $(MAPDIR)\$(@B).map
    @cd $(MAKEDIR)
!endif
!ifndef WPI_DEBUG
!ifdef LXLITEPATH
    $(LXLITEPATH)\lxlite $@
!endif
!endif
