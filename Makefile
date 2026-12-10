# Cross-compile from Linux/macOS/WSL/MSYS2:  make
# Override for ARM64: make CC=aarch64-w64-mingw32-gcc WINDRES=aarch64-w64-mingw32-windres
CC      = x86_64-w64-mingw32-gcc
WINDRES = x86_64-w64-mingw32-windres
CFLAGS  = -Os -s -Wall -Wextra -nostdlib -ffreestanding -fno-ident \
          -fno-asynchronous-unwind-tables -ffunction-sections -fdata-sections
LDFLAGS = -mwindows -e start -Wl,--gc-sections
LIBS    = -lkernel32 -luser32 -ladvapi32 -lshell32

all: themetray.exe

themetray.exe: src/themetray.c src/res.o src/version.h
	$(CC) $(CFLAGS) $(LDFLAGS) src/themetray.c src/res.o -o $@ $(LIBS)
	@ls -l $@

src/version.h: VERSION
	@set -e; v=$$(tr -d '\r\n' < VERSION); major=$$(echo $$v | cut -d. -f1); minor=$$(echo $$v | cut -d. -f2); patch=$$(echo $$v | cut -d. -f3); \
	printf '#define VER_STR "%s"\n#define VER_FILEVERSION %s,%s,%s,0\n#define VER_PRODUCTVERSION %s,%s,%s,0\n' "$$v" "$$major" "$$minor" "$$patch" "$$major" "$$minor" "$$patch" > src/version.h

src/res.o: src/themetray.rc assets/sun.ico assets/moon.ico src/version.h
	cd src && $(WINDRES) themetray.rc -O coff -o res.o

clean:
	rm -f themetray.exe src/res.o src/version.h
