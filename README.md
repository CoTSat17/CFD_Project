# CFD_Project

A personal finite-volume solver for heat conduction (and, in the longer term, CFD), written in **C** from scratch. The goal of the project is to understand and implement the core pieces of a CFD code (mesh data structures, boundary handling, flux computation, time-marching loop) rather than to use an existing framework.

> **Status: work in progress.** The full pipeline is in place: input file → mesh → faces/interfaces/boundaries → explicit time loop for transient heat conduction on 2D quad meshes. Verification against analytical solutions, result output, GPU acceleration and the Navier-Stokes equations are planned but **not implemented yet**.

## Current features

- **Mesh data structures:** nodes, elements (`TRI`, `QUAD`, `HEXA` types defined), element-type table describing nodes/faces per type
- **Automatic face generation:** faces are created from the elements, sorted by node IDs and classified into *interfaces* (shared by two elements) and *boundaries* (owned by one element)
- **Geometry:** element volume and face area computed with **Gauss integration** (`TRI3`, `QUAD4`, `TET4`, `HEX8` rules) on top of a small matrix library (product, transpose, determinant)
- **Boundary conditions:** Dirichlet and Neumann, **assigned from the input file** by the node IDs of each face
- **Materials:** density, viscosity, thermal conductivity and specific heat, used in the energy update
- **Explicit finite-volume time loop:** flux at every interface and boundary → element value update, controlled by `t_start`, `t_end` and `dt`
- **Plain-text input reader** with keyword sections
- **Unit tests:** 84 tests written with **Google Test** (C++) covering every module

## Project structure

```
CFD_Project/
├── CFD_Project/
│   ├── Headers/      # Header files (.h)
│   └── Source/       # Solver source code (.c)
├── G_TESTS/          # Google Test unit tests (C++)
└── CFD_Project.slnx  # Visual Studio solution
```

Main modules (headers in `CFD_Project/Headers/`, implementation in `CFD_Project/Source/`):

| Module | Purpose |
|---|---|
| `point` | 3D point and distance |
| `node` | Mesh nodes and coordinates |
| `element` | Mesh elements, element-type data, centre, distance to faces, volume |
| `faces` | Face creation, sorting, comparison, area, interface/boundary classification |
| `interface` | Interfaces between two elements: flux and element update |
| `boundary_conditions` | Boundary definition, lookup by node IDs, flux and update (Dirichlet / Neumann) |
| `materials` | Material properties |
| `aux_math` | Matrices and Gauss integration (volume and area) |
| `solver_config` | Time settings (`t_start`, `t_end`, `dt`) |
| `setup_reader` | Parses the input file |
| `main` | Time-marching loop |

### Data flow

<img width="1238" height="1872" alt="mermaid-diagram" src="https://github.com/user-attachments/assets/d29fa18d-b414-442d-97ff-7e4dd592f2a1" />


## Numerical method

Transient heat conduction with an explicit (forward Euler) finite-volume scheme. For each interface between elements 1 and 2, with centre distance `d` and face area `A`:

```
flux = (T1 - T2) / d
T1  -= dt / (ρ·cp·V1) · k · flux · A
T2  += dt / (ρ·cp·V2) · k · flux · A
```

Boundary faces use the same update on a single element:

- **Dirichlet:** `flux = (T_fixed - T_element) / d_to_face`
- **Neumann:** `flux = value`

> The scheme is explicit, so `dt` must respect the stability limit (roughly `dt ≤ ρ·cp·Δx² / (2·k·n_dim)`). There is no automatic check yet.

## Input file format

The solver reads a plain-text file organised in keyword sections. Each header has the section **keyword** followed by a **count**.

| Section | Header | Each line |
|---|---|---|
| `NODES` | `NODES n` | `id  x  y  z` |
| `ELEMENT_TRI` / `ELEMENT_QUAD` / `ELEMENT_HEXA` | `ELEMENT_QUAD n` | `id  node_1 … node_k` |
| `BOUNDARIES` | `BOUNDARIES n` | per boundary: `TYPE value n_faces`, then one line per face with its node IDs |
| `INIT_VALUES` | `INIT_VALUES n` | `element_id  value` |
| `MATERIALS` | `MATERIALS n` | `id  density  viscosity  conductivity  specific_heat` |
| `SOLVER` | `SOLVER 1` | `t_start  t_end  dt` |

`TYPE` is `DIRICHLET` or `NEUMAN`. Faces not listed in `BOUNDARIES` default to Neumann with zero flux (adiabatic).

Example (a 2 × 1 strip of two quads, hot left wall, cold right wall):

```
NODES        6
    1   0.0  0.0  0.0
    2   1.0  0.0  0.0
    3   0.0  1.0  0.0
    4   1.0  1.0  0.0
    5   2.0  0.0  0.0
    6   2.0  1.0  0.0

ELEMENT_QUAD 2
    1   1  2  4  3
    2   2  5  6  4

BOUNDARIES   2
DIRICHLET    10.0   1
    1  3
DIRICHLET    5.0    1
    5  6

INIT_VALUES  2
    1   0.0
    2   0.0

MATERIALS    1
    1   1000.0  1.0  2.0  1.0

SOLVER       1
    0.0  100000.0  1.0
```

## Build and run

The project is developed with **Visual Studio** on Windows.

1. Open `CFD_Project.slnx` in Visual Studio.
2. Build the solution (Release or Debug).
3. Run the `CFD_Project` project. The solver prints the element values at every time step.

> ⚠️ The input file path is currently **hard-coded** in `setup_reader.c` (`file_read`). Change it to your local copy of the input file before running. Passing the path as a command-line argument is on the roadmap.

## Tests

Unit tests live in `G_TESTS/` and use Google Test (84 tests). They cover points, nodes, elements, faces, interfaces, boundary conditions, materials, math/Gauss integration and the file reader. To run them, build and run the `G_TESTS` project from the same Visual Studio solution.

## Roadmap

**Done**

- [x] Mesh structures (points, nodes, elements) with tests
- [x] Face generation, sorting and interface/boundary classification
- [x] Flux computation and element update (interfaces and boundaries)
- [x] Volume and area computation with Gauss integration
- [x] Materials and solver configuration
- [x] Input file reader, including initial values and boundary conditions
- [x] Code cleanup, error handling and test coverage across all modules

**Next: make the current solver trustworthy**

- [ ] Verification against analytical heat-conduction solutions (1D steady state, 1D transient)
- [ ] Input file path as command-line argument; add an `examples/` folder with sample input files
- [ ] Assign materials to elements from the input file (currently every element uses material 1)
- [ ] Harmonic-mean conductivity at interfaces between different materials
- [ ] Stability check / automatic `dt` for the explicit scheme
- [ ] Result output (CSV / VTK) for visualisation in ParaView
- [ ] Fix time stepping bookkeeping in the main loop; rename `test_value` to a physical name (e.g. `temperature`)

**Later**

- [ ] Implicit time integration and a linear solver
- [ ] Learn CUDA and port the flux computation and element value updates to GPU
- [ ] Implement the Navier-Stokes equations
- [ ] Couple the code with an optimisation workflow

## About

Developed by Pedro Rodríguez Lorenzo, mechanical engineer specialised in numerical simulation, as a way to move from using simulation tools to developing them.
