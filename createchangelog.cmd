/* $Id: createchangelog.cmd 272 2003-07-04 14:43:24Z umoeller $ */

/* createchangelog.cmd:

    this calls xdoc.exe on all the *.c files in \main and \frontend
    to have a plain-text CHANGELOG file generated from the sources.

    xdoc.exe must be in ..\xwphelpers (which is true if you have
    checked out the xwphelpers repository).
*/

'..\xwphelpers\xdoc -C "-iinclude;..\xwphelpers\include" ..\xwphelpers\src\helpers\*.c ..\xwphelpers\src\cppbase\*.cpp src\wiarchive\*.cpp src\engine\*.cpp src\frontend\*.cpp src\stub\*.cpp'


