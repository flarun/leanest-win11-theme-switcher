@echo off
rem Build on Windows with MinGW-w64 (e.g. w64devkit or MSYS2 mingw64) on PATH.
setlocal
cd /d "%~dp0src"
for /f "usebackq delims=" %%v in ("..\\VERSION") do set "VER=%%v"
for /f "tokens=1,2,3 delims=." %%a in ("%VER%") do (
  set "VER_MAJOR=%%a"
  set "VER_MINOR=%%b"
  set "VER_PATCH=%%c"
)
> version.h echo #define VER_STR "%VER%"
>> version.h echo #define VER_FILEVERSION %VER_MAJOR%,%VER_MINOR%,%VER_PATCH%,0
>> version.h echo #define VER_PRODUCTVERSION %VER_MAJOR%,%VER_MINOR%,%VER_PATCH%,0
windres themetray.rc -O coff -o res.o || exit /b 1
gcc -Os -s -Wall -Wextra -nostdlib -ffreestanding -fno-ident -fno-asynchronous-unwind-tables ^
    -ffunction-sections -fdata-sections -mwindows -e start -Wl,--gc-sections ^
    themetray.c res.o -o ..\themetray.exe -lkernel32 -luser32 -ladvapi32 -lshell32 || exit /b 1
del res.o
del version.h
echo Built themetray.exe
