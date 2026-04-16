# Computer Graphics Assignments

This repository contains three offline computer graphics assignments and their corresponding solution code:

- `openGL/`: introductory OpenGL programs
- `Rasterization/`: a software graphics pipeline with transformation stages and Z-buffer rasterization
- `Ray-Tracing/`: an interactive ray tracer with recursive reflection, lighting, and textured floor rendering

Each top-level folder includes the original assignment specification PDF and a working solution implementation.

<!-- ## Repository Structure

```text
Computer graphics/
|-- openGL/
|   |-- offline-01.pdf
|   `-- openGL/
|       |-- bouncingBall.cpp
|       |-- clock.cpp
|       |-- quickFix.sh
|       `-- run.sh
|-- Rasterization/
|   |-- Offline-2-Specifications.pdf
|   `-- offline-2-solve/
|       |-- main.cpp
|       |-- math.cpp
|       |-- modeling_stage.cpp
|       |-- view_stage.cpp
|       |-- projection_stage.cpp
|       |-- rasterization_stage.cpp
|       |-- transform_stack.cpp
|       |-- scene.txt
|       |-- config.txt
|       |-- stage1.txt
|       |-- stage2.txt
|       |-- stage3.txt
|       |-- z_buffer.txt
|       |-- out.bmp
|       `-- run.sh
`-- Ray-Tracing/
    |-- Ray-tracing-spec.pdf
    `-- 2005078/
        |-- 2005078_Main.cpp
        |-- 2005078_Classes.h
        |-- bitmap_image.hpp
        |-- stb_image.h
        |-- scene.txt
        |-- texture1.bmp
        |-- texture2.bmp
        |-- output.o
        `-- run.sh
``` -->

## Requirements

The codebase is C++-based and primarily targets a Linux/OpenGL/GLUT environment.

Typical dependencies:

- `g++`
- OpenGL
- GLUT / FreeGLUT
- GLU

Example Ubuntu/Debian package set:

```bash
sudo apt install g++ freeglut3-dev libglu1-mesa-dev mesa-common-dev
```

On Windows, the projects can also be built with MinGW or another GCC-based toolchain, provided GLUT/OpenGL headers and libraries are available.

## Assignment 1: OpenGL

Location:

- `openGL/offline-01.pdf`
- `openGL/openGL/`

This folder contains two standalone OpenGL practice programs.

### 1. Analog Clock

File:

- `openGL/openGL/clock.cpp`

What it does:

- Draws a circular analog clock face
- Renders hour and minute markers
- Updates hour, minute, and second hands in real time
- Uses high-resolution system time so the second hand moves smoothly
- Applies a UTC+6 adjustment, so the displayed time is aligned with Bangladesh time

Implementation notes:

- The clock face is drawn using line loops
- Tick marks are rendered with different lengths and widths for hour vs. minute marks
- The display is refreshed repeatedly via a GLUT timer callback
- The viewport is kept square during resize

### 2. Bouncing Ball in a Box

File:

- `openGL/openGL/bouncingBall.cpp`

What it does:

- Simulates a ball launched inside a 3D box
- Applies gravity and bouncing physics
- Uses restitution to model energy loss after collision
- Draws a checkered floor and box walls
- Supports camera translation and rotation controls
- Can show or hide a launch/velocity arrow

Observed features from the implementation:

- Randomized initial ball position and launch direction
- Adjustable initial speed before simulation starts
- Reset support
- Keyboard and special-key camera controls
- Perspective 3D view using OpenGL fixed-function transforms

### Build and Run

From `openGL/openGL/`:

```bash
g++ clock.cpp -o clock.out -lGL -lGLU -lglut
./clock.out
```

```bash
g++ bouncingBall.cpp -o practice.out -lGL -lGLU -lglut
./practice.out
```

Included script:

- `run.sh` builds `bouncingBall.cpp`

### Bouncing Ball Controls

The exact key mapping comes from the implementation:

- Arrow keys: move camera on `x/z`
- `Page Up` / `Page Down`: move camera vertically
- `1`, `2`: adjust yaw
- `3`, `4`: adjust pitch
- `5`, `6`: adjust roll
- `w`, `s`: move camera in depth
- `c`: reset camera to a preset view
- `Space`: start/pause simulation and print camera state to console
- `r`: reset ball and stop simulation
- `+` / `-`: increase or decrease initial launch speed before starting
- `v`: toggle arrow visualization
- `Esc`: exit

## Assignment 2: Rasterization Pipeline

Location:

- `Rasterization/Offline-2-Specifications.pdf`
- `Rasterization/offline-2-solve/`

This assignment implements a software rendering pipeline in multiple stages, starting from a scene description and ending in a rasterized bitmap image plus a Z-buffer dump.

### Main Pipeline

Entry point:

- `Rasterization/offline-2-solve/main.cpp`

Execution flow:

1. Read camera and scene data from `scene.txt`
2. Run modeling transformation stage and write `stage1.txt`
3. Run view transformation stage and write `stage2.txt`
4. Run projection transformation stage and write `stage3.txt`
5. Run rasterization with Z-buffering using `config.txt`
6. Produce `z_buffer.txt` and `out.bmp`

### Implemented Stages

#### 1. Modeling Transformation Stage

File:

- `Rasterization/offline-2-solve/modeling_stage.cpp`

Supported commands from `scene.txt`:

- `triangle`
- `translate`
- `scale`
- `rotate`
- `push`
- `pop`
- `end`

Details:

- Maintains a transformation stack through `transform_stack.cpp`
- Applies hierarchical modeling transforms
- Writes transformed triangle vertices to `stage1.txt`

#### 2. View Transformation Stage

File:

- `Rasterization/offline-2-solve/view_stage.cpp`

Details:

- Reads transformed triangles from `stage1.txt`
- Builds a view matrix using `eye`, `look`, and `up`
- Converts world coordinates to view coordinates
- Writes output to `stage2.txt`

#### 3. Projection Transformation Stage

File:

- `Rasterization/offline-2-solve/projection_stage.cpp`

Details:

- Builds a perspective projection matrix
- Uses `fovY`, `aspectRatio`, `near`, and `far`
- Projects 3D coordinates into normalized device space
- Writes output to `stage3.txt`

#### 4. Rasterization and Z-buffer Stage

File:

- `Rasterization/offline-2-solve/rasterization_stage.cpp`

Details:

- Reads screen configuration from `config.txt`
- Reads projected triangles from `stage3.txt`
- Uses scanline rasterization
- Interpolates depth values across triangle spans
- Maintains a Z-buffer initialized to the far depth
- Colors visible pixels and saves the final image as `out.bmp`
- Exports visible depth values to `z_buffer.txt`

### Input Files

#### `scene.txt`

Contains:

- camera position: `eye`
- camera target: `look`
- up vector: `up`
- projection parameters: `fovY aspectRatio near far`
- scene commands for triangles and transformations

The sample scene demonstrates:

- triangle definitions
- nested transform scopes using `push` / `pop`
- scaling, translation, and rotation

#### `config.txt`

Contains:

- screen width and height
- left and bottom bounds of the viewing box
- minimum and maximum Z values

In the provided sample:

- output resolution is `500 x 500`

### Outputs

Generated/intermediate files:

- `stage1.txt`: after modeling transformation
- `stage2.txt`: after view transformation
- `stage3.txt`: after projection transformation
- `z_buffer.txt`: final depth buffer values
- `out.bmp`: final rasterized image

### Build and Run

From `Rasterization/offline-2-solve/`:

```bash
g++ main.cpp -o output.out -lglut -lGLU -lGL
./output.out
```

Included script:

- `run.sh`

## Assignment 3: Ray Tracing

Location:

- `Ray-Tracing/Ray-tracing-spec.pdf`
- `Ray-Tracing/2005078/`

This assignment implements an interactive OpenGL scene viewer together with offline ray-traced image capture.

### Main Components

Files:

- `Ray-Tracing/2005078/2005078_Main.cpp`
- `Ray-Tracing/2005078/2005078_Classes.h`

Core features visible in the implementation:

- interactive camera movement and rotation
- ray-object intersection testing
- recursive reflection
- Phong-style illumination
- point lights
- spotlights with cutoff angle
- multiple object types
- textured or checkerboard floor
- BMP image output

### Supported Scene Objects

The scene loader supports:

- `sphere`
- `triangle`
- `general`

Additionally, the program always adds:

- a `Floor` object at runtime

From the implementation:

- `Sphere` supports analytical ray-sphere intersection
- `Triangle` uses determinant/barycentric-style intersection
- `General` represents a bounded general quadric surface
- `Floor` can use either a checkerboard pattern or texture sampling

### Lighting and Shading

Implemented shading behavior includes:

- ambient component
- diffuse component
- specular component
- recursive reflection up to `recursionLevel`
- shadow testing via secondary rays toward light sources

The code stores per-object material parameters as:

- ambient coefficient
- diffuse coefficient
- specular coefficient
- reflection coefficient
- shine exponent

### Texture Support

Texture-related files:

- `texture1.bmp`
- `texture2.bmp`
- `stb_image.h`

Details:

- The floor can sample from a loaded texture
- Texture loading uses `stb_image`
- If texture loading fails, the program generates a fallback procedural wood-like pattern
- Texture mode can be toggled at runtime

### Scene Format

The sample `scene.txt` indicates the following structure:

1. recursion level
2. image resolution
3. number of objects
4. object definitions
5. number of point lights
6. point light definitions
7. number of spotlights
8. spotlight definitions

The provided sample scene includes:

- spheres
- triangles
- general quadric objects
- multiple colored point lights
- one spotlight

### Runtime Behavior

The program opens an OpenGL preview window for the scene and supports image capture through ray tracing.

Notable behavior from the code:

- the camera starts at `pos(200, 0, 10)`
- the rendered capture size is read from `scene.txt`
- captured images are written as `Output_1X.bmp` where `X` increases per capture
- the floor object is added automatically and uses either texture mapping or checkerboard shading

### Controls

Controls taken from the implementation:

- `0`: capture the current view using the ray tracer
- `1`, `2`: rotate camera left/right
- `3`, `4`: rotate camera up/down
- `5`, `6`: tilt camera clockwise/counterclockwise
- `t` or `T`: toggle floor texture usage
- arrow keys: move camera forward/backward and sideways

### Build and Run

From `Ray-Tracing/2005078/`:

```bash
g++ -o output.o 2005078_Main.cpp -lGL -lglut -lGLU
./output.o
```

Included script:

- `run.sh`

## Notes About the Provided Files

This repository includes both source code and generated artifacts. Some files are outputs from previous runs and can be regenerated:

- `Rasterization/offline-2-solve/stage1.txt`
- `Rasterization/offline-2-solve/stage2.txt`
- `Rasterization/offline-2-solve/stage3.txt`
- `Rasterization/offline-2-solve/z_buffer.txt`
- `Rasterization/offline-2-solve/out.bmp`
- `Ray-Tracing/2005078/output.o`

## Suggested Usage

If you are reviewing this repository for coursework or portfolio purposes, a good order is:

1. Read the specification PDF inside each assignment folder
2. Inspect the corresponding solution directory
3. Build and run the program for that assignment
4. Compare the generated outputs with the assignment requirements

## Summary

This repository demonstrates three important areas of computer graphics:

- interactive rendering with OpenGL
- the classic transformation-to-rasterization graphics pipeline
- recursive ray tracing with illumination, shadows, reflections, and textures

It is a compact course-style collection that moves from basic visualization to full software rendering techniques.
