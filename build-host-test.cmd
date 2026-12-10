@echo off
rem FMM-O))): build the host simulator with a native MinGW-w64 GCC and run
rem app\tests\basic.txt against it. Needs the WinLibs GCC from winget:
rem   winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
setlocal
set "ROOT=%~dp0"
set "PY=C:\Users\User\AppData\Local\Programs\Python\Python312\python.exe"

rem MinGW-w64 ships gcc.exe but no cc.exe; build.py defaults CC=cc, so alias it.
for /d %%D in ("%LOCALAPPDATA%\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_*") do set "MINGW=%%D\mingw64\bin"
if not defined MINGW (
  echo WinLibs GCC not found under %%LOCALAPPDATA%%\Microsoft\WinGet\Packages 1>&2
  echo install it with: winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT 1>&2
  exit /b 2
)
set "PATH=%MINGW%;%PATH%"
if not exist "%MINGW%\cc.exe" set "CC=gcc"

rem The stock Pillow wheels on Windows have no raqm/FriBiDi (see build-web.cmd).
set "X0X_FONTSET=terminus"

"%PY%" "%ROOT%..\fm1-base\tools\build.py" "%ROOT%app" --host %*
if errorlevel 1 exit /b %errorlevel%

"%ROOT%app\build\host\fmm-o_host.exe" "%ROOT%app\tests\basic.txt" "%ROOT%app\build\host"
if errorlevel 1 exit /b %errorlevel%
"%ROOT%app\build\host\fmm-o_host.exe" "%ROOT%app\tests\backup.txt" "%ROOT%app\build\host"
exit /b %errorlevel%
