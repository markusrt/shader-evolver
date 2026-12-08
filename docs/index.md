---
layout: default
title: Shader-Evolver
description: Interactive evolution of Cg vertex and pixel shaders (2004)
---

![The Shader-Evolver user interface: ten shader variants of the Stanford bunny, each with a fitness slider](assets/img/screenshot2.png)

The Shader-Evolver breeds vertex and pixel shader programs with a genetic
algorithm. It renders a population of randomly generated
[Cg](https://en.wikipedia.org/wiki/Cg_(programming_language)) shaders side by
side, you rate each one with a fitness slider, and an evolution step mates the
best of them into the next generation. Over a few generations the shaders drift
towards the looks you rewarded.

Markus Reinhardt built it in 2004 during a three-month practical at the
Lehrstuhl für Informatik II of the University of Würzburg, supervised by
Dr. Marc Ebner, who had the idea, and Prof. Dr. Jürgen Albert.

## Publication

Marc Ebner, Markus Reinhardt, Jürgen Albert. **Evolution of Vertex and Pixel
Shaders.** In: Genetic Programming, 8th European Conference, EuroGP 2005,
Lausanne, Switzerland. Lecture Notes in Computer Science, vol. 3447,
pp. 261–270. Springer, 2005.
[doi:10.1007/978-3-540-31989-4_23](https://doi.org/10.1007/978-3-540-31989-4_23)

## Documentation

The pages below are converted from the original LaTeX documents; the text is
unchanged from 2004.

| Document | Language | Contents |
|---|---|---|
| [Manual](manual-en.html) | English | Installation, configuration files, user interface, hot keys |
| [Anleitung](anleitung-de.html) | German | The same manual in German |
| [Ausarbeitung](ausarbeitung.html) | German | The project report: evolutionary algorithms, shader programs, how a genome becomes a Cg program, experiments and results |
| [Pflichtenheft](pflichtenheft.html) | German | The requirements specification written at the start of the project |

The original PDFs are in the repository:
[manual](https://github.com/markusrt/shader-evolver/blob/main/doc/anleitung_en.pdf) and
[Ausarbeitung](https://github.com/markusrt/shader-evolver/blob/main/doc/ausarbeitung.pdf).

## Experiments

| | | |
|---|---|---|
| ![Lighting shader](assets/img/shot_lighting_bunnyhighlight.png) | ![Glass shader](assets/img/shot_refract_varianten.png) | ![Combined textures](assets/img/shot_all_texture.png) |
| Evolved highlights | Variants of the glass shader | Combined textures |

## Credits

The software uses the [GAlib](http://lancet.mit.edu/ga/) genetic algorithm
package, written by Matthew Wall at the Massachusetts Institute of Technology,
and the free CenterPoint XML library. The skybox is "majestic" by Mighty Pete
and Adrian Farnsworth.

Shader-Evolver is released under the zlib/libpng license; see
[LICENSE.TXT](https://github.com/markusrt/shader-evolver/blob/main/LICENSE.TXT).
