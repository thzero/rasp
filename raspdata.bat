@echo off

set RASPDIR=c:\pro\rasp
set MainProg=%raspdir%\raspdata.awk
set HeadProg=%raspdir%\raspdata.hed
set LastProg=%raspdir%\delkey.awk

set OutFile=

set Capt=
set Geez=T 
set Head=T
set Vel=V
set Imp=T

rem sort order = Impulse,  Motor,  Altitude, Velocity, Gee,
rem              FileName, Extent
rem              ( left as an exercise for the DOS'er ;-)

set Sort=I

if not "%1"=="-o" goto outfile
  shift
  set OutFile=%1
  shift

:outfile

if not exist raspdata.prm goto getcapt
  del raspdata.prm

:getcapt

if "%Capt%"=="" goto nocapt
   echo capt   %Capt%  > raspdata.prm

:nocapt
  echo geez    %Geez% >> raspdata.prm
  echo vtype   %Vel%  >> raspdata.prm
  echo sort    %Sort% >> raspdata.prm
  echo imp     %Imp%  >> raspdata.prm
  echo done           >> raspdata.prm

if not "%Head%"=="T" goto noheaad

   if not "%OutFile%"=="" goto outhed
      gawk -f %HeadProg% %1
      goto nohead

:outhed
      gawk -f %HeadProg% %1 > %OutFile%
      goto nohead

:nohead

gawk -f %MainProg% %1 %2 %3 %4 %5 %6 %7 %8 %9 | sort > raspdata.tmp

if not "%OutFile%"=="" goto outdat
   gawk -f %LastProg% raspdata.tmp 
   goto ender

:outdat
   gawk -f %LastProg% raspdata.tmp >> %OutFile%

:ender

del raspdata.prm
del raspdata.tmp
