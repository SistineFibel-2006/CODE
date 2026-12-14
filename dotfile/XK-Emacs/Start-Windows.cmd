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
if not defined XK_EDITOR exit /b 1
start "" "%XK_EDITOR%" --init-directory="%~dp0config" %*
