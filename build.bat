
@echo off

echo Assembling MASM...
ml64 /c /Fo marks.obj marks.asm

if errorlevel 1 goto error

echo Compiling and linking C...
cl /nologo main.c marks.obj /Fe:StudentManagement.exe

if errorlevel 1 goto error

echo.
echo Build successful!
StudentManagement.exe
goto end

:error
echo Build failed!

:end
pause
