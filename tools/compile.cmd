@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0"
if /i "%VSCMD_ARG_TGT_ARCH%"=="x64" goto compiler
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto missing
for /f "usebackq tokens=*" %%v in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%v"
if not defined VSROOT goto missing
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 goto missing
:compiler
where cl >nul 2>&1
if errorlevel 1 goto missing
set "CL="
set "_CL_="
set "LINK="
set "_LINK_="
cd source
if not exist build mkdir build
lib /nologo /machine:x64 /def:sdk\vicehook\ViceHook.def /out:build\ViceHook.lib || exit /b 1
cl /nologo /MP3 /std:c++17 /O2 /EHsc /MT /LD /utf-8 /W3 /Brepro /experimental:deterministic "/pathmap:%CD%=S:\source" /D_CRT_SECURE_NO_WARNINGS /Isdk\vicehook\inc /Isrc /Fobuild\ src\*.cpp /link /Brepro /LIBPATH:build ViceHook.lib user32.lib gdi32.lib /OUT:build\Kerosene.asi
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /O2 /EHsc /MT /LD /utf-8 /W4 /Brepro /experimental:deterministic "/pathmap:%CD%=S:\source" /Fobuild\bridge.obj bridge\photo.cpp /link /Brepro /OUT:build\ShadesUpPhoto.asi
if errorlevel 1 exit /b 1
cl /nologo /std:c++17 /O2 /EHsc /MT /utf-8 /W4 /wd4191 /Fobuild\clock-test.obj /Fe:build\clock-test.exe bridge\tests.cpp
if errorlevel 1 exit /b 1
cd build
clock-test.exe || exit /b 1
cd ..\..
for %%t in (menu-test reach-test motion-test continuity-test) do (
  cl /nologo /std:c++17 /EHsc /O2 /W4 /utf-8 /MT /Isource\src %%t.cpp /Fo:%%t.obj /Fe:%%t.exe
  if errorlevel 1 exit /b 1
  %%t.exe || exit /b 1
)
echo All offline C++ tests passed.
exit /b 0
:missing
echo Open an x64 Native Tools Command Prompt for Visual Studio 2022 or install MSVC x64 Build Tools.
exit /b 1
