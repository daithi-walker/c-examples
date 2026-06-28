# c-examples — Claude Instructions

## Purpose
A curated library of C programs for learning systems programming and
scientific simulation. Each example is self-contained, well-documented,
and tested. Examples grow in complexity from hello-world to quantum
chemistry visualisations.

## Repository Layout
```
c-examples/
├── CLAUDE.md               ← you are here
├── README.md               ← human-facing overview
├── Makefile                ← builds and tests everything
├── lib/
│   └── unity/              ← Unity test framework (embedded, do not modify)
├── hello_world/            ← simplest possible C program
├── bounce_demo/            ← SDL2 bouncing ball
└── qc/                     ← quantum chemistry visualisations
    ├── hydrogen_orbitals/  ← electron probability density
    ├── double_slit/        ← quantum interference
    └── wave_packet/        ← Schrödinger time evolution + tunneling
```

## Code Standards

### Documentation — Doxygen style, always
Every file must have a file-level header block:
```c
/**
 * @file   main.c
 * @brief  One-line description.
 *
 * Longer description: what physics/concept is being demonstrated,
 * what the user will see, what is stubbed vs fully implemented.
 *
 * @section deps Dependencies
 * List any libraries beyond libc (SDL2, GSL, FFTW...).
 *
 * @section compile Compile
 * Exact clang command to build this file.
 */
```

Every non-trivial function must have:
```c
/**
 * @brief  One-line summary.
 * @param  name  What it is and valid range/units.
 * @return What is returned and what it means.
 */
```

Comments inside functions explain WHY, not WHAT. Never paraphrase the code.

### Testing — Unity framework
- Every example has a `test/test_<name>.c` file.
- Tests cover: pure math/logic functions, edge cases, boundary values.
- SDL2 rendering code is NOT unit tested (it is visual); keep render
  logic thin so the math under it can be tested in isolation.
- Run tests with `make test` inside any example directory.
- All tests must pass before any code is considered complete.

### Makefile — every example has one
Targets:
- `make`       — compile the main binary
- `make test`  — compile and run tests (exit 0 on all pass)
- `make clean` — remove all build artifacts

### SDL2 paths (macOS, Apple Silicon)
```
INCLUDES = -I/opt/homebrew/Cellar/sdl2-compat/2.32.70/include
LIBS     = -L/opt/homebrew/Cellar/sdl2-compat/2.32.70/lib -lSDL2 -lm -Wl,-framework,Cocoa
```

### Adding a new example
1. Create `<name>/main.c` with file-level Doxygen header.
2. Create `<name>/test/test_<name>.c` with at least one test.
3. Create `<name>/Makefile` using the standard template.
4. Add the example to the root `Makefile`'s `SUBDIRS` list.
5. Add an entry to `README.md`.

## Physics / Math Conventions
- Use SI units unless a comment explicitly states otherwise.
- Bohr radius (a₀ = 5.29e-11 m) for atomic-scale examples.
- ħ = 1 in natural units for QM examples (stated in file header).
- Wavefunctions stored as `float complex` (C99 `<complex.h>`).

## What is Stubbed vs Complete
Each `main.c` header states clearly what is stubbed. Stubs:
- Compile and run without errors.
- Display a placeholder visual so the SDL2 plumbing is verified.
- Have a `/* TODO: ... */` comment at every incomplete site.
- List exact next steps in the `@section nextsteps` block.
