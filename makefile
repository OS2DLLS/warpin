
# makefile:
#       makefile for main directory.
#       For use with IBM NMAKE, which comes with the IBM compilers,
#       the Developer's Toolkit, and the DDK.
#
#       All the makefiles have been restructured with V0.9.0.
#
#       Called from:    nowhere. Main makefile.
#
#       Input:          specify the target(s) to be made, which can be:
#
#                       --  helpers: compile helpers (src\helpers\* to bin\*.obj)
#                       --  nls: recurse to directory specified by WPI_NLS_CODE (setup.in)
#                           to build NLS resources etc.
#                       --  link: link bin\*.obj to EXEs (WARPIN.EXE, WIC.EXE, WICPM.EXE)
#
#                       Per default, all these targets will be made
#                       ("all:" target below).
#
#                       Use "nmake -a [<targets>] to _re_build the targets.
#
#                       Note: There is a special target named "dlgedit", which
#                       will invoke the dialog editor to edit the WARPIN.EXE
#                       dialogs.
#
#       Output:         All WarpIN files, except documentation.
#                       This makefile calls the other makefiles.
#
#       Edit "setup.in" to set up the make process (compilation flags etc.).
#

# Say hello to yourself.
!if [@echo +++++ Entering $(MAKEDIR)]
!endif

# include setup (compiler options etc.)
!include config.in
!include make\setup.in

!if [@md $(MODULESDIR) 2> NUL]
!endif
!if [@md $(NLSMODULESDIR) 2> NUL]
!endif
!if [@md $(MAPDIR) 2> NUL]
!endif
!if [@md $(HELPERS_OUTPUT_DIR_MT) 2> NUL]
!endif

# 2001-03-06 PH
# Define variables to call the tools. This actually fixes a problem
# where variables (namely PROJECT_BASE_DIR) was not propagated to
# spawned to child processes correctly.
RUN_SUB_NMAKE=$(MAKE) -nologo PROJECT_BASE_DIR=$(PROJECT_BASE_DIR) "MAINMAKERUNNING=YES"
# V0.9.9 (2001-02-28) [umoeller]: added MAINMAKERUNNING=YES to this thing...
# MAINMAKERUNNING=YES is the general environment variable which tells the
# sub-makefiles that they have been invoked dependently from the main makefile.
# If this is not set, they will recurse into the main makefile.

# Define the suffixes for files which NMAKE will work on.
# .SUFFIXES is a reserved NMAKE keyword ("pseudotarget") for
# defining file extensions that NMAKE will recognize in inference
# rules.
.SUFFIXES: .def .exe .lib .obj

I2HOBJS=bin\inf2html.obj

# store current directory so we can change back later
CURRENT_DIR = $(MAKEDIR)

# some variable strings to pass to sub-nmakes;
# this is needed to define the environment of sub-nmakes
TARGET_BASE_STRING="PROJECT_BASE_DIR=$(PROJECT_BASE_DIR)" "PROJECT_INCLUDE=$(PROJECT_INCLUDE)"

all: helpers nls compile tools link
# run nls before link, because we need the resources first
    @echo ----- Leaving $(MAKEDIR)
    @echo Yo, done!

# "dep": create dependencies.
dep:
    @echo $(MAKEDIR)\makefile: Going for subdir src (dep)
    @cd src
    $(MAKE) -nologo dep "SUBTARGET=dep" "RUNDEPONLY=1" "REALLYALL=1"
    @cd $(CURRENT_DIR)
    @echo $(MAKEDIR)\makefile: Going for xwphelpers src (dep)
    @cd $(HELPERS_BASE_DIR)\src
    $(MAKE) -nologo dep "SUBTARGET=dep" "RUNDEPONLY=1" $(TARGET_BASE_STRING)
    @cd $(CURRENT_DIR)
    @echo ----- Leaving $(MAKEDIR)
    @echo Yo, done!

# "COMPILE" PSEUDOTARGETS
# -----------------------

compile:
    @echo $(MAKEDIR)\makefile: Going for subdir src (compile)
    @cd src
    $(MAKE) -nologo dep "SUBTARGET=all"
    @cd $(CURRENT_DIR)

tools:
    @echo $(MAKEDIR)\makefile: Calling tools
    @cd tools
!ifndef EMX
    @$(RUN_SUB_NMAKE) all
!endif
    @cd ..

# helpers: this is tricky...
# $(CC_HELPERS) is defined in setup.in
helpers:
    @echo $(MAKEDIR)\makefile: Calling $(HELPERS_BASE_DIR)\src
    @echo TARGET_BASE_STRING is: $(TARGET_BASE_STRING)
    @cd $(HELPERS_BASE_DIR)\src
    @$(RUN_SUB_NMAKE) $(TARGET_BASE_STRING) "OUTPUTDIR_HELPERS=$(HELPERS_OUTPUT_DIR_MT)" "CC_HELPERS=$(CC_HELPERS)"
    @$(RUN_SUB_NMAKE) cp $(TARGET_BASE_STRING) "OUTPUTDIR_HELPERS=$(HELPERS_OUTPUT_DIR_ST)" "CC_HELPERS=$(CC_SUBSYS)"
    @cd $(MAKEDIR)

nls:
# this recurses into $(WPI_NLS_CODE) to build
# resources and documentation; added (99-10-24) [umoeller]
    @echo $(MAKEDIR)\makefile: Calling $(WPI_NLS_CODE)
    @cd $(WPI_NLS_CODE)
    @$(RUN_SUB_NMAKE) all
    @cd ..

link: \
!ifndef EMX
    tools\inf2html.exe
!else

!endif

# Here come the rules for the output files.

tools\inf2html\inf2html.def: include\bl_inf2html.h
        BuildLevel.cmd $@ include\bl_inf2html.h "INF to HTML converter"

# compose inf2html.exe
tools\inf2html.exe: $(I2HOBJS) tools\inf2html\$(@B).def
    @echo $(MAKEDIR)\makefile: Now linking "$(@B)"
!ifdef EMX
    $(LINK_EXE) -o tools\$(@B).exe tools\inf2html\$(@B).def $(I2HOBJS)
!else
    $(LINK_EXE) /OUT:tools\$(@B).exe tools\inf2html\$(@B).def $(I2HOBJS)
!endif

#
# Special target "dlgedit": this is not called by "all".
# Note that you need DLGEDIT.EXE from the Toolkit for this.
#

dlgedit:
# added (99-10-24) [umoeller]
    @echo $(MAKEDIR)\makefile: Calling DLGEDIT.EXE
    @cd $(WPI_NLS_CODE)\frontend.res
# rebuild RES file in bin
    @$(RUN_SUB_NMAKE) all
# copy RES file to frontend.res so dlgedit finds it
    @$(COPY) ..\..\bin\$(WPI_NLS_CODE)\warpin.res
    @$(COPY) ..\..\include\frontend\dlgids.h
# invoke DLGEDIT
    dlgedit warpin.res
# move newly created RES file back to \bin
    @$(COPY) warpin.res ..\..\bin\$(WPI_NLS_CODE)
    $(RM) warpin.res
    $(RM) dlgids.h
    @cd ..\..
# rebuild all
    @echo $(MAKEDIR)\makefile: Recursing to ourselves to rebuild frontend
    @$(RUN_SUB_NMAKE) nls compile

#
# Special target "release": this is not called by "all",
# but must be set on the NMAKE command line.
#

release: all
!ifndef WPI_RELEASE
!error WPI_RELEASE must be set before calling "make release". Terminating.
!endif
# create directories
!if [@md $(WPI_RELEASE) 2> NUL]
!endif
!if [@md $(WPI_RELEASE)\30000 2> NUL]
!endif
!if [@md $(WPI_RELEASE)\30001 2> NUL]
!endif
!if [@md $(WPI_RELEASE)\30001\test 2> NUL]
!endif
    @echo $(MAKEDIR)\makefile: Now copying files to $(WPI_RELEASE).
    $(COPY) $(NLSMODULESDIR)\warpin.exe $(WPI_RELEASE)\30000
    $(COPY) $(MODULESDIR)\wpirtl.dll $(WPI_RELEASE)\30000
    $(COPY) $(NLSDIR)\warpin\warpin.tmf $(WPI_RELEASE)\30000
    $(COPY) $(NLSMODULESDIR)\warpin.hlp $(WPI_RELEASE)\30000
    $(COPY) $(MODULESDIR)\wic.exe $(WPI_RELEASE)\30001
    $(COPY) $(NLSMODULESDIR)\wicpm.exe $(WPI_RELEASE)\30001
    $(COPY) $(NLSMODULESDIR)\stub.exe $(WPI_RELEASE)\30001
    $(COPY) $(NLSMODULESDIR)\wicpm.inf $(WPI_RELEASE)\30001
    $(COPY) $(NLSMODULESDIR)\wpi_prog.inf $(WPI_RELEASE)\30001
    $(COPY) $(NLSMODULESDIR)\wpi_user.inf $(WPI_RELEASE)\30001
    $(COPY) $(MODULESDIR)\warpin.sym $(WPI_RELEASE)\30001
    $(COPY) $(MODULESDIR)\wic.sym $(WPI_RELEASE)\30001
    $(COPY) $(MODULESDIR)\wicpm.sym $(WPI_RELEASE)\30001
    $(COPY) $(MODULESDIR)\wpirtl.sym $(WPI_RELEASE)\30001
    $(COPY) runwic.cmd $(WPI_RELEASE)\30001
!if [@dir $(NLSDIR)\readme.txt >NUL 2>&1]
    $(COPY) readme.txt $(WPI_RELEASE)\30001
!else
    $(COPY) $(NLSDIR)\readme.txt $(WPI_RELEASE)\30001
!endif
!if [@dir $(NLSDIR)\history.txt >NUL 2>&1]
    $(COPY) history.txt $(WPI_RELEASE)\30001
!else
    $(COPY) $(NLSDIR)\history.txt $(WPI_RELEASE)\30001
!endif
    $(COPY) COPYING $(WPI_RELEASE)\30001
    $(COPY) test\apps.cmd $(WPI_RELEASE)\30001\test
    $(COPY) test\apps.wis $(WPI_RELEASE)\30001\test

wpi: release
    makewpi.cmd $(WPI_RELEASE) $(WPI_NLS_CODE) $(OUTPUTDIR)

allwpi: wpi
    $(MAKE) WPI_NLS_CODE=007 wpi
    $(MAKE) WPI_NLS_CODE=034 wpi
    $(MAKE) WPI_NLS_CODE=039 wpi
    $(MAKE) WPI_NLS_CODE=049 wpi

test: all
!if [@md $(MODULESDIR)\test 2> NUL]
!endif
    $(COPY) $(NLSMODULESDIR)\warpin.exe $(MODULESDIR)\test
    $(COPY) $(MODULESDIR)\wpirtl.dll $(MODULESDIR)\test
    $(COPY) $(NLSDIR)\warpin\warpin.tmf $(MODULESDIR)\test
    $(COPY) $(NLSMODULESDIR)\warpin.hlp $(MODULESDIR)\test
    $(COPY) $(MODULESDIR)\wic.exe $(MODULESDIR)\test
    $(COPY) $(NLSMODULESDIR)\wicpm.exe $(MODULESDIR)\test

testclean:
    -@$(RM) $(MODULESDIR)\test\warpin.exe 2> NUL
    -@$(RM) $(MODULESDIR)\test\wpirtl.dll 2> NUL
    -@$(RM) $(MODULESDIR)\test\warpin.tmf 2> NUL
    -@$(RM) $(MODULESDIR)\test\warpin.hlp 2> NUL
    -@$(RM) $(MODULESDIR)\test\wic.exe 2> NUL
    -@$(RM) $(MODULESDIR)\test\wicpm.exe 2> NUL

clean: testclean
    cleanup.cmd y $(MODULESDIR)
