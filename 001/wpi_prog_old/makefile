#
# makefile:
#       makefile for $(WPI_NLS_CODE)/wpi_prog_old directory.
#       For use with IBM NMAKE, which comes with the IBM compilers,
#       the Developer's Toolkit, and the DDK.
#
#       All the makefiles have been restructured with V1.0.0.
#
#       Called from:    main makefile
#
#       Input:          *.html
#
#       Output:         $(NLSMODULESDIR)/wpi_prog.inf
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
.SUFFIXES: .html .ipfc .inf

!if [@md $(NLSMODULESDIR) 2> NUL]
!endif

# The main target:
# If we're called from the main makefile, MAINMAKERUNNING is defined,
# and we'll set $(OBJS) as our targets (which will go on).
# Otherwise, we call the main makefile, which will again call ourselves later.
all:   \
#!ifndef MAINMAKERUNNING
#    callmainmake
#    @echo ----- Leaving $(MAKEDIR)
#!else
    $(NLSMODULESDIR)\wpi_prog.inf
    @echo ----- Leaving $(MAKEDIR)
#!endif

callmainmake:
    @echo $(MAKEDIR)\makefile: Recursing to main makefile.
    @cd ..\..
    @$(MAKE)
    @echo $(MAKEDIR)\makefile: Returned from main makefile. Done.

$(NLSMODULESDIR)\wpi_prog.ipf: *.html *.gif
    ..\html2ipf $(@B).html $(@R).ipf

$(NLSMODULESDIR)\wpi_prog.inf: $(@R).ipf
    ipfc /inf $(@R).ipf $@
