@echo off
rem usage: tools\permute.bat ADDR [extra permuter args, e.g. -j4]
rem Runs decomp-permuter on perm\ADDR (create it first with tools\perm_setup.py).
set ROOT=%~dp0..
set PATH=%ROOT%\toolchain\shim;%PATH%
py "%ROOT%\toolchain\ext\decomp-permuter\permuter.py" "%ROOT%\perm\%1" %2 %3 %4 %5
