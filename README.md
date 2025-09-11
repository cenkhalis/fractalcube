# Fractal Cube Generator (C)

This project generates **fractal cube meshes** using recursive subdivision and exports them in **STL format** for 3D visualization or printing.

## Features
- Recursive fractal cube generation with adjustable iteration depth
- Mesh stored using a custom **doubly linked list**
- Exports geometry to **ASCII STL** format
- CLI menu for easy usage (iteration input, quit option)
- Memory-safe design with full cleanup functions

## Example Usage
```bash
$ ./fractal_cube
------------------------------------
1- Cube Pattern
2- Quit
------------------------------------
Please enter an action: 1
Enter Iteration count: 3
STL file 'cube_result.stl' generated.
