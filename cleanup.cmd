/* Cleanup WarpIN */
signal on halt
parse upper arg y2all outdir .
if outdir = '' then
  outdir = 'bin'
'@echo off'

/* Compiled WarpIN files */
say 'Do you wish to delete all .OBJ, .RES, .EXE, .DLL, .DEF, .MAP and .SYM files in'
call charout , 'the source directories [Y/N] ? '
if y2all = 'Y' then say 'Y'; else parse upper linein yn .
if y2all = 'Y' | yn = 'Y' then do
  call deletefiles outdir'\*.exe'
  call deletefiles outdir'\*.dll'
  call deletefiles outdir'\*.sym'
  call deletefiles outdir'\*.obj'
  call deletefiles outdir'\*.def'
  call deletefiles outdir'\*.res'
  call deletefiles outdir'\001\*.exe'
  call deletefiles outdir'\001\*.sym'
  call deletefiles outdir'\001\*.obj'
  call deletefiles outdir'\001\*.res'
  call deletefiles outdir'\007\*.exe'
  call deletefiles outdir'\007\*.sym'
  call deletefiles outdir'\007\*.obj'
  call deletefiles outdir'\007\*.res'
  call deletefiles outdir'\034\*.exe'
  call deletefiles outdir'\034\*.sym'
  call deletefiles outdir'\034\*.obj'
  call deletefiles outdir'\034\*.res'
  call deletefiles outdir'\039\*.exe'
  call deletefiles outdir'\039\*.sym'
  call deletefiles outdir'\039\*.obj'
  call deletefiles outdir'\039\*.res'
  call deletefiles outdir'\049\*.exe'
  call deletefiles outdir'\049\*.sym'
  call deletefiles outdir'\049\*.obj'
  call deletefiles outdir'\049\*.res'
  call deletefiles outdir'\exe_st\*.obj'
  call deletefiles outdir'\helpers\*.obj'
  call deletefiles outdir'\map\*.map'
  call deletefiles outdir'\map\001\*.map'
  call deletefiles outdir'\map\007\*.map'
  call deletefiles outdir'\map\034\*.map'
  call deletefiles outdir'\map\039\*.map'
  call deletefiles outdir'\map\049\*.map'
  call deletefiles outdir'\stub\*.obj'
  call deletefiles outdir'\stub\001\*.obj'
  call deletefiles outdir'\stub\007\*.obj'
  call deletefiles outdir'\stub\034\*.obj'
  call deletefiles outdir'\stub\039\*.obj'
  call deletefiles outdir'\stub\049\*.obj'
  call deletefiles outdir'\subsys\*.obj'
  call deletefiles 'tools\xdoc.exe'
  call deletefiles 'tools\xdoc\xdoc.sym'
  call deletefiles 'tools\inf2html.exe'
  call deletefiles 'tools\strrpl.exe'
  call deletefiles 'tools\strrpl\*.obj'
  call deletefiles 'tools\strrpl\*.exe'
  call deletefiles 'tools\strrpl\*.map'
end

/* LIB files */
call charout , 'Do you wish to delete the LIB files [Y/N] ? '
if y2all = 'Y' then say 'Y'; else parse upper linein yn .
if y2all = 'Y' | yn = 'Y' then do
  call deletefiles outdir'\*.lib'
  call deletefiles outdir'\exe_st\*.lib'
  call deletefiles outdir'\helpers\*.lib'
  call deletefiles outdir'\subsys\*.lib'
end

/* INF/HLP files */
call charout , 'Do you wish to delete the INF/HLP files [Y/N] ? '
if y2all = 'Y' then say 'Y'; else parse upper linein yn .
if y2all = 'Y' | yn = 'Y' then do
  call deletefiles outdir'\001\*.inf'
  call deletefiles outdir'\001\*.hlp'
  call deletefiles outdir'\007\*.inf'
  call deletefiles outdir'\007\*.hlp'
  call deletefiles outdir'\034\*.inf'
  call deletefiles outdir'\034\*.hlp'
  call deletefiles outdir'\039\*.inf'
  call deletefiles outdir'\039\*.hlp'
  call deletefiles outdir'\049\*.inf'
  call deletefiles outdir'\049\*.hlp'
end

/* IPF source files */
call charout , 'Do you wish to delete the IPF source files [Y/N] ? '
if y2all = 'Y' then say 'Y'; else parse upper linein yn .
if y2all = 'Y' | yn = 'Y' then do
  call deletefiles outdir'\001\*.ipf'
  call deletefiles outdir'\007\*.ipf'
  call deletefiles outdir'\034\*.ipf'
  call deletefiles outdir'\039\*.ipf'
  call deletefiles outdir'\049\*.ipf'
  call deletefiles '001\help\*.bmp'
  call deletefiles '001\wicpm_user\*.bmp'
  call deletefiles '001\wpi_prog\*.bmp'
  call deletefiles '001\wpi_prog_old\*.bmp'
  call deletefiles '001\wpi_user\*.bmp'
  call deletefiles '007\help\*.bmp'
  call deletefiles '007\wicpm_user\*.bmp'
  call deletefiles '007\wpi_prog\*.bmp'
  call deletefiles '007\wpi_prog_old\*.bmp'
  call deletefiles '007\wpi_user\*.bmp'
  call deletefiles '034\help\*.bmp'
  call deletefiles '034\wicpm_user\*.bmp'
  call deletefiles '034\wpi_prog\*.bmp'
  call deletefiles '034\wpi_prog_old\*.bmp'
  call deletefiles '034\wpi_user\*.bmp'
  call deletefiles '039\help\*.bmp'
  call deletefiles '039\wicpm_user\*.bmp'
  call deletefiles '039\wpi_prog\*.bmp'
  call deletefiles '039\wpi_prog_old\*.bmp'
  call deletefiles '039\wpi_user\*.bmp'
  call deletefiles '049\help\*.bmp'
  call deletefiles '049\wicpm_user\*.bmp'
  call deletefiles '049\wpi_prog\*.bmp'
  call deletefiles '049\wpi_prog_old\*.bmp'
  call deletefiles '049\wpi_user\*.bmp'
end

call removedir outdir'\001'
call removedir outdir'\007'
call removedir outdir'\034'
call removedir outdir'\039'
call removedir outdir'\049'
call removedir outdir'\exe_st'
call removedir outdir'\helpers'
call removedir outdir'\map\001'
call removedir outdir'\map\007'
call removedir outdir'\map\034'
call removedir outdir'\map\039'
call removedir outdir'\map\049'
call removedir outdir'\map'
call removedir outdir'\subsys'
call removedir outdir'\stub\001'
call removedir outdir'\stub\007'
call removedir outdir'\stub\034'
call removedir outdir'\stub\039'
call removedir outdir'\stub\049'
call removedir outdir'\stub'
call removedir outdir
return

halt:
  say
  return

deletefiles: procedure
  arg name
  'if exist' name 'del' name
  return

removedir: procedure
  arg name
  'if exist' name 'rd' name '2>nul'
  return
