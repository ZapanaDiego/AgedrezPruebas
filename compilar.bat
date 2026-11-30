@echo off
REM ============================================================
REM  Genera AjedrezPrueba.exe (un solo archivo, sin instalar nada
REM  en el equipo donde se use).
REM  Requiere g++ de MinGW-w64 (ej. MSYS2 o w64devkit) SOLO en la
REM  PC donde se compila.
REM ============================================================
setlocal enabledelayedexpansion
set FUENTES=
for %%f in (codigos\*.cpp) do set FUENTES=!FUENTES! %%f

g++ !FUENTES! -o AjedrezPrueba.exe -std=c++11 -O2 -static -static-libgcc -static-libstdc++ -mwindows -lgdi32
if errorlevel 1 (
    echo.
    echo Hubo un error al compilar.
    pause
    exit /b 1
)
echo.
echo Listo: AjedrezPrueba.exe creado.
pause
