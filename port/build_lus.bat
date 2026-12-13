@echo off
rem Build libultraship (pinned 2.0.0.0, port/libultraship) standalone with the Visual Studio toolchain.
rem Usage: port\build_lus.bat   (from the repo root). Output: port\build-lus\
setlocal
set VS=C:\Program Files\Microsoft Visual Studio\18\Community
rem git (bundled with VS) for FetchContent; vswhere for vcpkg's toolchain detection
set PATH=%VS%\Common7\IDE\CommonExtensions\Microsoft\TeamFoundation\Team Explorer\Git\cmd;C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
rem private vcpkg in port\vcpkg (vcvars points VCPKG_ROOT at the copy inside Visual Studio, which libultraship
rem would try to git-pull; leave the VS install alone)
set VCPKG_ROOT=%~dp0vcpkg
set CMAKE=%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe
rem Visual Studio generator: libultraship's vcpkg setup picks the triplet from CMAKE_VS_PLATFORM_NAME
"%CMAKE%" -S "%~dp0libultraship" -B "%~dp0build-lus" -G "Visual Studio 18 2026" -A x64 -DUSE_AUTO_VCPKG=ON -DGBI_UCODE=F3DEX_GBI_2 || exit /b 1
"%CMAKE%" --build "%~dp0build-lus" --config Release || exit /b 1
echo BUILD OK
