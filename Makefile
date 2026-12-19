# 32BIT : -m32 -fno-stack-protector -fomit-frame-pointer
###
#
#       Flat Stdlib
#
###

# Default Compiler
COMPILER = gcc

# Filename(s)
FGCC = fsl						# FSL-GCC COMPILER
FGCC_OBJ = fsl_gcc.o   			# FSL-GCC COMPILER
FGCC_SYSTEM_PATH = /bin/fsl		# FSL-GCC COMPILER
LIB = libfsl.a					# FSL
OBJ = fsl.o						# FSL

# Path(s)
BUILD = build
SYSTEM_LIB_DIR = /usr/lib
SYSTEM_HDR_DIR = /usr/include
OBJ_PATH = $(BUILD)

# Compilation flags and files
FLAGS = -c -nostdlib -nostdinc -ffreestanding -static ${DEBUG}
LDFLAGS = --gc-sections
AR_APP = ar
LINKER = ld
FGCC_FLAGS = -c -nostdlib -ffunction-sections -fdata-sections ${DEBUG}
FILES = src/c/*.c src/c/libs/*.c src/c/stdlib/*.c 		# OLD
# FILES = $(shell find src/c src/c/os src/c/stdlib -name '*.c' ! -iname '*win*')
GCCFLAGS = "\#"

# Variables Used For Arguments
# CFLAGS
# LDFLAGS
# DEBUG
# COMPILER

.PHONY: all

# Default Installer
all: setup compile cloader move clean compile_asm # test_run

edit:
	nano -m *.md Makefile *.py **/*.h **/*.c src/asm/*.asm src/c/*.c src/c/stdlib/*.c

#
# Lib and loader, FSL Gcc and headers
#
SOURCE:
	wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/libfsl.a
	wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/loader.o
	mv libfsl.a /usr/lib/
	mv loader.o /usr/lib/

	wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/fsl-gcc
	mv fsl-gcc /bin/fsl

	wget https://github.com/FlatStdlib/Stdlib/blob/main/headers/fsl.h
	wget https://github.com/FlatStdlib/Stdlib/blob/main/headers/asm.h
	mv fsl.h /usr/include
	mv asm.h /usr/include

	mkdir -p /usr/include/architectures
	wget https://github.com/FlatStdlib/Stdlib/blob/main/headers/architectures/x86_64.h
	mv x86_64.h /usr/include/architectures

setup:
	mkdir -p $(BUILD)

# Count Source Code Lines
count:
	wc -l \
	src/c/*.c \
	src/c/libs/*.c \
	src/c/stdlib/*.c \
	headers/*.h \
	headers/architectures/*.h \
	tests/linux/*.c \
	tests/windows/*.c \
	src/asm/*.asm

#
# Compile ASM libs
#
compile_asm:
	nasm -f elf32 src/asm/x86.asm -o $(BUILD)/x86.o
	nasm -f elf64 src/asm/x86_64.asm -o $(BUILD)/x86_64.o

#
# Compile clib+
# Merge clib+ built-in lib for the compiler and another for external use with other compilers
#

compile:
	$(COMPILER) $(FLAGS) $(FILES)
	rm -rf $(BUILD)/$(LIB)
	rm -rf $(BUILD)/$(OBJ)
	$(AR_APP) rcs $(BUILD)/$(LIB) *.o
	$(AR_APP) rcs $(BUILD)/$(OBJ) *.o

#
# Compile linker and loader for FSL
#
cloader:
	$(COMPILER) ${FGCC_FLAGS} ../fsl/loader.c -o $(BUILD)/loader.o
	$(COMPILER) ${FGCC_FLAGS} ../fsl/fsl.c -o $(FGCC_OBJ)
	$(LINKER) ${LDFLAGS} -o $(FGCC) $(FGCC_OBJ) $(BUILD)/loader.o $(BUILD)/$(LIB)
# 	$(LINKER) --gc-sections -o $(FGCC) fsl_gcc.o build/loader.o build/libfsl.a \
# 		$(shell $(COMPILER) -print-libgcc-file-name)


#
# Set system libs, headers and fsl-gcc executable
#
move:
	cp -r headers/* $(SYSTEM_HDR_DIR)
	cp $(BUILD)/$(LIB) $(SYSTEM_LIB_DIR)
	cp $(BUILD)/loader.o $(SYSTEM_LIB_DIR)
	cp $(FGCC) $(FGCC_SYSTEM_PATH) 
	chmod +x $(FGCC_SYSTEM_PATH)

#
# Delete obj file(s)
#
clean:
	rm -rf *.o
	rm $(FGCC)
	rm -rf null

#
# Test all test files in 'tests/'
#
test_run:
	fsl tests/linux/heap.c -o heap --debug && ./heap
	fsl tests/linux/file.c -o file && ./file
# 	fsl tests/linux/thread.c -o thread && ./thread
	fsl tests/linux/map.c -o map && ./map
# 	fsl tests/linux/array.c -o array && ./array
	fsl tests/linux/c_stdlib_fsl_support.c -o cstdlib_fsl --debug && ./cstdlib_fsl
	gcc tests/linux/c_stdlib_fsl_support.c -o cstdlib_fsl -lfsl && ./cstdlib_fsl
	fsl tests/linux/change_heap.c -o change_heap && ./change_heap
	rm -rf heap file thread map array cstdlib_fsl change_heap
