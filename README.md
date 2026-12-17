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
- C++17-compatible compiler (MinGW or TDM-GCC)
- Allegro 5
- GNU Make (mingw32-make)

The project was developed and tested on Windows
using TDM-GCC and Allegro 5.

## 3. Installation and Build Instructions(Windows)

Make sure that `g++` and `mingw32-make` are available
in your system PATH and that Allegro 5 is properly
installed.

Open a terminal in the project root directory and run:

```powershell
mingw32-make release CFLAGS=-shared-libgcc
```

If the compiler is not available in PATH, specify
its installation path manually:

```powershell
mingw32-make release CC="PATH_TO_G++" CFLAGS=-shared-libgcc
```

Replace `PATH_TO_G++` with the actual path to your
g++.exe.

After compilation, run:

```powershell
.\game.exe
```


### Important Notes

- Run the executable from the project root directory.
- Do not move the executable away from the `assets`
  folder, as the game uses relative asset paths.
- The compiler and Allegro library must use compatible
  architectures and toolchains.
- The Windows build was tested using TDM-GCC.


## 4. Game Controls

| Control | Action |
|---------|--------|
| Up Arrow | Jump |
| Down Arrow | Slide |
| Esc | Pause the game |
| Mouse | Interact with menus and item controls |

