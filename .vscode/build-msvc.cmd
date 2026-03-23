@echo off
setlocal

call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1

if not exist "%~dp0..\.build" mkdir "%~dp0..\.build"

cl /std:c++17 /utf-8 /Zi /EHsc /nologo ^
  /Fo:"%~dp0..\.build\\" ^
  /Fd:"%~dp0..\.build\vc143.pdb" ^
  /Fe:"%~dp0..\.build\GloryArena.exe" ^
  "%~dp0..\main.cpp" ^
  "%~dp0..\character.cpp" ^
  /link /PDB:"%~dp0..\.build\GloryArena.pdb" /ILK:"%~dp0..\.build\GloryArena.ilk"

exit /b %errorlevel%
