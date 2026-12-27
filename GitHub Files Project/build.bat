@echo off
rem Compiles the matrix program and the test main of every member.
cd /d "%~dp0"

g++ --version >nul 2>nul
if errorlevel 1 (
    echo g++ was not found. Install MinGW-w64 and open a new terminal.
    exit /b 1
)

set FLAGS=-std=c++11 -Wall -Wextra -O2 -static
set PARTS=src\Matrix.cpp src\Operations.cpp src\LinearAlgebra.cpp src\Parser.cpp src\Formatter.cpp src\InputReader.cpp

echo Compiling matrix.exe
g++ %FLAGS% -o matrix.exe src\main.cpp %PARTS%
if errorlevel 1 goto failed

echo Compiling test_operations.exe  (Rzan)
g++ %FLAGS% -o test_operations.exe "member tests\test_operations.cpp" %PARTS%
if errorlevel 1 goto failed

echo Compiling test_linear.exe      (Mohamed)
g++ %FLAGS% -o test_linear.exe "member tests\test_linear.cpp" %PARTS%
if errorlevel 1 goto failed

echo Compiling test_parser.exe      (Martin)
g++ %FLAGS% -o test_parser.exe "member tests\test_parser.cpp" %PARTS%
if errorlevel 1 goto failed

echo Compiling test_format.exe      (Roger)
g++ %FLAGS% -o test_format.exe "member tests\test_format.cpp" %PARTS%
if errorlevel 1 goto failed

echo BUILD OK
exit /b 0

:failed
echo BUILD FAILED
exit /b 1
