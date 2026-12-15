@echo off
rem Sukompiliuoja C++ dali be CMake:
rem   build\native\shop_native.dll - WinForms langui (gui\ShopGui)
rem   build\shop.exe               - konsolinei programai
rem Visual Studio randama automatiskai, todel tinka paprastas cmd.
rem Paprastai jo leisti nereikia: "dotnet run --project gui\ShopGui" ji iskviecia pats.
setlocal

set "ROOT=%~dp0"
set "SRC=%ROOT%src"
set "OUT=%ROOT%build\native"
set "OBJ=%ROOT%build\obj"

rem ===== Visual Studio C++ kompiliatoriaus paieska =====
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :novs
set "VSDIR="
"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath > "%TEMP%\shop_vsdir.txt"
set /p VSDIR=<"%TEMP%\shop_vsdir.txt"
del "%TEMP%\shop_vsdir.txt" >nul 2>&1
if not defined VSDIR goto :nocpp
if not exist "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" goto :nocpp
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 goto :nocpp

setlocal EnableDelayedExpansion

rem ===== Kompiliavimas =====
if exist "%OBJ%" rmdir /s /q "%OBJ%"
mkdir "%OBJ%"
if not exist "%OUT%" mkdir "%OUT%"

set "SOURCES="
for /r "%SRC%" %%f in (*.cpp) do set SOURCES=!SOURCES! "%%f"

echo Kompiliuojamas C++ kodas...
cl /nologo /c /std:c++17 /EHsc /utf-8 /O2 /MT /W3 /DNDEBUG /I"%SRC%" /Fo"%OBJ%\\" !SOURCES!
if errorlevel 1 goto :failed

rem Bendri objektai: visi, isskyrus main (konsole) ir shop_api (DLL)
set "CORE="
for %%f in ("%OBJ%\*.obj") do (
    if /i not "%%~nf"=="main" if /i not "%%~nf"=="shop_api" set CORE=!CORE! "%%f"
)

link /nologo /DLL /OUT:"%OUT%\shop_native.dll" !CORE! "%OBJ%\shop_api.obj" winsqlite3.lib
if errorlevel 1 goto :failed
link /nologo /OUT:"%ROOT%build\shop.exe" !CORE! "%OBJ%\main.obj" winsqlite3.lib
if errorlevel 1 goto :failed

echo Sukurta: build\native\shop_native.dll ir build\shop.exe
exit /b 0

:novs
echo KLAIDA: nerasta Visual Studio. Idiekite Visual Studio 2022 su "Desktop development with C++".
exit /b 1

:nocpp
echo KLAIDA: Visual Studio neturi C++ kompiliatoriaus. Visual Studio Installer - Modify - pazymekite "Desktop development with C++".
exit /b 1

:failed
echo KLAIDA: C++ kompiliavimas nepavyko (zr. klaidas virsuje).
exit /b 1
