# c-examples

A progressive library of C programs — from first principles to quantum
chemistry visualisations — built for learning systems programming with SDL2.

## Quick Start

```bash
# Build and run everything
make

# Build and test a single example
cd hello_world && make test && ./hello
```

## Prerequisites

| Tool | Install | Purpose |
|------|---------|---------|
| clang | ships with Xcode | C compiler |
| SDL2 | `brew install sdl2` | windowing + rendering |
| GSL *(optional)* | `brew install gsl` | Legendre/Laguerre polynomials (orbitals) |
| FFTW *(optional)* | `brew install fftw` | fast Fourier transform (wave packet) |

## Examples

### hello_world
The minimum valid C program. Covers: `#include`, `main()`, `printf`, `return`.

```bash
cd hello_world && make && ./hello
```

### bounce_demo
A red ball bouncing inside an SDL2 window. Covers: game loop, event handling,
basic 2D rendering, frame timing.

```bash
cd bounce_demo && make && ./bounce
```

### qc/ — Quantum Chemistry Visualisations

All three share the same SDL2 scaffold. Physics is partially stubbed —
see each file's header for what is implemented vs what remains.

#### hydrogen_orbitals
Renders the electron probability density |ψ|² for hydrogen wavefunctions.
Quantum numbers n, l, m select the orbital shape (s, p, d, f...).

**Status:** SDL2 scaffold + placeholder Gaussian. Real wavefunctions need GSL.

#### double_slit
Simulates the quantum double-slit experiment. Computes the interference
pattern |ψ|² analytically; Monte Carlo particle emission is stubbed.

**Status:** Interference pattern renders correctly. Particle animation TODO.

#### wave_packet
Solves the time-dependent Schrödinger equation for a 1D Gaussian wave packet
hitting a potential barrier (quantum tunneling).

**Status:** Initial condition + barrier rendered. Time evolution needs FFTW.

## Project Conventions

- **Docs:** Doxygen-style headers on every file and function. See `CLAUDE.md`.
- **Tests:** Unity framework (embedded in `lib/unity/`). Run with `make test`.
- **Build:** One `Makefile` per example; root `Makefile` runs all.

## Adding an Example

See the "Adding a new example" section in `CLAUDE.md`.

## Background Reading

- [Beej's Guide to C](https://beej.us/guide/bgc/) — best free C reference
- [SDL2 Lazy Foo Tutorials](https://lazyfoo.net/tutorials/SDL/) — SDL2 from scratch
- [Hydrogen Wavefunction — HyperPhysics](http://hyperphysics.phy-astr.gsu.edu/hbase/quantum/hydwfn.html)
- [Split-operator method (Wikipedia)](https://en.wikipedia.org/wiki/Split-step_method)
