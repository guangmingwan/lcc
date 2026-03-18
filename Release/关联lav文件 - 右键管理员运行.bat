@echo off

set EXT=lav
set EXE=bin\LVM.exe
set ARG=/E%%1

set INSTALL_DIR=%~dp0

reg ADD HKCR\.%EXT% /f>nul
if not %errorlevel%==0 goto ERROR1
reg ADD HKCR\.%EXT% /f /ve /t REG_SZ /d %EXT%file>nul
reg ADD HKCR\%EXT%file /f>nul
reg ADD HKCR\%EXT%file\DefaultIcon /f>nul
reg ADD HKCR\%EXT%file\DefaultIcon /f /ve /t REG_EXPAND_SZ /d "%INSTALL_DIR%%EXE%,0">nul
reg ADD HKCR\%EXT%file\shell /f>nul
reg ADD HKCR\%EXT%file\shell\open /f>nul
reg ADD HKCR\%EXT%file\shell\open\command /f>nul
reg ADD HKCR\%EXT%file\shell\open\command /f /ve /t REG_SZ /d "%INSTALL_DIR%%EXE% /E%%1">nul


for /f "tokens=3,*delims= " %%i in ('reg QUERY HKCR\%EXT%file\shell\open\command') do (
	set bin=%%i
)
if "%bin%"=="" goto ERROR_EXT
if exist "%bin%" goto SUCC

for /f "tokens=3,*delims=	." %%i in ('reg QUERY HKCR\%EXT%file\shell\open\command') do (
	set bin=%%i.exe
)
if "%bin%"=="" goto ERROR_EXT
if exist "%bin%" goto SUCC

:FAIL
echo "%bin%"不存在!
goto END

:SUCC
echo .%EXT%文件已关联到"%bin%"
goto END

:ERROR1
echo 请以管理员权限运行此批处理文件!
goto END

:ERROR_EXT
echo .%EXT%文件关联失败!

:END

@echo off

set EXT=pac
set EXE=bin\LVM.exe
set ARG=/E%%1

set INSTALL_DIR=%~dp0

reg ADD HKCR\.%EXT% /f>nul
if not %errorlevel%==0 goto ERROR1_2
reg ADD HKCR\.%EXT% /f /ve /t REG_SZ /d %EXT%file>nul
reg ADD HKCR\%EXT%file /f>nul
reg ADD HKCR\%EXT%file\DefaultIcon /f>nul
reg ADD HKCR\%EXT%file\DefaultIcon /f /ve /t REG_EXPAND_SZ /d "%INSTALL_DIR%%EXE%,0">nul
reg ADD HKCR\%EXT%file\shell /f>nul
reg ADD HKCR\%EXT%file\shell\open /f>nul
reg ADD HKCR\%EXT%file\shell\open\command /f>nul
reg ADD HKCR\%EXT%file\shell\open\command /f /ve /t REG_SZ /d "%INSTALL_DIR%%EXE% /E%%1">nul


for /f "tokens=3,*delims= " %%i in ('reg QUERY HKCR\%EXT%file\shell\open\command') do (
	set bin=%%i
)
if "%bin%"=="" goto ERROR_EXT_2
if exist "%bin%" goto SUCC_2

for /f "tokens=3,*delims=	." %%i in ('reg QUERY HKCR\%EXT%file\shell\open\command') do (
	set bin=%%i.exe
)
if "%bin%"=="" goto ERROR_EXT_2
if exist "%bin%" goto SUCC_2

:FAIL_2
echo "%bin%"不存在!
goto END_2

:SUCC_2
echo .%EXT%文件已关联到"%bin%"
goto END_2

:ERROR1_2
echo 请以管理员权限运行此批处理文件!
goto END_2

:ERROR_EXT_2
echo .%EXT%文件关联失败!

:END_2
if "%AUTO%"==""	pause

