REM Scilab ( http://www.scilab.org/ ) - This file is part of Scilab
REM Copyright (C) 2022 - Dassault Systèmes S.E. - Clément DAVID
REM Copyright (C) 2022 - Dassault Systèmes S.E. - Cédric DELAMARRE
REM
REM Builder script for building Scilab on Windows
REM
REM NOTE: log all commands to log files to avoid hitting Gitlab log limit

REM set Visual Studio environment
call "%VS2022INSTALLDIR%\Common7\Tools\VsDevCmd.bat"
echo on

set EXIT_STATUS=1
set ARTIFACT_PATH=%cd%

REM Create log folder
set LOG_PATH=%ARTIFACT_PATH%\%SCI_VERSION_STRING%
if not exist %LOG_PATH% mkdir %LOG_PATH%

REM cleanup pre-requirements
DEL /q prereq.zip
set OVERRIDE_THIRDPARTY=0
git clean -fxd scilab/bin scilab/java scilab/libs scilab/modules/tclsci/tcl scilab/thirdparty scilab/tools > nul
del /f /q /a scilab\svn-info.txt scilab\version.txt

if "%CI%" NEQ "" (
    REM CI log section cleanup
    powershell -Command "Write-Host (`e[0Ksection_start:$((Get-Date -UFormat %%s)):cleanup[collapsed=true]`r`e[0K0KCleaning %CI_PROJECT_DIR%)"

    REM remove installer and logs older than 3 days
    forfiles /p "%CI_PROJECT_DIR%" /m scilab-.* /d -3 /c "cmd /c if @isdir==TRUE (rmdir /s /q  @path) else (del /q @path)"

    REM removes pre-requirements archive older than 3 days
    forfiles /p "%CI_PROJECT_DIR%" /m prerequirements-.* /d -3 /c "cmd /c del /q @path"
    powershell -Command "Write-Host (`e[0Ksection_stop:$((Get-Date -UFormat %%s)):cleanup[collapsed=true]`r`e[0K0K)"

    REM CI log section tmpfs
    powershell -Command "Write-Host (`e[0Ksection_start:$((Get-Date -UFormat %%s)):tmpfs[collapsed=true]`r`e[0K0KSetup tmpfs)"

    REM setup build path in RAM
    mkdir C:\tmpfs\scilab
    xcopy /Q /E /H "scilab" "C:\tmpfs\scilab"
    cd C:\tmpfs
    powershell -Command "Write-Host (`e[0Ksection_stop:$((Get-Date -UFormat %%s)):tmpfs[collapsed=true]`r`e[0K0K)"

)

REM custom build for this commit or tag
powershell -Command "Write-Host (`e[0Ksection_start:$((Get-Date -UFormat %%s)):prerequirements[collapsed=true]`r`e[0K0KGetting prerequirements)"

move /Y "%ARTIFACT_PATH%\prerequirements-%SCI_VERSION_STRING%-windows_x64.zip" prereq.zip
IF NOT EXIST prereq.zip (
    REM custom build for this branch
    copy -a "%ARTIFACT_PATH%\prerequirements-scilab-branch-${BRANCH}.bin.${ARCH}.tar.xz" "prereq.tar.xz"
)
IF NOT EXIST prereq.zip (
    REM download prebuild for the MR branch
    curl.exe -Lk -o prereq.zip https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-%CI_MERGE_REQUEST_SOURCE_BRANCH_NAME%-windows_x64.zip
    unzip.exe -qt prereq.zip || DEL /q prereq.zip
)
IF NOT EXIST prereq.zip (
    REM download prebuild for the target branch
    curl.exe -Lk -o prereq.zip https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-%BRANCH%-windows_x64.zip
    unzip.exe -qt prereq.zip || DEL /q prereq.zip
    set OVERRIDE_THIRDPARTY=1
)
IF NOT EXIST prereq.zip (
    REM fallback to the default branch
    curl.exe -Lk -o prereq.zip https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-%CI_DEFAULT_BRANCH%-windows_x64.zip
    unzip.exe -qt prereq.zip || DEL /q prereq.zip
    set OVERRIDE_THIRDPARTY=1
)
IF NOT EXIST prereq.zip (
    REM fallback to the main branch
    curl.exe -Lk -o prereq.zip https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements/prerequirements-scilab-branch-main-windows_x64.zip
    unzip.exe -qt prereq.zip || DEL /q prereq.zip
    set OVERRIDE_THIRDPARTY=1
)

unzip -o prereq.zip -d scilab > %LOG_PATH%\build_prereq_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 goto end

REM display svn revision
type scilab\svn-info.txt
IF %ERRORLEVEL% NEQ 0 goto end

REM patch thirdparty JARs on WIP Merge-Request
if %OVERRIDE_THIRDPARTY% NEQ 0 (
    curl.exe -Lk -o thirdparty.zip https://oos.eu-west-2.outscale.com/scilab-releases-dev/prerequirements-sources/thirdparty-scilab-branch-%CI_MERGE_REQUEST_SOURCE_BRANCH_NAME%.zip
    unzip.exe -qt thirdparty.zip || DEL /q thirdparty.zip
)
IF EXIST thirdparty.zip (
    rd /s /q scilab\thirdparty\
    mkdir scilab\thirdparty\
    unzip.exe -o thirdparty.zip -d scilab\thirdparty\
)
powershell -Command "Write-Host (`e[0Ksection_stop:$((Get-Date -UFormat %%s)):prerequirements[collapsed=true]`r`e[0K0K)"

REM Define environment variables if not defined
IF "%SCILAB_JDK64%"=="" set SCILAB_JDK64=%JAVA_HOME%

cd scilab

REM patch version numbers
sed -i ^
 -e "s/SCI_VERSION_STRING .*/SCI_VERSION_STRING \"%SCI_VERSION_STRING%\"/" ^
 -e "s/SCI_VERSION_WIDE_STRING .*/SCI_VERSION_WIDE_STRING L\"%SCI_VERSION_STRING%\"/" ^
 -e "s/SCI_VERSION_REVISION .*/SCI_VERSION_REVISION \"%CI_COMMIT_SHA%\"/" ^
 -e "s/SCI_VERSION_TIMESTAMP .*/SCI_VERSION_TIMESTAMP %SCI_VERSION_TIMESTAMP%/" ^
 modules\core\includes\version.h.vc
if exist modules\core\includes\version.h sed -i ^
 -e "s/SCI_VERSION_STRING .*/SCI_VERSION_STRING \"%SCI_VERSION_STRING%\"/" ^
 -e "s/SCI_VERSION_WIDE_STRING .*/SCI_VERSION_WIDE_STRING L\"%SCI_VERSION_STRING%\"/" ^
 -e "s/SCI_VERSION_REVISION .*/SCI_VERSION_REVISION \"%CI_COMMIT_SHA%\"/" ^
 -e "s/SCI_VERSION_TIMESTAMP .*/SCI_VERSION_TIMESTAMP %SCI_VERSION_TIMESTAMP%/" ^
 modules\core\includes\version.h
echo SCIVERSION=%SCI_VERSION_STRING% >Version.incl

REM build with Visual Studio and Intel compilers
powershell -Command "Write-Host (`e[0Ksection_start:$((Get-Date -UFormat %%s)):build[collapsed=true]`r`e[0K0KBuild Scilab)"
devenv Scilab.sln /build "Release|x64" /project dumpexts > %LOG_PATH%\build_dumpexts_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_dumpexts_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
devenv Scilab.sln /build "Release|x64" > %LOG_PATH%\build_sln_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_sln_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
powershell -Command "Write-Host (`e[0Ksection_stop:$((Get-Date -UFormat %%s)):build[collapsed=true]`r`e[0K0K)"
powershell -Command "Write-Host (`e[0Ksection_start:$((Get-Date -UFormat %%s)):help[collapsed=true]`r`e[0K0KBuild Help)"
devenv Scilab.sln /build "Release|x64" /project buildhelp > %LOG_PATH%\build_help_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_help_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
devenv Scilab.sln /build "Release|x64" /project buildDoc > %LOG_PATH%\build_doc_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_doc_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
devenv Scilab.sln /build "Release|x64" /project buildjavadoc > %LOG_PATH%\build_javadoc_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_javadoc_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
powershell -Command "Write-Host (`e[0Ksection_stop:$((Get-Date -UFormat %%s)):help[collapsed=true]`r`e[0K0K)"

REM Package with Inno Setup 6
powershell -Command "Write-Host (`e[0Ksection_start:$((Get-Date -UFormat %%s)):installer[collapsed=true]`r`e[0K0KInstaller)"
if exist "Scilab.iss" del /f "Scilab.iss"
bin\WScilex-cli.exe -nb -f "tools\innosetup\Create_ISS.sce" > %LOG_PATH%\build_iss_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_iss_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
if not exist "Scilab.iss" goto end
set ISS_MR=0
if "%CI_PIPELINE_SOURCE%" == "merge_request_event" set ISS_MR=1
"C:\Program Files (x86)\Inno Setup 6\iscc.exe" Scilab.iss /DMR=%ISS_MR% >> %LOG_PATH%\build_iss_%CI_COMMIT_SHORT_SHA%.log
IF %ERRORLEVEL% NEQ 0 tail --lines=20 %LOG_PATH%\build_iss_%CI_COMMIT_SHORT_SHA%.log 1>&2 & goto end
powershell -Command "Write-Host (`e[0Ksection_stop:$((Get-Date -UFormat %%s)):build[collapsed=true]`r`e[0K0K)"

REM artifact and persistant files
move ".\Output\%SCI_VERSION_STRING%_%ARCH%.exe" "%ARTIFACT_PATH%\%SCI_VERSION_STRING%.bin.%ARCH%.exe"
IF %ERRORLEVEL% NEQ 0 goto end

set EXIT_STATUS=0

REM write here specific stuff to do before quit
:end

exit %EXIT_STATUS%