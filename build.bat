@echo off
cd /d %~dp0
py tools\build.py %*
pause
