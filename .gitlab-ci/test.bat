REM Execute module test for a module named %TEST%, download and install latest build if needed

@echo on

set INSTALL_DIR="C:\scilab"
set LOG_PATH=%SCI_VERSION_STRING%\%ARCH%-windows

REM Create log folder
if not exist %LOG_PATH% mkdir %LOG_PATH%

call "%SCI_VERSION_STRING%.bin.%ARCH%.exe" ^
  /TASKS=!desktopicon,!AssociateSCESCI,!AssociateTSTDEM,!AssociateSCICOS,!AssociateSOD ^
  /NOICONS /SUPPRESSMSGBOXES /SILENT /SP- ^
  /LOG="%LOG_PATH%\test_iss_install_%CI_COMMIT_SHORT_SHA%.log" ^
  /DIR="%INSTALL_DIR%"

if errorlevel 1 (
  echo "Scilab Installation failed"
  exit 1
)
:installed


@echo on
setlocal EnableExtensions

REM check if Scilex exists
if not exist "%INSTALL_DIR%\bin\Scilex.exe" (
  echo "%INSTALL_DIR%\bin\Scilex.exe does not exist."
  exit 1
)

@echo on
call "%INSTALL_DIR%\bin\Scilex.exe" -quit -e "test_run('%TEST%',[],[],'%LOG_PATH%\%TEST%.xml'); [__msg__, __err__] = lasterror(), exit(__err__)"
if errorlevel 1 (
  echo "Scilab exit with code %errorlevel%"
  exit 1
)

if not exist %LOG_PATH%\%TEST%.xml (
  echo "Missing %TEST%.xml"
  exit 1
)