call :StartSection test_section "testing section" true
echo testing blablabla
call :EndSection test_section

REM Function used to display section in gitlab logs
:Epoch
  set "tmp=%TEMP%\_epoch%RANDOM%.js"
  > "%tmp%" echo WScript.Echo(Math.floor(new Date().getTime()/1000));
  for /f %%T in ('cscript //nologo "%tmp%"') do set "TS=%%T"
  del "%tmp%"
  exit /b

:StartSection
    @echo off
    set "NAME=%~1"
    set "TITLE=%~2"
    set "COLLAPSED=%~3"
    if /i "!COLLAPSED!"=="true" (set "COL=true") else (set "COL=false")
    call :Epoch
    echo [0Ksection_start:!TS!:!NAME![collapsed=!COL!]
    echo [0K!TITLE!
    @echo on
    @exit /b

:EndSection
    @echo off
    set "NAME=%~1"
    call :Epoch
    echo [0Ksection_end:!TS!:!NAME!
    echo [0K
    @echo on
    @exit /b

exit 1


@echo off

set ARCH=x64
set LOGDIR="%SCI_VERSION_STRING%"

if "%1" == "" (
    echo This script compiles dependencies of Scilab for Windows x64.
    echo.
    echo Syntax: %~n0 ^<dependency^> with dependency equal to:
    echo  - 'version': display versions of dependencies,
    echo  - 'download': download all dependencies,
    echo  - 'copy': download all dependencies,
    echo  - 'fromscratch': 'download' + 'copy'.
    echo.
    exit(42)
)

echo Scilab prerequirements for Windows %ARCH% in branch %BRANCH%
if exist "%LOGDIR%" (
    echo logging into existing "%LOGDIR%"
) else (
    mkdir "%LOGDIR%" && echo "%LOGDIR%" created
)

rem ################################
rem ##### DEPENDENCIES VERSION #####
rem ################################
set SVN_REVISION=30140

rem ###############################
rem ##### ARGUMENT MANAGEMENT #####
rem ###############################
:loop
    if "%1" == "" goto :done
    if "%1" == "version" (
        call :make_versions
    )
    if "%1" == "fromscratch" (
        call :download_prereqs
        call :make_versions
        call :copy
    )
    if "%1" == "download" (
        call :download_prereqs
    )
    if "%1" == "copy" (
        call :copy
    )
    shift
goto :loop

rem #####################
rem ##### FUNCTIONS #####
rem #####################

:make_versions
    echo SVN_REVISION = %SVN_REVISION%
    echo SVN_REVISION = %SVN_REVISION% > "%LOGDIR%/prebuild_svn_revision.log"
    if exist prereq.zip (
        unzip -l prereq.zip > "%LOGDIR%/prebuild_svn_revision.log"
    )
    goto :eof

:download_prereqs
    curl.exe -L -k -o prereq.zip https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-svn-revision-%SVN_REVISION%-windows_x64.zip || exit 1
    unzip.exe -qt prereq.zip || exit 1
    goto :eof

:copy
    copy /Y prereq.zip prerequirements-%SCI_VERSION_STRING%-windows_x64.zip
    goto :eof

:done
