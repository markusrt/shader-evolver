# Shader-Evolver

[![Build](https://github.com/markusrt/shader-evolver/actions/workflows/build.yml/badge.svg)](https://github.com/markusrt/shader-evolver/actions/workflows/build.yml)

Interactive evolution of Cg vertex and pixel shaders with a genetic algorithm.
A student project from 2004, preserved as it was.

![The Shader-Evolver user interface: ten shader variants of the Stanford bunny, each with a fitness slider](docs/assets/img/screenshot2.png)

## What it does

The Shader-Evolver renders a population of randomly generated
[Cg](https://en.wikipedia.org/wiki/Cg_(programming_language)) shader programs
side by side. You give each one a fitness value with its slider, and an
evolution step selects the best individuals, mates them (crossover and
mutation) and shows the next generation. Each individual is a list of integers
that the program maps onto operators and variables defined in XML files, then
writes into a Cg template. That way the same engine can evolve plain vertex
shaders, lighting models, or reflection and refraction shaders for glass.

Markus Reinhardt wrote it in 2004 during a three-month practical at the
Lehrstuhl für Informatik II of the University of Würzburg, Germany. The idea of
using evolutionary computing to generate shaders came from Dr. Marc Ebner;
Prof. Dr. Jürgen Albert supervised the practical.

## Publication

The system and its experiments were published at EuroGP 2005:

> Marc Ebner, Markus Reinhardt, Jürgen Albert. **Evolution of Vertex and Pixel Shaders.**
> In: Genetic Programming, 8th European Conference, EuroGP 2005, Lausanne, Switzerland.
> Lecture Notes in Computer Science, vol. 3447, pp. 261–270. Springer, 2005.
> [doi:10.1007/978-3-540-31989-4_23](https://doi.org/10.1007/978-3-540-31989-4_23)

```bibtex
@inproceedings{EbnerReinhardtAlbert2005,
  author    = {Marc Ebner and Markus Reinhardt and J{\"u}rgen Albert},
  editor    = {Maarten Keijzer and Andrea Tettamanzi and Pierre Collet and
               Jano I. van Hemert and Marco Tomassini},
  title     = {Evolution of Vertex and Pixel Shaders},
  booktitle = {Genetic Programming, 8th European Conference, EuroGP 2005},
  series    = {Lecture Notes in Computer Science},
  volume    = {3447},
  pages     = {261--270},
  publisher = {Springer},
  address   = {Berlin, Heidelberg},
  year      = {2005},
  doi       = {10.1007/978-3-540-31989-4_23}
}
```

GitHub's "Cite this repository" button uses the same reference from
[CITATION.cff](CITATION.cff). The BibTeX entry of 2005 is in
[doc/bibentry.txt](doc/bibentry.txt).

## Documentation

The original manual and project report are on the
[project site](https://markusrt.github.io/shader-evolver/), converted from
LaTeX with the text unchanged:

- [Manual](https://markusrt.github.io/shader-evolver/manual-en.html) (English) and [Anleitung](https://markusrt.github.io/shader-evolver/anleitung-de.html) (German)
- [Ausarbeitung](https://markusrt.github.io/shader-evolver/ausarbeitung.html), the project report (German)
- [Pflichtenheft](https://markusrt.github.io/shader-evolver/pflichtenheft.html), the requirements specification (German)

The 2004 sources are in [doc/](doc/), the 2005 release notes in
[README.TXT](README.TXT).

## Building

The code is built exactly as it was written. It needs a compiler of its time,
because the bundled CenterPoint XML library (`lib/linux/libcslxml.a`) is a
32-bit binary built with GCC 3.2 and its source is not available. The Linux
build therefore runs in an i386 Debian etch container with g++ 3.3:

```sh
docker run --rm --platform linux/386 --security-opt seccomp=unconfined \
  -v "$PWD:/src" -w /src debian/eol:etch bash ci/build-linux.sh
```

etch's 32-bit C library opens network sockets through an old system call that
Docker's default seccomp profile rejects on some hosts, hence `seccomp=unconfined`.

This produces `bin/evovs` and `dist/shader-evolver-linux-i386.tar.gz`. The
[Build workflow](.github/workflows/build.yml) runs the same command on every
push. The Windows build (`Makefile.win`, Dev-C++ with MinGW) is not automated yet.

Running the program needs an OpenGL graphics card with the
`ARB_vertex_program` and `ARB_fragment_program` extensions. Start it from the
`bin` directory, because it loads its files relative to it:

```sh
cd bin && LD_LIBRARY_PATH=. ./evovs
```

The prebuilt Windows release of 2005 is `bin/evovs.exe`, with the DLLs it needs
next to it.

## Repository history

The project lived in a CVS repository on a server that no longer exists. Only a
CVS working copy survived, so the Git history is reconstructed from its
`CVS/Entries` files: each early commit holds the final content of the files
CVS recorded at that date. Intermediate revisions are lost. Later commits add
the files of the May 2005 release that were never committed to CVS, and the
output of test runs in 2023 and 2026.

## Credits and license

The software uses the [GAlib](http://lancet.mit.edu/ga/) genetic algorithm
package, written by Matthew Wall at the Massachusetts Institute of Technology
(see [source/GA/LICENSE.TXT](source/GA/LICENSE.TXT)), and the free CenterPoint
XML library. The skybox is "majestic" by Mighty Pete and Adrian Farnsworth
(see [gfx/copyright.txt](gfx/copyright.txt)). The Cg runtime libraries in
`bin/` and `lib/` are NVIDIA's.

Shader-Evolver is released under the zlib/libpng license, see
[LICENSE.TXT](LICENSE.TXT).
