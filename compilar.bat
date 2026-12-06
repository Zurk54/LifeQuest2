@echo off
setlocal
pushd "%~dp0"
set "FUENTES=main.c listas.c pilas_colas.c mundo.c misiones.c progreso.c"
set "OPCIONES=-std=c11 -O2 -Wall -Wextra -Wpedantic"
where gcc >nul 2>nul && goto gcc
where clang >nul 2>nul && goto clang
where zig >nul 2>nul && goto zig
if exist "C:\MinGW\bin\gcc.exe" goto mingw
echo No se encontro GCC, Clang o Zig. Para jugar, abre LifeQuest.exe.
set "RESULTADO=1"
goto salida
:mingw
set "PATH=C:\MinGW\bin;%PATH%"
:gcc
echo Compilando LifeQuest con GCC...
gcc %OPCIONES% -D__USE_MINGW_ANSI_STDIO=1 %FUENTES% -o LifeQuest.exe
goto fin
:clang
clang %OPCIONES% %FUENTES% -o LifeQuest.exe
goto fin
:zig
zig cc %OPCIONES% %FUENTES% -o LifeQuest.exe
:fin
set "RESULTADO=%ERRORLEVEL%"
if "%RESULTADO%"=="0" echo Compilacion correcta. Abre LifeQuest.exe para jugar.
if not "%RESULTADO%"=="0" echo La compilacion fallo. Revisa el mensaje de arriba.
:salida
popd
if /i not "%~1"=="/sin-pausa" pause
exit /b %RESULTADO%
