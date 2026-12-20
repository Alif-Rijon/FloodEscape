# Flood Escape: Last Rooftop

2D survival platformer in C++ with OpenGL (FreeGLUT) - Computer Graphics group project.

| Member | Files |
|---|---|
| MD Rijon Sikder (Leader) | include/common.h, src/main.cpp, algorithms.cpp, screens.cpp, effects.cpp, highscore.cpp, player.cpp |
| Faisal Ahmed Sany | src/input.cpp, physics.cpp, camera.cpp, hud.cpp, powerups.cpp |
| Munni Akter | src/environment.cpp |
| Jannatun Nayma Mim | src/levels.cpp, objects.cpp |

See docs/Group_Work_Guide.pdf for the full plan.

## Build

Code::Blocks: add all files of `src/` and `include/`, add `include` to the compiler search directories, and link `freeglut`, `opengl32`, `glu32`.

Command line: `g++ -Iinclude src/*.cpp -o FloodEscape.exe -lfreeglut -lopengl32 -lglu32`
