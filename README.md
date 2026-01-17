# OpenGL Physics
Simulation and visualization of real-world physics in 3D space using a particle system written in C++ using *OpenGL* graphics API with additional shaders written in the GLSL shading language.

## Features
The application is capable of various physics simulation methods.

### Distance constraints
Using the *Extended Position-Based Dynamics* (XPBD) method.

![constraints](assets/screen/constraints.gif)

### Cloth simulation
Implemented as a particle grid, where vertices are connected through *structural*, *shearing* and *bending* constraints.

![cloth](assets/screen/cloth.gif)

### Fluid simulation
Based on the *Smoothed Particle Hydrodynamics* (SPH) method. The fluid's behavior is based on three distinct smoothing kernels.

![fluid](assets/screen/fluid.gif)

## Dependencies
The application requires the following dependencies:

### Tools
- [CMake](https://cmake.org/) 3.20 and higher - **build system**
- [GCC](https://gcc.gnu.org/) or [Clang](https://clang.llvm.org/) - **C++ compiler** (C++23 standard and later)

### Libraries
- [GLA](https://github.com/shrrdz/graphics-linear-algebra) - **linear algebra**
- [GLEW](https://glew.sourceforge.net) - **OpenGL extension loading**
- [GLFW](https://www.glfw.org) - **window and input handling**

## Building
> [!Note]
> Building the binary is only possible once all of the dependencies listed above are installed on your system.

Run the `Makefile` using
```
$ make setup
```
Then,
```
$ make build
```
to build the binary. The resulting binary will be located in the `out` directory. To run the binary, simply:
```
$ make run
```

## References
**Position Based Dynamics (PBD)**

- Matthias Müller, Bruno Heidelberger, Marcus Hennix, and John Ratcliff. Position Based Dynamics. *Journal of Visual Communication and Image Representation*. 2007, vol. 18(2), pp. 109-118.

**Extended Position Based Dynamics (XPBD)**

- Miles Macklin, Matthias Müller, and Nuttapong Chentanez. XPBD: Position-Based Simulation of Compliant Constrained Dynamics. *Proceedings of the 9th International Conference on Motion in Game*. 2016, pp. 49-54.

**Spatial Hashing**

- Matthias Teschner, Bruno Heidelberger, Matthias Müller, Danat Pomeranets, and Markus Gross. Optimized Spatial Hashing for Collision Detection of Deformable Objects. *VMV’03: Proceedings of the Vision, Modeling, Visualization*. 2003, vol. 3(12), pp. 47-54.

**Marching Cubes**

- William E. Lorensen and Harvey E. Cline. Marching cubes: A high resolution 3D
surface construction algorithm. *Proceedings of the 14th annual conference on Computer graphics and interactive techniques*. 1987, vol. 21(4), pp. 163-169.

**Fluid Simulation**

- Matthias Müller, David Charypar, and Markus Gross. Particle-based Fluid Simulation for Interactive Applications. *SIGGRAPH/Eurographics Symposium on Computer Animation*. 2003, pp. 154-159.

- Dan Koschier, Jan Bender, Barbara Solenthaler, and Matthias Teschner. Smoothed Particle Hydrodynamics Techniques for the Physics Based Simulation of Fluids and Solids. *Eurographics 2019 - Tutorials*. 2019.
