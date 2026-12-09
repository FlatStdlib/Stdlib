<div align="center">
	<h1>Flat Stdlib</h1>
	<p>The official minimal C backend alternative to GLIBC</p>

● [Start-up](/README.md)
| [Introduction](docs/intro.md)
| [Quick Doc](/quick_doc.md)
| [Libraries](docs/libraries.md)
| [Todo](docs/todo.md)
</div>

# Some Info

Update as of 9-5-26

- The navigation bar above is currently not working!
- The project is on slow maintenance for the time being.
- This project is specifically for/used-on linux, Support for windows has started with limited features and continue to be worked on.
- v2 is already in the works so development here has slowed down!


### Supported OS(s)

- Debian / Ubuntu
- Windows [NEW / Limited-FSL]

### Supported Architecture

- x86 Intel / AMD(Untested)
- x86_64 Intel / AMD(Untested)
- RISC-V (Still in development)

Note: The only confirmed working architecture is x86 and x86_64. Mainly on intel CPU!

### Supported Compilers

- GCC
- TCC
- CLANG
- MSVC ``(cl)``

You can install with different compilers by doing

```bash
sudo make COMPILER=<compiler>
```

# Install

Head Over to ``builds/`` directory and look for your architecture version!

Example
```bash
wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/libfsl.a
mv libfsl.a /usr/lib/
```

# Install and Build from Source

This installation is still being developed

File: ``setup.bat``

Language: Polyglot - Bash / Batch
```
# Linux Use: 

[BASH] $ bash ./setup.bat

# Windows Use: 

[CMD] $ .\setup.bat
[POWERSHELL] $ cmd /c .\setup.bat
```

### Linux Install

Run the following commands to install the library!
```bash
sudo apt install git make -y
git clone https://github.com/FlatStdlib/Stdlib.git	# FSL-Stdlib
git clone https://github.com/FlatStdlib/fsl.git 	# FSL-GCC Toolchain
cd Stdlib

# Sets global lib, loader and compiler!
# 64 Bit Compilation
sudo make 

# 32 Bit Compilation
sudo make DEBUG="-ggdb -m32 -fomit-frame-pointer -fno-stack-protector" LDFLAGS="-m elf_i386"
```

### File Structure Information
```
| - Stdlib              ; Stdlib
|
| - headers
    | - fsl.h           ; Start of the Stdlib
    | - fsl_gcc.h
    | - asm.h           ; Syscall chaining to match names to each architecture for target
    | - architectures   ; Syscall Based Single-header libs
| - src
    | - asm             ; Some ASM Wrappers
    | - c               ; Basic C Internals and Stdlib
        | - stdlib      ; Type(s) and Functionalities
        | - os          ; OS Internals
| - tests               ; Tests to run. Indicating Good for Production Use On the target host

```

### Standard Use

```c
#include <fsl.h>

int entry() {
	println("Hello World");
	return 0;
}
```

# Compile w/ FSL

### Linux Linker
```c
Usage: fsl <c_file> <opt> <output>
Use --help for help or more arguments
```

# Contribution

<p>Want to help out with the FSL? You can start by downloading this stdlib and the FSL-GCC toolchain compiler @ https://github.com/FlatStdlib/fsl<p>

Check out the TODO list for a set of task from important to least important.

# Community 

<p>We have a discord server for the public FSL community</p>
<p>Join here for any questions or help with anything FSL <a href="https://discord.gg/XCKaU3UTDX">Click Here to Join</a></p>

