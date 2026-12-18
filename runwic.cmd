/**/
call RxFuncAdd 'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
call SysLoadFuncs
parse arg args
warpindir = strip(SysIni(USER, 'WarpIN', 'Path'), , d2c(0))
if warpindir = 'ERROR:' then
  '@wic.exe' args
else do
  oldbeginlibpath = SysQueryExtLIBPATH('B')
  newbeginlibpath = oldbeginlibpath||warpindir
  call SysSetExtLIBPATH newbeginlibpath, 'B'
  if right(warpindir, 1) \= '\' then
    warpindir = warpindir'\'
  '@'warpindir'wic.exe' args
  call SysSetExtLIBPATH oldbeginlibpath, 'B'
end
