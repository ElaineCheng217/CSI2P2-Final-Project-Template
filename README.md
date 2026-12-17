# Pandash

Introduction to Programming II — Final Project

## 1. Game Introduction

Pandash is a 2D side-scrolling delivery game developed
in C++ using the Allegro 5 library.

Players control a panda riding a scooter through city
streets. The objective is to complete the delivery
before running out of fuel while avoiding obstacles,
collecting items, and overcoming special events.

## 2. System Requirements

- Operating System: Windows
- C++17-compatible compiler (the provided MinGW or TDM-GCC)
- Allegro 5 (the provided `allegro` folder)
- GNU Make (`mingw32-make` or `make`)

The project was developed and tested on Windows
using the provided MinGW, TDM-GCC and Allegro 5.

## 3. Installation and Build Instructions (Windows)

### Folder Layout

The makefile looks for the compiler and Allegro in the
folders next to the project. Put the provided `MinGW`
and `allegro` folders beside the project folder:

```
MinGW/
allegro/
CSI2P2-Final-Project-Template/   <- this project
```

With this layout, no other installation is needed.

### Build

Open a terminal in the project root directory and run:

```powershell
mingw32-make release CFLAGS=-shared-libgcc
```

If `mingw32-make` is not recognized, use `make` instead
(it is the same program with a different name):

```powershell
make release CFLAGS=-shared-libgcc
```
If neither `mingw32-make` nor `make` is recognized, temporarily add the
provided MinGW to your PATH. Run this in PowerShell from the project root
directory (it only affects the current PowerShell session):

```powershell
$env:Path = "$(Resolve-Path '..\MinGW\bin');$env:Path"
mingw32-make release CFLAGS=-shared-libgcc
```

### Using Your Own Compiler (e.g. TDM-GCC)

If you use a compiler installed elsewhere, specify the
path to its `g++.exe`:

```powershell
mingw32-make release CC="PATH_TO_G++" CFLAGS=-shared-libgcc
```

Replace `PATH_TO_G++` with the actual path to your
g++.exe, for example `C:\TDM-GCC-64\bin\g++.exe`.
The `allegro` folder still needs to be next to the
project folder.

### Runtime Dependencies (DLLs)

The required runtime DLLs are already included in the project root directory:

- `allegro_monolith-5.2.dll` 
- `allegro_monolith-debug-5.2.dll` 
- `libgcc_s_seh-1.dll`
- `libstdc++-6.dll`
- `libwinpthread-1.dll`

The Makefile does not copy these DLLs during compilation, but since they are
already in the repository, no extra installation or manual copying is needed.
Keep them in the same directory as `game.exe`. If running `game.exe` fails
with a "missing .dll" error, check that these files are still in the project
root.

### Run

After compilation, run:

```powershell
.\game.exe
```


### Important Notes

- Run the executable from the project root directory.
- Do not move the executable away from the `assets`
  folder or the `.dll` files, as the game uses relative
  asset paths and needs the DLLs to start.
- The compiler and Allegro library must use compatible
  architectures and toolchains (64-bit).
- `release` builds the final version. Running `make`
  without `release` builds a debug version, which plays
  the same but prints debug messages in the terminal.


## 4. Game Controls

| Control | Action |
|---------|--------|
| Up Arrow | Jump |
| Down Arrow | Slide |
| Esc / `II` button (top right) | Pause the game |
| Mouse | Interact with menus and item controls |
