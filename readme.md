# Pixel Art Gallery

## Project Description
A GUI-based Pixel Art Gallery Card developed in C++ using Raylib 6.0 for the Programming Fundamentals assignment.

The application displays an original Retro Gaming Controller artwork using a 24×24 two-dimensional integer array, a nine-colour palette, dynamically calculated pixel counts, artwork statistics, and student information.

## Student Information
- **Name:** Tayaba Mahmood
- **Registration Number:** 230201122
- **Section:** CS7 A
- **Course:** Programming Fundamentals

## Technologies Used
- C++
- Raylib 6.0
- GCC / MinGW-w64
- Visual Studio Code

## Features
- Original 24×24 pixel artwork.
- Nine distinct colours, including background.
- Nested-loop-based pixel rendering.
- Switch-based colour mapping.
- Dynamic colour counting using the 2D array.
- Colour legend and artwork statistics.
- Five-section GUI card layout.

## Project Files
- `main.cpp` – C++ source code.
- `PF-GUI-230201122-CS7A.exe` – Compiled Windows executable.
- `output.png` – Screenshot of the running application.

## Build Command
Compile using GCC and the Raylib 6.0 library:

```powershell
& "C:\w64devkit\bin\g++.exe" main.cpp -o PF-GUI-230201122-CS7A.exe -I ".\raylib-6.0_win64_mingw-w64\include" -L ".\raylib-6.0_win64_mingw-w64\lib" -lraylib -lopengl32 -lgdi32 -lwinmm
```

## Run Command

```powershell
.\PF-GUI-230201122-CS7A.exe
```

## Assignment
Programming Fundamentals – Pixel Art Gallery Card GUI Assignment.