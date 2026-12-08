---
layout: default
title: "Pflichtenheft: Evolution von Pixel- und Vertex-Shader-Programmen"
description: "Markus Reinhardt, 2004"
lang: de
---

[Overview](./) · [Manual (EN)](manual-en.html) · [Anleitung (DE)](anleitung-de.html) · [Ausarbeitung (DE)](ausarbeitung.html) · [Pflichtenheft (DE)](pflichtenheft.html)

{% raw %}
# Aufgabenstellung

Ziel dieses Projektpraktikums ist es, herauszufinden inwieweit sich Pixel– bzw. Vertexshader durch genetische Algorithmen evolvieren lassen.  
  
Shader sind kleine Programme, welche entweder in Assembler oder einer Hochsprache (Cg, GLSL) geschrieben werden. Sie können in der GPU[^1] moderner Grafikkarten ausgeführt werden und haben den Vorteil, dass der Prozessor des PCs bei Geometrie– und Texturberechnungen entlastet wird.  
  
Für die Darstellung der Individuen wird eine lineare Repräsentation gewählt. Die kleinste Einheit in diesen Zahlenketten oder auch Genomen soll ein Integerwert sein, welcher je nach Kontext entweder als Opcode oder als Parameter interpretiert wird. Die dadurch entstehenden Individuen sind somit lineare Programme, welche durch Kreuzung und Mutation der zugrunde liegenden Genome evolviert werden.  
  
Die Initialisierung einer Population geschieht durch zufällige Generierung von Zahlenketten. Diese werden in einen Shader übersetzt und auf dem Bildschirm dargestellt. Über eine grafische Oberfläche muss der Benutzer die generierten Effekte mit einem Fitnesswert versehen. Die Population wird im folgenden evolviert und dem Benutzer erneut präsentiert.  
  
Wenn der gewünschte Shader auf diese Art entstanden ist, kann man den zugrunde liegenden Code sowohl als Zahlenfolge, wie auch als Cg–Quellcode abspeichern.

# Funktionelle Anforderungen

## Mussfunktionalität

-   Initialisierung der Population mit zufällig erzeugten Individuen oder durch Einlesen einer oder mehrerer zuvor erzeugten Individuen

-   Möglichkeit einen lineare Repräsentation eines Individuums in einen lauffähigen Pixel– bzw. Vertexshader umzuwandeln.

-   Evolution der Shader mit GAlib[^2]:  
    Zur Evolution wird lineare Repräsentation gewählt. Die kleinste Einheit wird ein Integer sein. Die Software muss gewährleisten, dass die erzeugten Shader lauffähig sind.

-   Abspeicherungsmöglichkeit von sogenannten Checkpoints. Dies sind Dateien, welche den kompletten Datenbestand einer laufenden Evolution beinhalten.

    <figure>
    <img src="assets/img/screenshot1.png" id="screenshot1" alt="Screenshot der Benutzeroberfläche" />
    <figcaption aria-hidden="true">Screenshot der Benutzeroberfläche</figcaption>
    </figure>

-   einfache Benutzeroberfläche (Abb. <a href="#screenshot1" data-reference-type="ref" data-reference="screenshot1">1</a>) realisiert mit OpenGL[^3] und GLUT[^4]:  
    Die Anwendung zeigt dem Benutzer eine bestimmte Anzahl von Shadern an, welche auf dreidimensionale Objekte angewendet werden.

    -   Darstellung von Rechtecken

    -   Darstellung von tesselierten Rechtecken

    -   Darstellung von Kugeln

    -   Darstellung einer Skybox:  
        Dies ist ein Würfel, welcher als mit Landschaftsbildern texturiert ist. Man kann diese Texturen z.B. für Environment–Mapping (die Spiegelung der Umgebung in einem Objekt) verwenden.

-   Fitnessbewertung der Effekte durch den Anwender:  
    unter jedem Shader wird ein Fitnesswert dargestellt, welcher sich mit der Maus verändern lässt. Je nach “usability” wird die Art und Weise der Bewertung noch angepasst.

-   Konfiguration der Anwendung über externe Dateien:  
    Sowohl der zur Evolution zu verwendende Instruktionssatz als auch die Parameter sollten sich anpassen lassen ohne die Anwendung neu kompilieren zu müssen. Des weiteren soll es möglich sein die Anzahl der angezeigten Individuen sowie die Größe des Darstellungsbereichs anzupassen.

## Wunschfunktionalität

-   existierende Shader einlesen und evolvieren:  
    Dazu müssten bestehende Shader natürlich erst in einen lineare Zahlenfolge umgewandelt werden. Dies kann je nach Funktionsumfang der möglichen Opcodes nur bedingt funktionieren.

-   Steigerung der Shaderkomplexität:  
    Da die verschiedenen Grafikkarten unterschiedliche Leistung erbringen können ist man bei der Erstellung der Shader an die Möglichkeiten der Hardware gebunden. Die Software an die Fähigkeiten der neuesten Hardware anzupassen ist daher noch eine Erweiterungsoption.

-   Darstellung von beliebigen Objekten:  
    Neben den oben genannten primitiven Objekten wäre es sinnvoll auch komplexere Objekte darzustellen, welche als Datei in einem 3D–Format vorliegen.

# Produktumgebung

## Hardwareumgebung

### Minimales System:

-   Prozessor der Intel Pentium/Celeron–Produktfamilie, der AMD Athlon/Duron–Produktfamilie oder kompatible mit 1200 MHz

-   128 MB Arbeitsspeicher

-   Grafikkarte, welche die OpenGL Extension GL_ARB_VERTEX_PROGRAM[^5]  
    und GL_NV_register_combiners[^6] (Üblicherweise Geforce 4x aufwärts) unterstützt

### Empfohlenes System:

-   Prozessor Intel Pentium/Celeron–Produktfamilie, der AMD Athlon/Duron–Produktfamilie oder kompatible mit 2400 MHz

-   256 MB Arbeitsspeicher

-   Grafikkarte, welche die OpenGL Extension GL_ARB_VERTEX_PROGRAM[^7]  
    und GL_ARB_FRAGMENT_PROGRAM[^8] (Üblicherweise Geforce FX und Radeon9500 aufwärts) unterstützt

## Softwareumgebung

Das Programm muss auf Linux lauffähig sein. Dies ist dadurch gewährleistet, dass nur Bibliotheken und Schnittstellen verwenden werden die auch unter Linux vorhanden sind (OpenGL und GLUT). Durch die Entwicklung mit der freien Entwicklungsumgebung Dev–C++[^9] wird auch ein Kompilieren unter Windows möglich sein.

# Entwicklungsumgebung

### Compiler:

gcc[^10] unter Linux bzw. Windows.

### Software:

Dev–C++

### Zusatzmodule:

-   OpenGL– und GLUT–Bibliotheken für den jeweiligen Compiler.

-   CenterPoint - XML[^11] zum einlesen der Opcode und Parameterbeschreibungen

-   GAlib[^12] zur Evolution

# Qualitätsanforderungen

-   Erweiterbarkeit des verwendeten Shader–Befehlssatzes

-   Dokumentation des Quellcodes

-   Lauffähigkeit der evolvierten Shaderprogramme

-   objektorientierter Quellcode

-   einfache Konfigurierbarkeit der Anwendung

[^1]: graphics processing unit

[^2]: <http://lancet.mit.edu/ga/>

[^3]: <http://www.opengl.org>

[^4]: <http://www.opengl.org/resources/libraries/glut.html>

[^5]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/vertex_program.txt>

[^6]: <http://oss.sgi.com/projects/ogl-sample/registry/NV/register_combiners.txt>

[^7]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/vertex_program.txt>

[^8]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/fragment_program.txt>

[^9]: <http://www.bloodshed.net/devcpp.html>

[^10]: <http://gcc.gnu.org/>

[^11]: <http://www.cpointc.com/XML/>

[^12]: <http://lancet.mit.edu/ga/>
{% endraw %}
