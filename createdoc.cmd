/* $Id: createdoc.cmd 272 2003-07-04 14:43:24Z umoeller $ */

/* createdoc.cmd:

    this calls xdoc.exe on all the *.c files in \main and \frontend
    to have HTML reference documentation created.

    xdoc.exe must be in ..\xwphelpers (which is true if you have
    checked out the xwphelpers repository).

    After this has been executed, open HTML\index.html to view the
    documentation. */

'..\xwphelpers\xdoc "-iinclude;..\xwphelpers\include" ..\xwphelpers\src\helpers\*.c ..\xwphelpers\src\cppbase\*.cpp src\wiarchive\*.cpp src\engine\*.cpp src\frontend\*.cpp'

dir = directory();

rc = SysCreateObject('WPShadow', "index.html", dir, "SHADOWID="dir"\HTML\index.html", 'F')

