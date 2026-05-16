set argumentCount=0
for %%x in (%*) do Set /A argumentCount+=1
if not "%argumentCount%"=="4" pause 0
if "%1"=="" pause 0
if "%2"=="" pause 0
if not exist %1 pause 0
files\val.exe --testset "%~3" --group "%~4" < %1
if errorlevel 1 pause 0
files\runexe.exe --interactor="-no-idleness-check -t 100s files\interactive_lib.exe %1 output_first.txt" "solutions\ey_larger_s.exe"
if errorlevel 1 pause 0
files\runexe.exe --interactor="-no-idleness-check -t 100s files\interactive_lib.exe output_first.txt output.txt" "solutions\ey_larger_s.exe"
if errorlevel 1 pause 0
if not exist output.txt pause 0
del output_first.txt
move output.txt %2
check.exe %1 %2 %2
:start
set error=1
if %errorlevel% equ 0 set error=0
if %errorlevel% equ 7 set error=0
if %error% equ 1 pause 0
:end
