/**/
wpistem = 'warpin-1-0-26'
filetime = '01:26:00'
wisfile = 'warpin.wis'
packages.0 = 2
packages.1.id = 30000
packages.1.dir = '30000'
packages.2.id = 30001
packages.2.dir = '30001'
/**/
call RxFuncAdd 'SysLoadFuncs', 'RexxUtil', 'SysLoadFuncs'
call SysLoadFuncs
parse arg reldir nlsdir outdir
if reldir = ''then do
  say 'Usage: makewpi <release directory> [<nls directory> [<output directory>]]'
  return
end
makedir = directory()
reldir = directory(reldir)
if reldir = '' then do
  say 'Invalid release directory'
  return
end
if nlsdir = '' | nlsdir = '001' then do
  nlssuf = ''
  nlsdir = '001'
end; else
  nlssuf = '_'nlsdir

if outdir = '' then
  outdir = makedir'\bin'

call directory outdir
wic1 = '@wic' reldir'\'wpistem||nlssuf '-a'
wic2 = ''
do i = 1 to packages.0
  wic2 = wic2 packages.i.id '-r -c'reldir'\'packages.i.dir '*'
  call setfiletime reldir'\'packages.i.dir
end
wic3 = '-u'makedir'\bin\'nlsdir'\stub.exe' '-s' makedir'\'nlsdir'\warpin\'wisfile
call SysFileDelete reldir'\'wpistem||nlssuf'.exe'
wic1 wic2 wic3
call setfiletime reldir'\'wpistem||nlssuf'.exe'
call directory makedir
return

setfiletime: procedure expose filetime makedir
  parse arg pkgdir
  call SysFileTree pkgdir'\*', 'stem', 'FOS'
  filedate = date('S')
  filedate = left(filedate,4)'-'substr(filedate,5,2)'-'substr(filedate,7,2)
  do i = 1 to stem.0
    call SysSetFileDateTime stem.i, filedate, filetime
    '@'makedir'\tools\setftime' stem.i
  end
  return
