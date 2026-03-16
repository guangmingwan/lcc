@ECHO OFF
REM setlocal enabledelayedexpansion
REM For Lava Compile by Snoopy
REM Ver 1.1

set bin=
if exist "%bin%\lc.exe" goto CONFIG_VARS

REM WIN10
for /f "tokens=3,*delims= " %%i in ('reg QUERY HKCR\lavfile\shell\open\command 2^>nul') do (
	set bin=%%~dpi
)
if "%bin%"=="" goto ERROR_EXT
if exist "%bin%\lc.exe" goto CONFIG_VARS

REM WIN_XP
for /f "tokens=3,*delims=	." %%i in ('reg QUERY HKCR\lavfile\shell\open\command 2^>nul') do (
	set bin=%%~dpi
)
if "%bin%"=="" goto ERROR_EXT
if exist "%bin%\lc.exe" goto CONFIG_VARS

:ERROR_DIR
echo 未找到"%bin%\lc.exe", 请人工修改"Lava-编译.bat"文件中set bin=(lc.exe所在路径)
goto ERROR

:ERROR_EXT
echo 请先运行"关联lav文件 - 右键管理员运行.bat"
goto ERROR

:CONFIG_VARS
set file=%1
if '%file%'=='' goto FIND_MAIN
for /f "delims=" %%i in ("%file%") do (
	set fp=%%~dpi
	set fn=%%~ni
	set fe=%%~xi
)
if "%fp%%fn%%fe%"=="" goto FIND_MAIN
chdir /d "%fp%"
set file=%fp%%fn%%fe%
if "%fe%"==".h" goto FIND_MAIN_IN_FP
if exist "%fp%%fn%%fe%" goto CHECK_START
echo 源文件不存在!
goto ERROR

:FIND_MAIN
set fp=%~dp0
chdir /d "%fp%"

:FIND_MAIN_IN_FP
set fe=.c
for /f "tokens=* delims= " %%i in ('findstr /m /c:" main(" /c:"	main(" *.c 2^>nul') do (
	set fn=%%~ni
)
if exist "%fn%.c" goto FOUND_MAIN
set fe=.txt
for /f "tokens=* delims= " %%i in ('findstr /m /c:" main(" /c:"	main(" *.txt 2^>nul') do (
	set fn=%%~ni
)
if exist "%fn%.txt" goto FOUND_MAIN
echo 未发现main函数所在文件(*.c,*.txt)
goto ERROR

:FOUND_MAIN
echo 开始编译: "%fn%%fe%"

:CHECK_START
SET ne=.lav
set fo=%fe%
if exist "%fn%%ne%"	del "%fn%%ne%"
if exist ~error.txt	del ~error.txt

set main=
for /f "delims= " %%i in ('findstr /m /c:" main(" /c:"	main(" "%fn%%fe%" 2^>nul') do (
	set main=%%~ni
)
if not "%main%"==""	goto COMPILE_CHECK
echo "%fn%%fe%"中未发现main函数!
goto ERROR

:COMPILE_CHECK
REM 存在lee原版编译器lc_lee.exe时优先使用
if exist "%bin%\lc_lee.exe" goto COMPILE_LC_LEE
REM 注释掉下一行使用cpp.exe预处理, 否则使用lc.exe自带预处理(lc.exe已经内置调用cpp.exe)不需要注释, 否则会重复调用cpp.exe
goto COMPILE_LC
	
REM file预处理成file.out
if not exist "%bin%\cpp.exe"	goto COMPILE
set fo=.out
"%bin%\cpp.exe" "%fn%%fe%"	-o "%fn%.out" -I %bin%\..\include -i %bin%\..\include\lava1.h	>~error.txt
goto COMPILE_LC

:COMPILE_LC_LEE
"%bin%\lc_lee.exe"	"%fn%%fo%"	-o "%fn%%ne%"	>>~error.txt
goto COMPILE_LC_CHECK

:COMPILE
rem set fo=.out
rem "%bin%\cpre.exe" "%fn%%fe%"	-o "%fn%.out" -I %bin%\..\include -i %bin%\..\include\lava1.h	>~error.txt

:COMPILE_LC
"%bin%\lc.exe"	"%fn%%fo%"	-o "%fn%%ne%"	>>~error.txt
:COMPILE_LC_CHECK
findstr ":" ~error.txt
if exist "%fn%%ne%"	goto SUCC

:FAIL
echo 编译失败!!
goto ERROR

:SUCC
echo 编译成功!! 生成 "%fn%%ne%"
"%bin%\lvm.exe" /E%fp%%fn%%ne%

REM 注释掉下一句可复制lav文件到LAVA目录
goto END
if not exist "%bin%\LAVA"	md "%bin%\LAVA"
copy /b "%fn%%ne%"	"%bin%\LAVA"
goto END

:ERROR
if "%file%"=="" pause

:END
if exist "%fn%.out"	del "%fn%.out"
if exist ~error.txt	del ~error.txt
rem "%bin%\cpp.exe" "%fn%%fe%"	-o "%fn%.out" -I %bin%\..\include -i %bin%\..\include\lava1.h	>~error.txt
