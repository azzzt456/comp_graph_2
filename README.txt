# OpenGL Assignment 2 – Interaction, Windows, Menus and 3D Transformations

This repository contains the source code for **Assignment 2** in OpenGL using **FreeGLUT**.  
The project is divided into two parts:

- **Part 1**: Interaction, Windows, Menus, and Animation (2D graphics).
- **Part 2**: 3D Cube with interactive transformations (3D graphics).

---

## ?? Part 1 – Interaction, Windows, Menus and Animation

### Features
- **Double buffering** for smooth rendering (`GLUT_DOUBLE`).
- **Main window** with rotating black & white squares.
- **Subwindow** containing an ellipse with a customizable background color.
- **Separate Window (Window 2)** with a circle and a triangle (same color).
- **Menus**:
  - Main window menu: Stop/Start animation, change square colors.
  - Subwindow menu: Change background color.
- **Keyboard controls** (Window 2):
  - `r` ? red, `g` ? green, `b` ? blue,  
    `y` ? yellow, `o` ? orange, `p` ? purple, `w` ? white.
- **Animations**:
  - Squares rotate continuously (opposite directions).
  - Triangle rotates clockwise.
  - Circle “breathes” (scales in/out).
- **Extra credit**: Left-click inside the main window spawns animated “breathing” circles with random colors.

### Main Functions
- `displayMain()` ? draws rotating layered squares and extra circles.
- `displaySub()` ? draws an ellipse, with background color controlled by subwindow menu.
- `displayWin2()` ? draws a circle and triangle, color controlled by keyboard.
- `idleFunc()` ? updates angles and breathing phase (animation).
- `mainMenuHandler()` / `subBgMenuHandler()` ? process menu input.
- `keyboardWin2()` ? processes keyboard input for Window 2.
- `mouseMain()` ? spawns random circles at click position.

---

## ?? Part 2 – 3D Cube Transformations

### Features
- Displays a **3D cube** with per-vertex colors (gradient effect).
- **Depth test** enabled (`glEnable(GL_DEPTH_TEST)`).
- **Right-click menu** to switch transformation mode:
  - Scale
  - Rotate
  - Translate
- **Keyboard controls**:
  - `X/x`, `Y/y`, `Z/z` ? increase/decrease transformation along axis (depending on mode).
  - `+` / `-` ? adjust delta (step size).
  - `r` ? reset all transformations.
- **Transformation order**: Scale ? Rotate ? Translate.

### Main Functions
- `drawGradientCube()` ? defines vertices, colors, and faces of cube.
- `display()` ? applies transformations and renders the cube.
- `reshape()` ? handles resizing and sets projection with `glOrtho`.
- `keyboard()` ? applies transformations based on active mode and key pressed.
- `menuHandler()` ? switches between Scale, Rotate, Translate modes.
- `printCurrentValues()` ? outputs current transformation state to console.

---

## ??? Compilation and Running

### Windows (Visual Studio or MinGW)
Make sure **FreeGLUT** and **OpenGL** are installed.  
Compile with:
```bash
g++ part1.cpp -o part1.exe -lfreeglut -lopengl32 -lglu32
g++ part2.cpp -o part2.exe -lfreeglut -lopengl32 -lglu32
