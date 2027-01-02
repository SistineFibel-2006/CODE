@echo off
setlocal
set "XK_EDITOR="
if exist "%~dp0emacs\bin\runemacs.exe" set "XK_EDITOR=%~dp0emacs\bin\runemacs.exe"
if not defined XK_EDITOR for %%E in (runemacs.exe emacs.exe) do if not defined XK_EDITOR set "XK_EDITOR=%%~$PATH:E"
if not defined XK_EDITOR for /d %%D in ("%ProgramFiles%\Emacs\emacs-*" "%ProgramFiles%\Emacs" "%LOCALAPPDATA%\Programs\Emacs\emacs-*" "%USERPROFILE%\scoop\apps\emacs\current") do if exist "%%~fD\bin\runemacs.exe" set "XK_EDITOR=%%~fD\bin\runemacs.exe"
if not defined XK_EDITOR (
  echo Select runemacs.exe from GNU Emacs 30.2 or later.
  for /f "usebackq delims=" %%E in (`powershell.exe -NoProfile -STA -Command "Add-Type -AssemblyName System.Windows.Forms; $d=New-Object System.Windows.Forms.OpenFileDialog; $d.Filter='GNU Emacs|runemacs.exe;emacs.exe'; if($d.ShowDialog() -eq 'OK'){$d.FileName}"`) do set "XK_EDITOR=%%E"
)
if not defined XK_EDITOR goto failed
if not exist "%~dp0config\xk-start.el" goto failed
start "" "%XK_EDITOR%" -Q -l "%~dp0config\xk-start.el" %*
if errorlevel 1 goto failed
exit /b 0
:failed
echo Cannot start Emacs. Check Emacs and config files. > "%TEMP%\XK-Emacs-startup.log"
echo Startup failed. See "%TEMP%\XK-Emacs-startup.log"
pause
exit /b 1
