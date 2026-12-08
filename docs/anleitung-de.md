---
layout: default
title: "Shader-Evolver Anleitung"
description: "Markus Reinhardt, 2004"
lang: de
---

[Overview](./) · [Manual (EN)](manual-en.html) · [Anleitung (DE)](anleitung-de.html) · [Ausarbeitung (DE)](ausarbeitung.html) · [Pflichtenheft (DE)](pflichtenheft.html)

{% raw %}
# Shader–Evolver

## Systemvoraussetzungen

### Minimales System:

-   Prozessor der Intel Pentium/Celeron–Produktfamilie, der AMD Athlon/Duron–Produktfamilie oder kompatible mit 1200 MHz

-   128 MB Arbeitsspeicher

-   Grafikkarte, welche die OpenGL Extension GL_ARB_VERTEX_PROGRAM[^1]  
    und GL_NV_register_combiners[^2] (Üblicherweise Geforce 4x aufwärts) unterstützt

### Empfohlenes System:

-   Prozessor Intel Pentium/Celeron–Produktfamilie, der AMD Athlon/Duron–Produktfamilie oder kompatible mit 2400 MHz

-   256 MB Arbeitsspeicher

-   Grafikkarte, welche die OpenGL Extension GL_ARB_VERTEX_PROGRAM[^3]  
    und GL_ARB_FRAGMENT_PROGRAM[^4] (Üblicherweise Geforce FX und Radeon 9500 aufwärts) unterstützt

## Konfigurationsdateien

Die Anwendung ist so programmiert, dass der Benutzer so viel Freiheiten wie möglich bei der Gestaltung seiner Experimente hat. Zu diesem Zweck gibt es eine Reihe von Konfigurationsdateien, welche an die jeweiligen Bedürfnisse angepasst werden können. Da es sich bei dem Shader–Evolver jedoch eher um ein Werkzeug als um ein fertiges Produkt handelt, ist zu beachten, dass eine falsche Verwendung dieser Dateien zu unvorhersehbarem Programmverhalten führen kann.

### settings.cfg

Diese Datei enthält Schlüssel/Wert Paare, welche zum Teil bereits in GALib definiert sind. Manche Werte werden jedoch für den ganz normalen Programmablauf benötigt.

-   population_size  
    Gibt die Größe der Population an. Diese Zahl muss in einem Bereich von 1-200 liegen. Es ist jedoch zu beachten, dass bei einer großen Population der Speicher– und Rechenbedarf der Anwendung sehr groß und die Darstellung einzelner Individuen sehr klein wird.

-   genome_size  
    Hier wird festgelegt, aus wie viel Integerwerten ein Individuum besteht. Längere Individuen liefern im Allgemeinen eine größere Varianz der Population. Wenn die generierten Shader allerdings zu lang werden, kann es sein das sie nicht ausgeführt werden können.

-   mutation_probability  
    Legt die Wahrscheinlichkeit fest, mit welcher an einem Gen eine Mutation auftritt. Bei der Verwendung von negativen Zahlen wird diese Wahrscheinlichkeit folgendermaßen berechnet: $$p_{mut}=\frac{{|mutation\_probability|}}{genome\_size}$$ In diesem Fall werden pro Individuum $$|mutation\_probability|$$ Gene mutiert.

-   crossover_probability  
    Dies ist die Wahrscheinlichkeit, mit der es zu einem Crossover kommt.

-   selection_method  
    Für diesen Schlüssel gibt es sechs mögliche Werte:

    -   RANK

    -   ROULETTEWHEEL

    -   TOURNAMENT

    -   UNIFORM

    -   SRS

    -   DS

-   vertex_shader  
    Falls diese Variable den Wert <span class="smallcaps">\[EVOLVE\]</span> hat bedeutet dies, dass Vertex Shader evolviert werden sollen. Anderenfalls muss hier eine gültige Vertex Shader Quelldatei angegeben werden, die dargestellt werden soll.

-   pixel_shader  
    Falls diese Variable den Wert <span class="smallcaps">\[EVOLVE\]</span> hat bedeutet dies, dass Pixel Shader evolviert werden sollen. Anderenfalls muss hier eine gültige Pixel Shader Quelldatei angegeben werden, die dargestellt werden soll.

-   **Wichtig**  
    Nur eine der beiden Variablen vertex_shader und pixel_shader darf den Wert <span class="smallcaps">\[EVOLVE\]</span> haben.

-   vertex_shader_config_dir  
    Dies ist das Verzeichnis, in dem die Dateien datatypes.xml, parameters.xml, operators.xml und template.cg für die Evolution von Vertex Shadern liegen.

-   pixel_shader_config_dir  
    Dies ist das Verzeichnis, in dem die Dateien datatypes.xml, parameters.xml, operators.xml und template.cg für die Evolution von Pixel Shadern liegen.

### datatypes.xml

Diese Konfigurationsdatei existiert, um zu vermeiden das in den folgenden Dateien undefinierte Datentypen verwendet werden. Nur Werte die zwischen den `<type>` Elementen stehen werden in operators.xml und parameters.xml als Datentypen akzeptiert. Der Datentyp `<type>OPEN</type>` hat eine besondere Bedeutung auf die später näher eingegangen wird (siehe Kapitel <a href="#pos:operators" data-reference-type="ref" data-reference="pos:operators">1.2.4</a>).

``` xml
<?xml version="1.0" standalone="yes"?>
<datatypes>
  <type>OPEN</type>
  <type>float</type>
  <type>float3</type>
</datatypes>
```

### parameters.xml

Mit dieser Konfigurationsdatei wird die Parametermenge definiert (`<parameter>`). Das Schema ist intuitiv.

Jeder Parameter hat einen Variablennamen (`<variable>`), einen Typ (`<type>`, muss in datatypes.xml definiert sein) und einen Initialwert (`<init>`). Dies ist der Wert, welchen der Parameter bei der Initialisierung im Cg Programm zugewiesen bekommt. Wenn eine Initialisierung nicht notwendig ist, weil die Variable z.B. bereits im Template definiert wurde, muss `<init>NONE</init>` angegeben werden.

Ein zusätzliches Feld, welches optional für einem Parameter definiert werden kann, ist `<access>`. `<access>OUT</access>` wird zur Kennzeichnung von Ausgabeparameter verwendet.

``` xml
<?xml version="1.0" standalone="yes"?>
<parameters>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>v.xyz</variable>
  </parameter>
  <parameter>
    <init>normalize( mul( modelViewInverse, IN.normal ).xyz );
      </init>
    <type>float3</type>
    <variable>normalVec</variable>
  </parameter>
  <parameter>
    <init>dot( normalVec, halfVec );</init>
    <type>float</type>
    <variable>specular</variable>
  </parameter>
  <parameter>
    <init>lit( diffuse, specular, 32 );</init>
    <type>float3</type>
    <variable>lighting</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float</type>
    <variable>animator</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>OUT.color0.xyz</variable>
    <access>out</access>
  </parameter>
</parameters>
```

### operators.xml

Die Menge der Befehle ist in dieser XML–Datei gepeichert. Ein einzelner Befehl (`<operator>`) besteht aus einem Namen (`<name>`) und genau einem Syntax–Block (`<syntax>`) der einem Command–Block (`<command>`) und nichts weiter enthält. Dies ist dann der default–Syntax.

Im Listing <a href="#lst:operators" data-reference-type="ref" data-reference="lst:operators">[lst:operators]</a> hat z.B. der Operator `Mov` den default–Syntax `%1 = %2`. Dies ist intuitiv so zu verstehen, dass der Wert des zweiten Parameters (`%2`) dem ersten Parameter (`%1`) zugewiesen wird.

Für diesen Operator ist noch ein weiterer Syntax definiert. Dieser enthält zu dem Command–Block für jeden Parameter, den der Befehl benötigt eine Typangabe (`<type>`). Im Beispiel des Operators Mov ist das so zu verstehen:

Wenn der erste Parameter vom Typ `float` ist und der zweite vom Typ `float3`, dann wird nicht der default–Syntax verwendet, sondern `%1 = %2.x`. Es wird die x–Komponente des dreidimensionalen Vektors auf die Fließkommavariable zugewiesen. Durch den zweiten angegebenen Syntax soll vermieden werden, dass es zu einem "Type Mismatch" kommt.

Der dritte Syntax diese Operators zeigt genau den umgekehrten Fall. Einem Vektor wird der Wert einer eindimensionalen Variablen zugewiesen. Hier ist auch zu sehen, dass die Platzhalter für die Parameter doppelt vorkommen können. Für jede `%2` wird die jeweilige Variable eingesetzt. Bei den Syntaxdefinitionen kommt auch der Type `OPEN` ins Spiel.

Kann eine Variable von einem beliebigen Datentyp sein, muss `<type>OPEN</type>` angegeben werden. So kann z.B. mit einer einzigen Syntaxangabe die Zuweisung eines beliebigen Typs auf einen `float`–Wert geregelt werden.

``` xml
<?xml version="1.0" standalone="yes"?>
<operators>
  <operator>
    <name>Mov</name>
    <syntax>
      <command>%1 = %2;</command>
    </syntax>
    <syntax>
      <command>%1 = %2.x;</command>
      <type>float</type>
      <type>float3</type>
    </syntax>
    <syntax>
      <command>%1 = ( %2, %2, %2 );</command>
      <type>float3</type>
      <type>float</type>
    </syntax>    
  </operator>
  <operator>
    <name>Add</name>
    <syntax>
      <command>%1 = %1 + %2;</command>
    </syntax>
  </operator>
</operators>
```

### template.cg

Diese Datei ist das Gerüst des zu erzeugenden Shaders. Hier ist nur wichtig, dass der Tag `%GENERATED_SHADER%` enthalten ist an dessen Stelle später erzeugte Vertex oder Pixel Shader Code stehen soll. Es wird immer die erste vorkommende Marke ersetzt.

```
struct appin {
  float4 position : POSITION;
  float4 color0 : COLOR0;
  float4 normal : NORMAL;
  float4 texcoord0 : TEXCOORD0;
};

struct vertout {
  float4 position : POSITION;
  float4 color0 : COLOR0;
  float4 color1 : COLOR1;
  float4 texcoord0 : TEXCOORD0;
  float4 texcoord1 : TEXCOORD1;
};

vertout main( appin IN, uniform float4x4 modelViewProj,
  uniform float4x4 modelViewInverse, uniform float animator ) { 
  vertout OUT;
  float4 v = IN.position; 
  // die folgenden Marke wird der
  // durch das Programmfragment ersetzt.
  %GENERATED_SHADER%
  OUT.position = mul(modelViewProj, v );
  OUT.texcoord0 = IN.texcoord0;
  OUT.texcoord1 = IN.texcoord0;
  return OUT;
}
```

## Programmoberfläche

In Abbildung <a href="#fig:screen2" data-reference-type="ref" data-reference="fig:screen2">1</a> ist ein Screenshot der Programoberfläche zu sehen. Im Folgenden werden die einzelnen Funktionen beschrieben. Den meisten Platz nehmen die angezeigten Shader ein. Diese sind immer so dimensioniert und verteilt, dass alle zu sehen sind. Auch hier sei noch einmal darauf hingeweisen, dass es sich bei diesem Programm um ein Werkzeug handelt, welches nicht zu 100% auf Usability getrimmt ist.

<figure>
<img src="assets/img/screenshot2.png" id="fig:screen2" alt="Screenshot der Benutzeroberfläche" />
<figcaption aria-hidden="true">Screenshot der Benutzeroberfläche</figcaption>
</figure>

### Befehlszeile (1)

Hier können Befehle eingegeben werden, die betimmte Aktionen steuern. Aktuell gibt es deren vier.

-   Abspeichern von Populationen:  
    Mit dem Befehl `:w <Dateiname>` kann eine Population, also alle gerade sichtbaren Individuen, abgespeichert werden.

-   Laden von Populationen:  
    Mit dem Befehl `:e <Dateiname>` kann eine gespeicherte Population wieder geladen werden. Die aktuelle Population wird unwiederrufbar verworfen.

-   Abspeichern von Individuen:  
    Mit dem Befehl `:ws <Dateiname>}` wird das aktuell markierte Individuum (siehe Kapitel <a href="#pos:screenmarkiert" data-reference-type="ref" data-reference="pos:screenmarkiert">1.3.6</a>) unter dem angegebenen Namen gespeichert.

-   Laden von Individuen:  
    Mit dem Befehl `:w <Dateiname>` kann eine gespeichertes Individuum wieder geladen werden. Das aktuell markierte Individuum wird unwiederrufbar verworfen.

### Enter–Schaltfläche (2)

Dient zum übermitteln des bei (1) eingegebenen Befehls. Alternativ ist dies auch mit der Taste ENTER möglich.

### Speicherregister (3) und (4)

Es gibt zwei Individuen–Schnellspeicherregister. M1 speichert das markierte Individuum. Mit R1 wird der Selektierte Shader durch den gespeicherten ersetzt. M2 und R2 bieten die selbe Funktion.

### Evolutions–Schaltfläche (5)

Ein Mausklick auf diesen Knopf führt einen Evolutionsschritt durch. Sollte bei keinem Individuum ein Fitnesswert eingestellt sein, ist dies nicht möglich. Alternativ kann auch die Taste ’E’ betätigt werden.

### Undo–Schaltfläche (6)

Die Undo–Funktion bezieht sich nur auf die Evolution. D.h. hiermit ist es möglich alle bisherigen Evolutionsschritte rückgängig zu machen und wieder zur Initialpopulation zurückzukehren.

### Markiertes Individuum (7)

Ein roter Rahmen kennzeichnet den zuletzt angeklickten Shader. Auf diesen wirken die Lade– und Speicheroperationen.

### Fitness–Slider (8)

Mit diesem Schieberegeler kann die Fitness eines Individuum auf einer Skala von 0–100 eingestellt werden. Um genaue Justierungen zu ermöglichen wird der eingestellte Wert auch angezeigt.

## Komandozeilenparameter

Da der Shader–Evolver fast ausschließlich über die Konfigurationsdatei gesteuert wird, gibt es nur zwei Komandozeilenparameter.

-   -v: Anzeigen von Laufzeitinfos auf der Konsole

-   -v2: Anzeigen von mehr Laufzeitinfos auf der Konsole

## Tastaturbefehle

Folgende Tastaturbefehle sind möglich.

-   W: Umschalten vom Vollbildmodus in den Fenstermodus

-   F: Umschalten vom Fenstermodus in den Vollbildmodus

-   S: Verwendung von Shadern an/ausschalten

-   B: Skybox an/ausschalten

-   O: Durchschalten des gerade sichtbaren Objektes (Fläche, Kugel, Hase)

-   C: Umschalten zwischen den beiden Interpretationsmethoden der für einen Befehl benötigten Parameter.

## Verzeichnisstruktur

Im Folgenden ist die Verzeichnisstruktur des Shader–Evolvers kurz erläutert.

-   **bin** – Hier sind die auführbaren Dateien für Windows und Linux abgelegt. Zudem befinden sich in diesem Verzeichnis die nötigen Laufzeitbibliotheken.

-   **config** – Enthält die Hauptkonfigurationsgatei settings.cfg und zusätzlich Verzeichnisse für die jeweils verschiedenen Vertex– und Pixel Shader Konfigurationen.

    -   **pixShader** – Standard Pixel Shader, der nur den Farbwert festlegt.

    -   **pixShader_texture** – Bei der Verwendung diese Pixel Shaders findet eine Texturierung der Objekte statt.

    -   **pixShader_refract** – Pixel Shader, der in Kombination mit vertShader_refract verwendet werden sollte. Stellt Lichtbrechungen in Glaskörpern dar.

    -   **vertShader** – Standard Vertex Shader. Führt ModelView Transformation aus und gibt Texturkoordinaten und Farbwerte an den Pixel Shader weiter.

    -   **vertShader_lighting** – Vertex Shader, welcher Lichtberechnungen ausführt.

    -   **vertShader_refract** – Vertex Shader zur Darstellung des Relexions– und Refraktionsmodells von Glaskörpern.

-   **doc** – Enthält die mit doxigen erzeugte Dokumentation

-   **generated_shaders** – Hier werden die zur Laufzeit erzeugten Shader temporär abgelegt. Die Dateinamen sind shader0.cg - shaderXX.cg, wobei XX die Anzahl der gerade angezeigten Shader ist. Bei jedem Programmstart werden die alten Dateien überschrieben.

-   **gfx** – Enthält die im verwendeten Texturen.

-   **include** – In diesem Verzeichnis sind die Include Dateien enthalten.

-   **lib** – Hier befinden sich die zum Komplilieren nötigen Bibliotheken. Sowohl für Windows, als auch für Linux. Diese werden nur dann benötigt, wenn sie auf dem jeweiligen System noch nicht installiert sind. Um bei der Kompilation andere Libraries verwenden zu können, muss die makefile angepasst werden.

-   **obj** – Enthält den kompilierten Objektcode

-   **save** – In diesem Verzeichnis werden die vom Benutzer gespeicherten Individuen und Populationen abgelegt.

    -   **populations** – Populationen als .pop–Datei. Das Unterverzeichnis **runtime** enthält den für die Undo–Funktion nötigen Populationsverlauf.

    -   **shaders** – Die gesicherten Shader. Jeweils als .ind–Datei, welche die Zahlenfolge enthält und als .cg–Datei, die den eigentlichen Shader Quellcode beinhaltet und sich beispielsweise direkt in Anwendungen integrieren lässt. Das Unterverzeichnis **runtime** enthält die Shader, welche in den Speicherregistern abgelegt sind.

-   **source** – Enthält die Quelldateien und die Linux makefile.

# Entwicklungsumgebung

Um den Quellcode zu kompilieren sollte unter Windows die Projektdatei von Dev-C++ verwendet werden. Bei Linux genügt es die make im Verzeichnis **source** auszuführen.

### Compiler:

gcc[^5] unter Linux bzw. Windows.

### IDE–Software:

Dev–C++[^6] unter Windows, make unter Linux.

### Zusatzmodule:

-   OpenGL– und GLUT–Bibliotheken für den jeweiligen Compiler.

-   CenterPoint - XML[^7] zum einlesen der Befehls– und Parameterbeschreibungen

-   GAlib[^8] zur Evolution

-   Cg–Bibliotheken [^9] für den jeweiligen Compiler.

[^1]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/vertex_program.txt>

[^2]: <http://oss.sgi.com/projects/ogl-sample/registry/NV/register_combiners.txt>

[^3]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/vertex_program.txt>

[^4]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/fragment_program.txt>

[^5]: <http://gcc.gnu.org/>

[^6]: <http://www.bloodshed.net/dev/>

[^7]: <http://www.cpointc.com/XML/>

[^8]: <http://lancet.mit.edu/ga/>

[^9]: <http://developer.nvidia.com/object/cg_toolkit.html>
{% endraw %}
