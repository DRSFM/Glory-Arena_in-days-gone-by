@echo off
setlocal

call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1

set "ROOT=%~dp0.."
set "RAYLIB_LIB=%ROOT%\vendor\raylib\projects\VS2022\raylib\build\raylib\bin\x64\Release\raylib.lib"

if not exist "%RAYLIB_LIB%" (
  echo raylib.lib not found, building vendored raylib first...
  "C:\Program Files\PowerShell\7\pwsh.exe" -File "%ROOT%\tools\build-raylib-lib.ps1"
  if errorlevel 1 exit /b 1
)

if not exist "%ROOT%\.build" mkdir "%ROOT%\.build"

cl /std:c++17 /utf-8 /Zi /EHsc /nologo ^
  /MD ^
  /I"%ROOT%\vendor\raylib\src" ^
  /Fo:"%ROOT%\.build\\" ^
  /Fd:"%ROOT%\.build\GloryArenaWindow.vc143.pdb" ^
  /Fe:"%ROOT%\.build\GloryArenaWindow.exe" ^
  "%ROOT%\visual_main.cpp" ^
  /link ^
  /LIBPATH:"%ROOT%\vendor\raylib\projects\VS2022\raylib\build\raylib\bin\x64\Release" ^
  raylib.lib kernel32.lib user32.lib gdi32.lib winmm.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib ^
  /PDB:"%ROOT%\.build\GloryArenaWindow.pdb" ^
  /ILK:"%ROOT%\.build\GloryArenaWindow.ilk"

exit /b %errorlevel%
