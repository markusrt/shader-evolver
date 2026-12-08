---
layout: default
title: "Evolution von Pixel- und Vertex Shader Programmen"
description: "Projekt-Praktikum, Universität Würzburg, Lehrstuhl für Informatik II, Prof. Dr. Jürgen Albert, Betreuer: Dr. Marc Ebner. Markus Reinhardt, 2004"
lang: de
---

[Overview](./) · [Manual (EN)](manual-en.html) · [Anleitung (DE)](anleitung-de.html) · [Ausarbeitung (DE)](ausarbeitung.html) · [Pflichtenheft (DE)](pflichtenheft.html)

{% raw %}
# Einleitung

Der Bereich dreidimensionale Echtzeit–Computergrafik hat in den letzten Jahren eine rasante Entwicklung durchgemacht. Seit der Einführung von OpenGL (Shreiner et al. 2003; Shreiner 2004) im Jahr 1993 sind in immer kürzeren Abständen leistungsfähigere Grafikkarten auf den Markt gekommen.

Ein Motor für diese technologischen Fortschritte ist sicher die Computerspieleindustrie. Es sollen immer realistischer künstliche Welten entstehen, um die Illusion zu perfektionieren. Zudem wird die nötige Technik für diese virtuellen Realitäten ständig verbessert. Eine davon sind die Pixel– und Vertex Shader. Mit diesen ist es möglich, in Echtzeit sehr realistische Szenen wie z.B. spiegelnde sich kräuselnde Wasseroberflächen oder Lichtbrechungen in einem Glaskörper darzustellen.

Das Ziel dieses Projekt–Praktikums ist es, herauszufinden, inwieweit sich Pixel– bzw. Vertex Shader durch Evolutionäre Algorithmen (Ebner 2001) evolvieren lassen. Ist es beispielsweise möglich durch einen Entwicklungsprozess die Oberflächenstruktur und das Aussehen von Wasser anzunähern? Lässt sich durch Evolution ein Beleuchtungsmodell erzeugen, welches einen bisher in Echtzeit nicht möglichen Realismus zeigt? Auf welche Art können verschiedene Texturen kombiniert werden? Was für Effekte entstehen, wenn eine Shader, der das Reflexions– und Refraktionsmodell von Glas nachbildet, evolviert wird?

Um diese Fragen zu klären werden Werkzeuge benötigt. Im Rahmen dieser Projektarbeit ist deshalb ein Programm entstanden, welches dem Benutzer sehr viel Freiheiten lassen soll. Durch Experimente könnte es damit möglich sein, die oben genannten Effekte zu erzeugen. Ein Teil dieses Dokuments wird sich deshalb auch damit befassen, wie das Programm bedient wird. Was es für Konfigurationsmöglichkeiten bietet und wie es sich an spezielle Problemstellungen anpassen lässt.

Ein weiterer Abschnitt der Ausarbeitung wird sich mit den Erfahrungen befassen, die durch bisherige Experimente gesammelt werden konnten. Den Abschluss wird die Frage nach den möglichen Problemen bei der Evolution von Shader Programmen bilden.

Im folgende Kapitel werden die Grundlagen von Evolutionären Algorithmen und Vertex– bzw. Pixel Shadern behandelt, welche für das Verständnis notwendig sind.

# Grundlagen

## Evolutionäre Algorithmen

Ein Evolutionärer Algorithmus ist eine Problemlösungsstrategie der Informatik. Die Idee dahinter ist, die natürliche Evolution zu simulieren und auf diese Weise schneller Ergebnisse zu finden. Ähnlich der Natur wird auch die Evolution im Computer mit Individuen durchgeführt. Hierbei handelt es allerdings nur um Objekte (z.B. Datensätze), die eine Lösung für das Problem beschreiben.

Jedes Individuum kann aufgrund seiner Eigenschaften einen Fitnesswert zugewiesen bekommen. Dies geschieht z.B. durch eine Funktion, welche aufgrund der Daten des einzelnen "Lebewesens" eine so genannten Fitnesswert ausrechnet. Im simulierten natürlichen Verlauf kommt es jetzt zur Fortpflanzung. Nach Darwins Theorie "Survival of the Fittest" werden nur die besten (fittesten) Individuen heraus gegriffen (Selektion), um die Grundlage für die folgende Generation zu legen. Die Informationen (Gene) von zwei Individuen werden bei der virtuellen Fortpflanzung vermischt (Crossover) und verändert (Mutation). Wie stark diese beiden Operationen Einfluss nehmen wird üblicherweise vor der Ausführung des Algorithmus festgelegt.

### Repräsentation von Individuen

Die Informationen können auf unterschiedliche Art in dem Individuum abgelegt werden. Eine Möglichkeit ist die lineare Repräsentation. Hierbei werden einzelne Parameter als Bit–String kodiert. So lassen sich zum Beispiel zehn Zahlenwerte, die sich im Bereich von \[0-255\] liegen mit insgesamt 80 Bits kodieren. Für jeden einzelnen Wert werden schließlich 8 Bits benötigt. Die lineare Repräsentation eines solchen Individuums würde wie in Abbildung <a href="#bitstring" data-reference-type="ref" data-reference="bitstring">[bitstring]</a> aussehen.

`[1]``[2]``[3]``[4]``[5]``[6]``[7]``[8]``[...]``[79]``[80]`

Es handelt sich um eine Folge von 80 Bits, die als Ganzes das Genom und damit die Gesamtheit der Erbanlagen eines virtuellen Lebewesens darstellen.

### Selektionsverfahren

Die Selektion eines Individuums wird anhand des Fitnesswertes durchgeführt. Hierzu gibt es unterschiedliche Mechanismen die im folgenden kurz aufgeführt werden. Die Werte in Klammern geben den entsprechenden Parameter in der Konfigurationsdatei an. In Experimenten kann die Auswahl eines anderen Selektionsverfahrens zu besseren Ergebnissen bzw. schneller zu einer Lösung führen.

#### Rang Selektion (RANK)

Bei diesem Mechanismus wird jeweils immer das beste Individuum der Population ausgewählt. Es kommt demnach zu keiner Mischung unterschiedlicher Erbinformationen.

#### Roulette–Rad Selektion (ROULETTE)

Diese Selektion basiert darauf, dass die Individuen proportional zu ihrer Fitness ausgewählt werden. Die Selektionswahrscheinlichkeit $$p(i)$$ eines Individuums $$i$$ berechnet sich hier folgendermaßen: $$p(i)=\frac{fitness(i)}{\sum_{j=1}^{|Population|}fitness(j)}$$

#### Tournament Selektion (TOURNAMENT)

Hier werden aus der Population zufällig eine bestimmte Anzahl von Individuen ausgewählt. Diese treten nun gegeneinander in einem Turnier an, bei welchem jeweils das Individuum gewinnt, welches die größte Fitness hat.

#### Uniforme Selektion (UNIFORM)

Dieser Selektionsmechanismus basiert nur auf Zufall. Jedes Individuum wird mit der selben Wahrscheinlichkeit ausgewählt.

#### Stochastische Rest–Auswahl (SRS)

Diese Selektion verwendet einen zweistufigen Mechanismus. Zuerst wird die erwartete Anzahl der Nachkommen von jedem Individuum berechnet. Der ganzzahlige Bestandteil dieses Ergebnisses ist die Anzahl der Plätze in einer temporären Population, die dieses Individuum sicher belegt. Die verbleibenden Positionen dieser Population werden nun von einem Individuum mit einer Wahrscheinlichkeit belegt, die dem fraktionalen Bestandteil der zuvor Berechneten Nachkommenzahl entspricht. Errechnet sich z.B. für ein Individuum $$1,4$$, so bekommt es einen Platz in der temporären Population und mit 40% Wahrscheinlichkeit einen weiteren. Im zweiten Schritt wird aus der temporären Population mittels Uniformer Selektion ein Individuum ausgewählt.

#### Deterministische Auswahl (DS)

Wie bei der Stochastischen Rest–Auswahl werden zuerst die zu erwartenden Nachkommen jedes Individuums berechnet. Die übrigen Plätze der temporären Population werden jedoch mit den Individuen gefüllt, die den höchsten fraktionalen Bestandteil bei dieser Nachkommenzahl haben. Die endgültige Selektion wird auch hier wieder uniform auf der temporären Population durchgeführt.

### Crossover und Mutation

Sobald mit den oben genannten Selektionsmechanismen zwei Individuen selektiert wurden, kommt es zu einer virtuellen Fortpflanzung. Ziel davon ist es, die Informationen der beiden "Eltern" zu mischen. Dies geschieht durch die so genannte Crossover Operation. Dabei werden die Zahlenfolgen, welche die Individuen repräsentieren mit einer bestimmten Wahrscheinlichkeit an mehreren zufälligen Positionen zerschnitten. Die einzelnen, jeweils gleich langen Teilstücke werden im weiteren Verlauf zwischen den Individuen ausgetauscht. Eine weitere Operation, die das Informationsmaterial von Individuen variieren kann, ist die Mutation. Diese wird ebenfalls mit einer bestimmten Wahrscheinlichkeit durchgeführt und ändert einen an einer zufälligen Position auf der Zahlenfolge einen Wert in einen anderen.

## Shader Programme

Shader sind kurze Programme, welche entweder in Assembler oder einer Hochsprache (Cg[^1] (Corporation 2003), GLSL) geschrieben werden. Sie können in der GPU (graphics processing unit) moderner Grafikkarten ausgeführt werden und haben den Vorteil, dass der Prozessor des PCs bei Geometrie– und Pixelberechnungen entlastet wird.

### Vertex Shader

Jede 3D Szene besteht aus einer Anzahl von Vektoren. Sie werden vor ihrer Darstellung an die Grafikkarte übermittelt. Das ist der Zeitpunkt an dem die Vertex Shader Programme zum Einsatz kommen. Diese kleinen Programme nehmen direkten Einfluss auf die Daten, die einem Vektor zugeordnet sind. Das können beispielsweise seine Koordinaten, sein Farbwert, Normalenvektor oder Texturkoordinaten sein.

Basierend auf einem begrenzten Befehlssatz werden im Shader Programm Berechnungen ausgeführt. So ist es beispielsweise möglich, die Position oder Gestalt eines Objektes zu ändern. Oder Beleuchtungsberechnungen basierend auf dem Normalenvektor, Lichtvektor, Kameravektor und den Materialeigenschaften der Oberfläche durchzuführen.

Vertex Shader sind allerdings nicht grenzenlos leistungsfähig. Je nach Anzahl der Vektoren bzw. Performanz der GPU kann die Verwendung von komplexen Algorithmen schnell zu einem Leistungseinbruch führen. Zudem ist die Anzahl der Befehle, welche in einem Shader Programm verarbeitet werden können begrenzt. Bei älteren Grafikkarten 128, in neueren 256. In der nächsten Grafikkartengeneration wird diese Limitierung zwar nahezu wegfallen, doch gerade bei Berechnungen von mehr als 256 Befehlen pro Vektor werden sich komplexe Szenen kaum in Echtzeit ausführen lassen.

### Pixel Shader

Nachdem der Vertex Shader seine Algorithmen ausgeführt hat und von der Grafikkarte einige weitere Operationen ausgeführt wurden (Clipping, Rasterization,…), kommt der Pixel Shader zum Einsatz.

Dieser führt nun basierend auf den Ergebnisdaten des Vertex Shaders Operationen auf Texturen und Farbwerten durch. Mit Pixel Shadern lässt sich beispielsweise die Texturierung von Objekten beschleunigen. Ein weiteres Anwendungsgebiet ist das Bumpmapping. Dort wird eine komplexe Oberflächenbeschaffenheit, welche als dreidimensonales Modell zu viele Vektoren benötigen würde, mittels Texturen simuliert.

In Abbildung <a href="#fig:shader1" data-reference-type="ref" data-reference="fig:shader1">1</a> und <a href="#fig:shader2" data-reference-type="ref" data-reference="fig:shader2">2</a> ist zu sehen, was mit Shadern möglich ist. Gerade aufwändige Berechnungen wie das Verhalten von Licht in Glaskörpern lassen sich sehr schnell und einfach durchführen. Als eindrucksvolle Präsentation für die Anwendung der Shadertechnik ist hier die Abbildung <a href="#fig:shader3" data-reference-type="ref" data-reference="fig:shader3">3</a> aufgenommen. Sie demonstriert den aktuellen Stand der Technik, bei welchem die Darstellung von realistischen Haaren bzw. komplexe Obeflächenstrukturen wie Haut oder Leder problemlos möglich ist.

Die Screenshots stammen aus Demos von Nvidia die frei im Internet[^2][^3] verfügbar sind.

<figure>
<img src="assets/img/shot_bunny.png" id="fig:shader1" alt="Shader zur Simulation von Glaskörpern (Refraktion, Reflexion)" />
<figcaption aria-hidden="true">Shader zur Simulation von Glaskörpern (Refraktion, Reflexion)</figcaption>
</figure>

<figure>
<img src="assets/img/shot_fog.png" id="fig:shader2" alt="Volumetrischer Nebel" />
<figcaption aria-hidden="true">Volumetrischer Nebel</figcaption>
</figure>

<figure>
<img src="assets/img/shot_dusk.png" id="fig:shader3" alt="&quot;Dusk&quot; Demo von Nvidia" />
<figcaption aria-hidden="true">"Dusk" Demo von Nvidia</figcaption>
</figure>

## Shader–Hochsprache Cg

Die GPUs, welche die oben beschriebenen Shader ausführen, werden mittels einer Assembler ähnlichen Sprache programmiert. Nvidia, neben ATI einer der renommierten Grafikkartenhersteller, hat jedoch bald nach Einführung der ersten programmierbaren Karten eine Hochsprache eingeführt. Diese nennt sich Cg (C für Grafik) und ist dem echten C sehr ähnlich.

Ein großer Vorteil von Cg ist, dass hiermit erstellte Programme immer auf die gerade verwendete Grafikkarte optimiert werden. Die Cg–Bibliothek kann in OpenGL Programme eingebunden werden und übersetzt den Quellcode zur Laufzeit für die vorhandene API (in diesem Fall OpenGL) und die verwendete Grafikkarte. Man muss deshalb bei einer neuen Hardwaregeneration lediglich die Cg–Bibliothek austauschen, um deren Technologien nutzen zu können.

### Beispiel – Beleuchtungsshader

Im Folgenden soll kurz ein Vertex Shader, der in Cg geschrieben ist vorgestellt werden. Das Beispiel von Nvidia ist im Cg Toolkit enthalten (**simple.cg**).

```
// define inputs from application
struct appin {
  float4 Position     : POSITION;
  float4 Normal       : NORMAL;
};

// define outputs from vertex shader
struct vertout {
  float4 HPosition    : POSITION;
  float4 Color0       : COLOR0;
};

vertout main(appin IN, uniform float4x4 ModelViewProj,
  uniform float4x4 ModelViewIT, uniform float4 LightVec) {
  
  vertout OUT;

  // transform vertex position into homogenous clip-space
  OUT.HPosition = mul(ModelViewProj, IN.Position);

  // transform normal from model-space to view-space
  float3 normalVec = normalize(mul(ModelViewIT, IN.Normal).xyz);

  // store normalized light vector
  float3 lightVec = normalize(LightVec.xyz);

  // calculate half angle vector     
  float3 eyeVec = float3(0.0, 0.0, 1.0);
  float3 halfVec = normalize(lightVec + eyeVec);

  // calculate diffuse component
  float diffuse = dot(normalVec, lightVec);

  // calculate specular component
  float specular = dot(normalVec, halfVec);

  // The lit() function is a handy function 
  // in the standard library that 
  // can be used to accelerate your lighting calculations. 
  // This function return a vector containing these values:
  // ->result.x = 1.0;  
  // ->result.y = max(diffuse, 0);
  // ->result.z = if (result.y > 0.0) then pow(specular, 32) 
  //              else 0.0
  // ->result.w = 1.0;

  // Use the lit function to compute lighting vector from diffuse
  // and specular values
  float4 lighting = lit(diffuse, specular, 32);

  // blue diffuse material
  float3 diffuseMaterial = float3(0.0, 0.0, 1.0);

  // white specular material
  float3 specularMaterial = float3(1.0, 1.0, 1.0);

  // combine diffuse and specular contributions and 
  // output final vertex color
  OUT.Color0.rgb = 
    lighting.y * diffuseMaterial + lighting.z * specularMaterial;
  OUT.Color0.a = 1.0;

  return OUT;
}
```

Durch die Kommentare und mit Kenntnissen der Sprache C(++) oder auch Java, lässt sich das obige Programm gut verstehen.

In der Datenstruktur `appin` werden die Vektordaten von der Anwendung übermittelt. Die Semantik–Schlüsselwörter `POSITION` und `NORMAL` machen dem Cg Compiler verständlich, welche Komponente eines Vektors in der jeweiligen Variablen gespeichert ist. Die Struktur `vertout` ist nach dem gleichen Schema definiert. Hier handelt es sich jedoch um die Daten, die der Vertex Shader an die Grafikkarte weiter gibt.

In der Methode `main()` finden die eigentlichen Berechnungen statt. Als Argumente dieser Einstiegsprozedur können beliebig andere Variablen definiert werden (z.B. `ModelViewProj`). Im OpenGL Programm müssen diese, im Gegensatz zu den vordefinierten Werten wie Position, Normalenvektor,…, explizit an das Cg Programm übergeben werden.

Spätestens am Ende Ende von `main()`,ist es erforderlich, dass die Ausgabeparameter (definiert in `vertout`) einen Wert zugewiesen bekommen. Der Variablen `OUT.HPosition` wird gleich zu Beginn ein Wert zugewiesen, weil bei Lichtberechnungen die Position nicht verändert wird. Einzig die Matrizenmultiplikation zur Transformation der Modell– in die Clipping–Koordinaten ist für jeden Vertex Shader zwingend erforderlich.

Im weiteren Verlauf des Shaders wird der Farbwert berechnet. Dieser ergibt sich anhand des Normalenvektors, des Lichtvektors und weiteren Parametern. Für eine ausführliche Erklärung der Cg Shader Programmierung sei an dieser Stelle auf die Anleitung des Cg Toolkit(Corporation 2003) verwiesen.

# Evolution von Vertex– und Pixel Shadern

Im Folgenden soll die Frage geklärt werden, wie sich diese beiden Technologien verbinden lassen. Für den Evolutionären Algorithmus wird eine spezielle Darstellung des Individuums benötigt. Andererseits ist diese Darstellung grundsätzlich nicht in einer Form, die direkt als Pixel– oder Vertex Shader verwenden werden kann. Im Folgenden geht es um die Repräsentation eines Individuums und dessen Konvertierung in ein lauffähiges Programm.

Weiterhin ist die Art, auf welche der Benutzer die Individuen bewertet, festzulegen. Er muss in den Ablauf des genetischen Algorithmus eingreifen und hiermit die sonst übliche Fitnessfunktion ersetzten können.

## Repräsentation eines Programms als Individuum

Obwohl es durchaus Programmpakete für die Evolution von Algorithmen und Programmen (z.B. lilgp[^4]) gibt, ist die Entscheidung in diesem Fall auf eine lineare Repräsentation gefallen.

Diese wird aus eine Folge von Integerwerten bestehen, welche bei der Evolution nicht auf die einzelnen Bits herunter gebrochen werden. Crossover wird demnach nur an den Grenzen von ganzen Zahlen (z.B. alle 8 Bit) durchgeführt. Die Mutationen hat ebenfalls nur Einfluss auf Integer Werte.

Eine lineare Repräsentation ist in diesem Fall ausreichend, da auf die Verwendung von Schleifen bzw. Konditionen in den Shader Programmen zugunsten der Stabilität verzichtet wird. Es soll nicht vorkommen, dass die Grafikkarte bei der Ausführung des Effekts in einer Endlosschleife stecken bleibt. Zudem unterstützen nicht alle Grafikkarten diese Features.

### Integerfolgen werden zum Programm

Wie können aber aus den Individuen bzw. Zahlenfolgen Programme entstehen? Die Idee hierbei ist folgende. Jede Programmiersprache besteht aus einer endlichen Menge von möglichen Befehlen und jedes Programm aus einer bestimmten Anzahl von Variablen.

Es ist somit möglich, jedem Befehl und jeder Variablen eine Zahl zuzuordnen und umgekehrt. Existiert so eine Folge aus Ganzzahlen und die vorher genannten Mengen, lässt sich der ersten Zahl genau ein Befehl zuordnen. Von diesem ist bekannt wie viele Parameter benötigt werden(z.B. Summe $$a=b+c$$, 3 Parameter). Somit kann der Operator durch auffüllen mit den nächsten drei Zahlen, interpretiert als Variablen, vervollständigt werden.

### Beispiel – Erzeugung einer Befehlsfolge aus einem Individuum:

In Tabelle <a href="#tab:befehlvars" data-reference-type="ref" data-reference="tab:befehlvars">1</a> ist eine mögliche Befehls und Variablenmenge abgebildet. Hier werden die drei Operationen Addition, Multiplikation und Sinus definiert. Zudem sind vier Fließkommazahlen als Variablen angegeben. Diese Elemente werden von oben nach unten durchnummeriert. Hier ist z.B. der erste Befehl `%1 = %2 + %3;` (Position 0) bzw. die zweite Variable `float b = 0.2f;`(Position 1) und so fort.

Ein mögliches Individuum ist in Abbildung <a href="#fig:indbsp1" data-reference-type="ref" data-reference="fig:indbsp1">[fig:indbsp1]</a> zu sehen. Zur Übersetzung dieser Zahlenfolge in einen Shader wird nun der erste Wert gelesen und als Operator interpretiert. In diesem Fall steht eine Eins, d.h. der erste zu erzeugende Befehl ist der, welcher an Position eins in der Befehlstabelle steht, `float b = 0.2f;`. Durch die mit `%[Ziffer]` markierten Platzhalter für Variablen ist klar, dass drei Parameter erforderlich sind, um hier einen gültigen Ausdruck zu erzeugen. Demnach werden die nächsten drei Werte als Variablen interpretiert und an die entsprechenden Stellen im Befehl eingesetzt. Die komplette Abarbeitung des Individuums ist in Tabelle <a href="#tab:abarbeitung" data-reference-type="ref" data-reference="tab:abarbeitung">2</a> verdeutlicht.

<div id="tab:befehlvars">

| Zähler | Befehle           | Variablen         |
|:------:|:------------------|:------------------|
|   0    | `%1 = %2 + %3;`   | `float a = 0.5f;` |
|   1    | `%1 = %2 * %3;`   | `float b = 0.2f;` |
|   2    | `%1 = sin( %2 );` | `float c = 1.2f;` |
|   3    |                   | `float d = 8.5f`  |

Beispiel einer Befehls und Variablenmenge

</div>

`[1]``[2]``[8]``[0]``[3]``[6]``[10]`

<div id="tab:abarbeitung">

| Eingabe | interpretiert als | Wert            | bisheriger Befehlsstring | Anmerkung                                                  |
|:-------:|:------------------|:----------------|:-------------------------|:-----------------------------------------------------------|
|    1    | Befehl 1          | `%1 = %2 * %3;` | `%1 = %2 * %3;`          | drei Variablen erforderlich                                |
|    2    | Variable 2        | `c`             | `c = %2 * %3;`           |                                                            |
|    8    | Variable 0        | `a`             | `c = a * %3;`            | $$8\bmod4=0$$                                   |
|    0    | Variable 0        | `a`             | `c = a * a;`             | Befehl ist abgearbeitet                                    |
|    3    | Befehl 0          | `%1 = %2 + %3;` | `ABBRUCH`                | drei Variariablen erforderlich, aber nur zwei Zahlen übrig |

Abbarbeitung des Beispielindividuums 1

</div>

#### 

Wie sich in dem obigen Beispiel gezeigt hat, ist es möglich auf diese Weise eine Zahlenreihe auf eine Befehlsfolge abzubilden. Es ist zu beachten, dass Zahlen, welche größer als die Mächtigkeit der jeweiligen Menge sind, durch Modulo begrenzt werden, um nicht über die Grenzen der Menge zu überschreiten.

Um einen Shader mit einer bestimmten Funktionalität zu erzeugten, macht ein so kurzes Individuum wie in dem Beispiel wenig Sinn. Deshalb kann die Länge, der durch die Software erzeugten Individuen, über die Konfigurationsdatei angepasst werden (siehe Kapitel <a href="#pos:settings" data-reference-type="ref" data-reference="pos:settings">6.2.1</a>). Je größer die Individuen sind, desto längere Befehlsfolgen können entstehen.

### Wieviel Parameter braucht ein Befehl

Ein letzter Punkt der bei der Umwandlung von Zahlenreihen in ein Programmfragment noch zu bedenken ist, ist die Anzahl der Parameter, die für einen Befehl eingelesen werden sollen. Eine Möglichkeit ist für jeden Befehl nur so viele Parameter einzulesen wie dieser benötigt. Die oben definierte Sinus Funktion (`%1 = sin( %2 );`) benötigt genau zwei Parameter, während die Addition drei benötigt.

Das Problem bei dieser Methode ist jedoch, dass kleine Zahlenänderungen im Laufe der Evolution unter Umständen sehr unterschiedliche Befehlsfolgen erzeugen. Angenommen vor dem Evolutionsschritt wurde eine Zahl als Sinus interpretiert und die folgenden zwei Werte als Parameter. Nach dem Crossover und der Mutation hat sich die erste Zahl verändert und steht jetzt für den Befehl Addition. Da diese einen Parameter zusätzlich benötigt, verschiebt sich alles Folgende. Was vorher als Befehl interpretiert wurde, wird zum Parameter und umgekehrt.

Aus diesem Grund sollte es möglich sein, für jeden Befehl die selbe Anzahl von Parametern einzulesen. Egal ob dieser alle benötigt oder nicht. Dazu muss nur die maximale Anzahl an Parametern, welche in der Befehlsmenge benötigt wird ermittelt werden. Im obigen Beispiel würde dies dazu führen, dass auch für die Sinus Funktion drei Parameter eingelesen werden. Es werden aber nur die ersten beiden verwendet. Die Wahl der Interpretationsmethode ist jedoch nicht fest vorgeschrieben. Sie lässt sich im Programm schalten.

## Erzeugung eines gültigen Cg Programms

Im vorherigen Abschnitt wurde gezeigt, wie sich ein Individuum als Folge von Befehlen interpretieren lässt. Leider ist dies noch kein lauffähiges gültiges Cg Programm. Dieses muss einen bestimmten Aufbau haben (siehe Kapitel <a href="#pos:cg" data-reference-type="ref" data-reference="pos:cg">2.3</a>), damit es von der Grafikkarte ausgeführt wird.

Um die vorher erzeugte Befehlsfolge als Shader ausführen zu können, ist es notwendig sie in ein bereits vorhandenes Grundgerüst eines Cg Programms einzubetten. Das wird mit einer Templatedatei realisieren. Diese enthält den grundsätzlichen Programmaufbau und zusätzlich eine Markierung (`%GENERATED_SHADER%`), an welcher das durch das Individuum repräsentierte Programmfragment eingefügt wird.

### Beispiel – Template Cg Datei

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

## Definition der Befehle und Variablen

Um die Befehls und Variablenmenge festzulegen werden XML Dateien verwendet. Dies ist sinnvoll, um sich nicht auf auf den Syntax einer bestimmten Programmiersprache wie z.B. Cg festlegen zu müssen. Es sollte ohne weiteres möglich sein, Shader in anderen Sprachen zu erzeugen bzw. Experimente mit unterschiedlichen Befehlssätzen durchzuführen. Der exakte Umgang mit diesen Dateien ist im Anhang (siehe Kapitel <a href="#pos:config" data-reference-type="ref" data-reference="pos:config">6.2.2</a>) beschrieben.

Bei der Variablendefinition ist es bei Cg wichtig, Ausgabeparameter gesondert zu behandeln. Diese sollten nur am Ende des Programms einen Wert zugewiesen bekommen und dürfen auch nicht auf der rechten Seite einer Zuweisung stehen. Deshalb hat die Konfigurationsdatei für die Parametermenge einen Qualifier, der die Unterscheidung von normale Variablen (unmarkiert) und Ausgabeparamter (OUT) möglich macht. Um die letztgenannten in die Evolution zu integrieren, werden von dem Individuum so viele Werte aufgespart, wie es Ausgabeparameter gibt.

### Beispiel – Zuweisung der Ausgabeparameter:

In Tabelle <a href="#tab:befehlvars2" data-reference-type="ref" data-reference="tab:befehlvars2">3</a> ist wieder eine Befehls und Variablenmenge abgebildet. Im Unterschied zum vorherigen Beispiel (siehe Kapitel <a href="#pos:example1" data-reference-type="ref" data-reference="pos:example1">3.1.2</a>) besitzen hier zwei Variablen (`OUT.postion`, `OUT.color`) die Markierung `OUT`. Die zur Evolution verwendbare Variablenemenge besteht nur aus den ersten beiden Parametern, Ausgabevariablen werden vorerst nicht berücksichtigt. Die Umwandlung findet auf die gleiche Weise wie im ersten Beispiel statt. Das Beipielindividuum ist in Abbildung <a href="#fig:indbsp2" data-reference-type="ref" data-reference="fig:indbsp2">[fig:indbsp2]</a> zu sehen. Der Unterschied liegt am Ende der Abarbeitung und ist in Tabelle <a href="#tab:abarbeitung2" data-reference-type="ref" data-reference="tab:abarbeitung2">4</a> aufgezeigt. Die letzten zwei Werte werden als Variablen interpretiert. Diese werden den Ausgabeparametern zugewiesen. Das entstehende Programmfragment ist in Listing <a href="#lst:fragment" data-reference-type="ref" data-reference="lst:fragment">[lst:fragment]</a> zu sehen.

<div id="tab:befehlvars2">

| Zähler | Befehle           | Variablen                             |
|:------:|:------------------|:--------------------------------------|
|   0    | `%1 = %2 + %3;`   | `float4 a = (1.0f, 0.5f, 1.6f, 1.0);` |
|   1    | `%1 = %2 * %3;`   | `float4 b = (0.0f, 1.6f, 0.2f, 1.0);` |
|   2    | `%1 = sin( %2 );` | `float4 OUT.position; OUT`            |
|   3    |                   | `float4 OUT.color; OUT`               |

Beispiel einer Befehls und Variablenmenge mit Ausgabeparametern

</div>

`[3]``[4]``[2]``[5]``[2]``[1]`

```
float4 a = (1.0f, 0.5f, 1.6f, 1.0);
float4 b = (0.0f, 1.6f, 0.2f, 1.0);
a = a + b;
OUT.position = a;
OUT.color = b;
```

<div id="tab:abarbeitung2">

| Eingabe | interpretiert als | Wert            | bisheriger Befehlsstring | Anmerkung                                                                                        |
|:-------:|:------------------|:----------------|:-------------------------|:-------------------------------------------------------------------------------------------------|
|    3    | Befehl 0          | `%1 = %2 + %3;` | `%1 = %2 * %3;`          | drei Variablen erforderlich, $$3\bmod3=0$$                                            |
|    4    | Variable 0        | `a`             | `a = %2 + %3;`           | $$4\bmod2=0$$                                                                         |
|    2    | Variable 0        | `a`             | `a = a + %3;`            | $$2\bmod2=0$$                                                                         |
|    5    | Variable 1        | `b`             | `a = a + b;`             | Befehl ist abgearbeitet                                                                          |
|    2    | Variable 0        | `a`             | `OUT.position = a;`      | die letzten beiden Werte werden für die Zuweisung einer Variablen auf die Ausgabewerte benötigt. |
|    1    | Variable 1        | `b`             | `OUT.color = b;`         |                                                                                                  |

Abbarbeitung des Beispielindividuums 2 mit Ausgabeparameterzuweisung

</div>

## Initialisierung und Fitnessbewertung

Zu Beginn der Evolution werden lineare Repräsentationen der Individuen erzeugt. Jedes Gen, in diesem Fall jede Integer Ganzzahl, wird in diesem Punkt zufällig initialisiert. Die erste Fitnessbewertung darf während der Iniitalisierung jedoch noch nicht durchgeführt werden. Vor einer Bewertung müssen die Shader erzeugt und dem Benutzer präsentiert werden.

Dieser kann nun jedem Effekt, den er herausstellen will mit einem Fitnesswert versehen. Es müssen nie alle dargestellten Vertex– bzw. Pixel Shader bewertet werden. Gerade wenn Programme nicht ausführbar sind, sollten sie nicht in den Evolutionsprozess geraten.

Die Fitnesswerte werden an den genetischen Algorithmus weitergereicht und der erste Evolutionsschritt wird ausgeführt. Die Individuen der Population werden hierbei selektiert, gekreuzt und mutiert. Das führt zu einer neuen Generation. Diese wird wieder in Programme übersetzt und dargestellt. Die erneute Bewertung durch den Benutzer leitet den nächsten Evolutionsschritt ein.

Folgendes ist bei der Verwendung von GAlib für die Evolution zu beachten. Üblicherweise erfolgt direkt nach der Initalisierung oder einem Evolutionsschritt die Fitnessbewertung der Population. Um das zu verhindern, müssen die entsprechenden Stellen im Quellcode angepasst werden. Die Auswertung der Fitnesswerte darf erst direkt vor dem Evolutionsschritt stattfinden. Schließlich liegt erst zu diesem Zeitpunkt eine Bewertung vom Benutzer vor.

# Experimente

In diesem Teil werden einige durchgeführte Experimente vorgestellt. Zum besseren Verständnis der Konfigurationsdateien und Parameter, sei an dieser Stelle auf Kapitel <a href="#pos:konfigurationsdateien" data-reference-type="ref" data-reference="pos:konfigurationsdateien">6.2</a> verwiesen.

## Evolution eines Beleuchtungs Vertex Shaders

<figure>
<img src="assets/img/shot_lighting.png" id="fig:shot_lighting" alt="Beleuchtungs Shader" />
<figcaption aria-hidden="true">Beleuchtungs Shader</figcaption>
</figure>

Die folgenden Experimente lassen sich nachvollziehen, indem die Parameter der Datei settings.cfg wie folgt angepasst werden.

```
vertex_shader [EVOLVE]
vertex_shader_config_dir ../config/vertShader_lighting
pixel_shader ../config/pixShader/ps_default.cg
```

Das Konfigurationsverzeichnis für den Vertex Shader ist **vertShader_lighting**. Als Pixel Shader wird **pixShader/ps_default.cg** verwendet. Dieser reicht nur den Farbwert durch. Abbildung <a href="#fig:shot_lighting" data-reference-type="ref" data-reference="fig:shot_lighting">4</a> zeigt, wie der Shader bei mit einem Individuum der Länge Null aussieht. In dem Fall wird überhaupt kein generierter Programmcode eingefügt. Das Resultat ist die Darstellung eines beleuchteten dreidimensionalen Objektes.

Folgende Konfigurationsdateien werden für diese Experiment verwendet.

``` xml
<?xml version="1.0" standalone="yes"?>
<parameters>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>v.xyz</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>normalVec.xyz</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>eyeVec</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>halfVec</variable>
  </parameter>
  <parameter>
    <init>float3( 0.2, 0.2, 1.0 );</init>
    <type>float3</type>
    <variable>diffuseMaterial</variable>
  </parameter>
  <parameter>
    <init>float3( .5, .5, 1.0 );</init>
    <type>float3</type>
    <variable>specularMaterial</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float</type>
    <variable>animator</variable>
  </parameter>
</parameters>
```

``` xml
<?xml version="1.0" standalone="yes"?>
<operators>
  <operator>
    <name>Mov</name>
    <syntax>
      <command>%1 = %2;</command>
    </syntax>
  </operator>
  <operator>
    <name>Add</name>
    <syntax>
      <command>%1 += %2;</command>
    </syntax>
  </operator>
  <operator>
    <name>Sub</name>
    <syntax>
      <command>%1 -= %2;</command>
    </syntax>
  </operator>
  <operator>
    <name>Mul</name>
    <syntax>
      <command>%1 *= %2;</command>
    </syntax>
  </operator>
  <operator>
    <name>Sin</name>
    <syntax>
      <command>%1 = sin( %1*animator );</command>
    </syntax>
  </operator>
</operators>
```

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
  float4 texcoord0 : TEXCOORD0;
  float4 texcoord1 : TEXCOORD1;
};

vertout main( appin IN, uniform float4x4 modelViewProj,
  uniform float4x4 modelViewInverse, uniform float animator ) { 
  vertout OUT; 
  float4 v = IN.position; 
  float3 normalVec = 
    normalize( mul( modelViewInverse, IN.normal ).xyz );
  float3 lightVec = normalize( float3( 0.0, 0.3, 0.5 ) );
  float3 eyeVec = float3( 0.0, 0.0, 1.0 );
  float3 halfVec = normalize( lightVec + eyeVec );
  float diffuse = dot( normalVec, lightVec );
  float specular = dot( normalVec, halfVec );
  float4 lighting = lit( diffuse, specular, 32 );
  v = mul( modelViewProj, v );
  OUT.position = v;
  OUT.texcoord0 = IN.texcoord0;
  OUT.texcoord1 = IN.texcoord0;
  
  %GENERATED_SHADER%
  
  float3 ambient = float3( 0.0, 0.0, 0.0 );
  OUT.color0.rgb = ambient+lighting.y * diffuseMaterial + 
    lighting.z * specularMaterial;
  OUT.color0.a = 1.0f;

  return OUT;
}
```

Anhand der Position der Marke `%GENERATED_SHADERS%` in der Datei template.cg, ist zu sehen, dass hier durch die Evolution lediglich der Ausgabeparameter Farbe beeinflusst wird. Alle anderen Parameter bekommen ihren Wert bereits vorher zugewiesen und sind auch nicht in der parameters.xml definiert.

Als Parameter werden fast nur Werte verwendet, die bereits im Template deklariert wurden. Deswegen ist bei `halfVec` oder `eyeVec` auch `NONE` als Initialwert angegeben. Bei der Variablen `animator` handelt es sich um eine Laufvariable im Hauptprogramm, deren Wert sich zwischen 0 und 360 bewegt. Die einzigen zusätzlich definierten Parameter sind zwei Farbvektoren für die Materialeigenschaften (`diffuseMaterial`, `specularMaterial`). Sie sind für das Blau in Abbildung <a href="#fig:shot_lighting" data-reference-type="ref" data-reference="fig:shot_lighting">4</a> verantwortlich.

### Experimente mit einer Fläche

Das erste Objekt, mit dem experimentiert werden soll, ist ein einfaches Rechteck. Damit der Vertex Shader genügend Vektoren zum bearbeiten hat, besteht das Objekt nicht nur aus den vier Eckpunkten. Es ist in viele kleine Kacheln aufgeteilt. Das Rechteck setzt sich deshalb aus 760 Vektoren zusammen.

<figure>
<img src="assets/img/shot_lighting_planeinit.png" id="fig:shot_lighting_planeinit" alt="Initialpopulation" />
<figcaption aria-hidden="true">Initialpopulation</figcaption>
</figure>

<figure>
<img src="assets/img/shot_lighting_streifenmuster.png" id="fig:shot_lighting_streifenmuster" alt="Streifenmuster" />
<figcaption aria-hidden="true">Streifenmuster</figcaption>
</figure>

Der Screenshot in Abbildung <a href="#fig:shot_lighting_planeinit" data-reference-type="ref" data-reference="fig:shot_lighting_planeinit">5</a>, ist nach der Initialisierung einer Population aus 20 Individuen mit der Länge 40 entstanden. Hier sind, wie zu erwarten, verschiedenfarbige Flächen zu sehen. Die relativ große Anzahl an blau eingefärbten Objekten kommt daher, dass diese Farbe als Parameter definiert ist. Aufgrund der im Template vorher durchgeführten Lichtberechnungen, lässt sich bei vielen Individuen ein korrektes Beleuchtungsverhalten beobachten. D.h. wenn die Oberfläche vom Licht weggedreht dreht, erscheint sie dunkler.

Einige der Shader werden so stark verändert, dass entweder anderer Farbwerte und Muster entstehen oder das Beleuchtungsmodell nicht mehr korrekt ist. Manche der generierten Prgramme lassen sich gar nicht ausführen. Das äußert sich in der komplett weißen Farbe. Leider gibt die Cg Runtime in diesem Fall kein Feedback darüber, weshalb das Laden fehlschlägt. Wahrscheinlich überschreiten solche Programme das maximale Befehlslimit der Grafikkarte.

Eine Bewertung des dritte Shaders in der zweiten Zeile mit einer hohen Fitnesswert, führt zu einer verstärkte Ausprägung des Streifenmusters. Ein Teil der daraus entstandenen Folgepopulation ist in Abbildung <a href="#fig:shot_lighting_streifenmuster" data-reference-type="ref" data-reference="fig:shot_lighting_streifenmuster">6</a> zu sehen.

Bei diesem Experiment wird bereits deutlich, dass die Ausprägung eines bestimmten Merkmals möglich ist. Ganz nach der Theorie der Evolutionären Algorithmen, führt eine ständige hohe Bewertung von Individuen, die beispielsweise rote Fläche erzeugen, zu einer Population rötlicher Shader. Auch Muster lassen sich sehr gut in eine Folgegeneration vererben.

### Evolutionen von Materialeigenschaften

Am Beispiel des mittlerweile bereits bekannten Hase, wird im Folgenden eine bestimmte Materialeigenschaft durch Evolution ausgeprägt. Ein Material kennzeichnet sich durch sein Verhalten bei auftreffendem Licht. Je nach Beschaffenheit einer Oberfläche, werden Lichtstrahlen unterschiedlich stark reflektiert.

Glatte Flächen kennzeichnen sich durch Glanzpunkte in der Farbe des Lichtes, die durch eine gerichtete Reflexion zustande kommen. Im Gegensatz dazu reflektiert ein raues Material die eintreffenden Lichtstrahlen ungerichtet (diffus).

Wie in Abbildung <a href="#fig:shot_lighting" data-reference-type="ref" data-reference="fig:shot_lighting">4</a> zu sehen ist, simuliert die Grundeinstellung des Beleuchtungs Shaders ein Material zwischen diesen beiden Extremen. Der Hase könnte aus blauem Hartgummi sein.

In Abbildung <a href="#fig:shot_lighting_bunnyhighlight" data-reference-type="ref" data-reference="fig:shot_lighting_bunnyhighlight">7</a> sind Ausschnitte eines Evolutionslaufes zu sehen. Es gelten immer noch die oben angegebenen Parameter. Lediglich die Variable `animator` wurde herausgenommen, um zu vermeiden, dass sich die Materialeigenschaften ständig ändern.

<figure>
<img src="assets/img/shot_lighting_bunnyhighlight.png" id="fig:shot_lighting_bunnyhighlight" alt="Ausprägung von Glanzlichtern" />
<figcaption aria-hidden="true">Ausprägung von Glanzlichtern</figcaption>
</figure>

Hier sind jeweils drei repräsentative Beispiele, aus drei aufeinander folgenden Generationen, abgebildet. Die ersten drei Shader (ganz links), sind in der 10. Generation eines bis dahin eher ungerichteten Prozesses entstanden. An diesem Punkt lassen sich drei unterschiedliche Grundfärbungen und verschieden stark reflektierende Materialien, von matt bis metallisch, erkennen.

Die abgebildete Fitnessbewertung brachte in der Folgegeneration unter anderen die drei mittleren Individuen hervor. Schön ist wird hier deutlich, wie sich die Materialeigenschaften gemischt haben. So hat beispielsweise der türkis/rosafarbene Shader einmal die Glanzlichter übernommen (unterstes Bild in der Mitte) und in einer anderen Abwandlung eine leichten Grünstich erhalten (oberstes Bild in der Mitte). Dieser ist auch in dem blau gefärbten Hasen im Zentrum zu beobachten.

In dem darauf folgenden Evolutionsschritt, hat sich diese Grünfärbung noch weiter durchgesetzt und mit den Glanzlichtern kombiniert. Die Merkmalausprägung war demnach auch in diesem Experiment erfolgreich.

## Evolution eines Glas Vertex Shaders

<figure>
<img src="assets/img/shot_refract.png" id="fig:shot_refract" alt="Glas Shader" />
<figcaption aria-hidden="true">Glas Shader</figcaption>
</figure>

Die folgenden Experimente lassen sich nachvollziehen, indem die Parameter der Datei settings.cfg wie folgt angepasst werden.

```
vertex_shader [EVOLVE]
vertex_shader_config_dir ../config/vertShader_refract
pixel_shader ../config/pixShader_refract/ps_default.cg
```

Das Konfigurationsverzeichnis für den Vertex Shader ist **vertShader_refract**. Der verwendete Pixel Shader ist **pixShader_refract/ps_default.cg**. Dieser bringt die Environment Cube Map [^5], entsprechend der Relexions– und Refraktionsvektoren, auf dem Objekt auf. Abbildung <a href="#fig:shot_refract" data-reference-type="ref" data-reference="fig:shot_refract">8</a> zeigt, wie der Shader mit einem Individuum der Länge Null aussieht.

Der Shader vermittelt den Eindruck, als wäre das dargestellte Objekt aus Glas. Die Umgebung wird reflektiert und erscheint außerdem durch das Objekt optisch gebrochen.

Folgende Konfigurationsdateien werden verwendet um Versuche mit diesem Effekt durchzuführen.

``` xml
<?xml version="1.0" standalone="yes"?>
<parameters>
  <!-- v.xyz, normalVec und eyeToVert siehe Experiment 
       Beleuchtungs Shader-->
  <parameter>
    <init>NONE</init>
    <type>float</type>
    <variable>theta</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>OUT.reflectVec.xyz</variable>
    <access>OUT</access>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>OUT.refractVec.xyz</variable>
    <access>OUT</access>
  </parameter>
    <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>OUT.fresnelTerm.xyz</variable>
    <access>OUT</access>
  </parameter>
</parameters>
```

``` xml
<?xml version="1.0" standalone="yes"?>
<operators>
  <!--Mov, Add, Sub und Mul siehe Experiment Beleuchtungs Shader-->  
  <operator>
    <name>FastFresnel</name>
    <syntax>
      <command>%1 = fast_fresnel(-%2, %3, %4);</command>
    </syntax>
  </operator>
  <operator>
    <name>Refract</name>
    <syntax>
      <command>%1 = refract(%2, %3, %4);</command>
    </syntax>
  </operator>
  <operator>
    <name>Reflect</name>
    <syntax>
      <command>%1 = reflect(%2, %3);</command>
    </syntax>
  </operator>  
</operators>
```

```
struct appin {
  float4 position : POSITION;
  float4 normal : NORMAL;
};

struct vertout {
  float4 position : POSITION;
  float4 fresnelTerm : COLOR0;
  float4 refractVec : TEXCOORD0;
  float4 reflectVec : TEXCOORD1;
};

fixed fast_fresnel( float3 I, float3 N, float3 fresnelValues ) {
    fixed power = fresnelValues.x;
    fixed scale = fresnelValues.y;
    fixed bias = fresnelValues.z;

    return bias + pow(1.0 - dot(I, N), power) * scale;
}

vertout main( appin IN, 
              uniform float4x4 modelViewProj,
              uniform float4x4 modelView,
              uniform float4x4 modelViewInverse ) {
  vertout OUT;
  float theta = 1.05f;
  float4 v = mul(modelViewProj, IN.position); 	
  OUT.position = v;

  // convert the position and normal into appropriate spaces
	float3 eyeToVert = mul(modelView, IN.position).xyz;
	eyeToVert = normalize(eyeToVert);
	
  float3 normalVec = mul(modelViewInverse, IN.normal).xyz;
	normalVec = normalize(normalVec);
  
  %GENERATED_SHADER%
  
	// calculate refraction
	//OUT.refractVec.xyz = refract(eyeToVert, normalVec, theta);
	OUT.refractVec.w = 1;

	// calculate reflection
  //OUT.reflectVec.xyz = reflect(eyeToVert, normalVec);
  OUT.reflectVec.w = 1;

  // calculate fresnel term
  OUT.fresnelTerm = 
    fast_fresnel(-eyeToVert, normalVec, float3(2.0, 2.0, 0.1));
  return OUT;
}
```

Einige Parameter sind die gleichen wie bei dem Beleuchtungs Shader. Zusätzlich hinzugekommen ist der Brechungsfaktor `theta`. Des Weiteren gibt es drei Ausgabeparmeter, die an den Pixel Shader weitergereicht werden. Die Variable `animator` wird in diesem Experiment nicht verwendet.

Die Befehlsmenge ist ebenfalls erweitert. Zusätzlich zu den Standardoperationen wie Addition und Multiplikation, sind noch Funktionen zu Reflexions–, Refraktions– und Fresneltermberechnung definiert.

Dieses Experiment zeigt erste Schwierigkeiten auf. Bei dem Reflexions–/Refraktionsmodell handelt es sich um komplexe Berechnungen. Im Gegensatz zum Beleuchtungsmodell werden zu dem Farbwert zusätzlich zwei Vektoren an den Pixel Shader weitergereicht. Der berechnet, mit Hilfe der Environment Cube Map, jeden Pixelfarbwert.

Wenn die Ausgangsdaten des Vertex Shaders zu stark verfälscht werden, kann das zu Fehlern im Bild führen. Diese zerstören die optische Illusion eines Glaskörpers. Dadurch ist es unwahrscheinlich, dass durch Zufall ein interessanter Effekt entsteht. Die meisten Shader stellen entweder eine Abwandlung des ursprünglichen Glasobjektes oder etwas undefinierbares dar.

<figure>
<img src="assets/img/shot_refract_varianten.png" id="fig:shot_refract_varianten" alt="Varianten des Glas Shaders" />
<figcaption aria-hidden="true">Varianten des Glas Shaders</figcaption>
</figure>

<figure>
<img src="assets/img/shot_refract_einspluseins.png" id="fig:shot_refract_einspluseins" alt="1+1=2 Kombination von Erbmaterial" />
<figcaption aria-hidden="true">1+1=2 Kombination von Erbmaterial</figcaption>
</figure>

In Abbildung <a href="#fig:shot_refract_varianten" data-reference-type="ref" data-reference="fig:shot_refract_varianten">9</a> sind einige entstandenen Shader zu sehen. Der Erste vermittelt dem Betrachter annähernd den Eindruck, als würde er durch eine Weitwinkellinse blicken. Beim Zweiten zeigt sich auch die Ähnlichkeit mit dem Glaskörper. Es sind jedoch, unrealistisch wirkende, Unregelmäßigkeiten vorhanden. Die letzten beiden Effekte lassen sich sehr schwer zuordnen.

Das Merkmale zwischen den Generationen weitergegeben werden, ist trotzdem ein Ergebnis diese Experimentes. In Abbildung <a href="#fig:shot_refract_einspluseins" data-reference-type="ref" data-reference="fig:shot_refract_einspluseins">10</a> ist gut zu beobachten, wie das Erbmaterial zweier Individuen gemischt wird. Der erste Shader ist durch Crossover in den Zweiten integriert worden.

## Evolution eines Glas Pixel Shaders

Die folgenden Experimente lassen sich nachvollziehen indem die Parameter der Datei settings.cfg wie folgt angepasst werden.

```
vertex_shader ../config/vertShader_refract/vs_default.cg
pixel_shader [EVOLVE]
pixel_shader_config_dir ../config/pixShader_refract
```

Das Konfigurationsverzeichnis für den Pixel Shader ist **pixShader_refract**. Als Vertex Shader wird **vertShader_refract/vs_default.cg** verwendet. Dieser berechnet die Relexions– und Brechungsvektoren.

Es handelt sich hierbei um die selben Shader wie im vorherigen Experiment (siehe Abbildung <a href="#fig:shot_refract" data-reference-type="ref" data-reference="fig:shot_refract">8</a>). Der Unterschied besteht darin, dass jetzt Pixel Shader Code evolviert wird. Im Folgenden sind wieder die Listings der Parameter und Templatedateien abgedruckt.

``` xml
<?xml version="1.0" standalone="yes"?>
<parameters>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>refractColor.xyz</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>reflectColor.xyz</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>reflectRefract.xyz</variable>
  </parameter>
  <parameter>
    <init>NONE</init>
    <type>float3</type>
    <variable>OUT.color.xyz</variable>
    <access>OUT</access>
  </parameter>
</parameters>
```

``` xml
<?xml version="1.0" standalone="yes"?>
<operators>
  <!--Mov, Add, Sub und Mul siehe Experiment Beleuchtungs Shader-->  
  <operator>
    <name>Lerp</name>
    <syntax>
      <command>%1 = lerp(%1, %2, %3);</command>
    </syntax>
  </operator>
</operators>  
```

```
struct vertout {
  float4 position : POSITION;
  float4 fresnelTerm : COLOR0;
  float4 refractVec : TEXCOORD0;
  float4 reflectVec : TEXCOORD1;
};

struct pixout {
  float4 color : COLOR;
};

pixout main( vertout IN, uniform samplerCUBE environmentMaps[2] ) {
  pixout OUT;
  float4 refractColor = 
    texCUBE( environmentMaps[0], IN.refractVec ); 
  float4 reflectColor = 
    texCUBE( environmentMaps[1], IN.reflectVec ); 
  float4 reflectRefract = 
    lerp( refractColor, reflectColor, IN.fresnelTerm );

  %GENERATED_SHADER%
  
  OUT.color.a = 1.0f;
  return OUT;
}
```

Die Listings sollten mittlerweile selbsterklärend sein. Bei einem Pixel Shader werden die Berechnungen auf anderen Werten durchgeführt. Das ist anhand der Werte der Parameterdatei deutlich erkennen. Bei den hier definierten Variablen handelt es sich nur um Farbwerte. Der Ausgabeparameter ist auch eine Farbe.

Das Template ist unerwartet kurz. Das liegt vor allem daran, dass sich komplexe Aufgaben wie Environment Cube Mapping in einem Funktionsaufruf ausführen lassen. Bei der Funktion Lerp handelt es sich um eine lineare Interpolation ($$lerp(a,b,f) = (1-f)*a + b*f$$), welche die Ausgabefarbe anteilig aus Reflexions– und Refraktionsfarbe zusammensetzt.

Eine Evolution auf diesen Parametern führt dazu, dass die verschiedenen Farbwerte aus der Parametermenge unterschiedlich kombiniert werden. Je nach Verknüfungsart führt das zu unterschiedlichen Materialarten. Getöntes Glas oder Chrom sind zwei Ergebnisse dieses Experimentes, die in Abbildung <a href="#fig:shot_refract_ps1" data-reference-type="ref" data-reference="fig:shot_refract_ps1">11</a> und <a href="#fig:shot_refract_ps2" data-reference-type="ref" data-reference="fig:shot_refract_ps2">12</a> zu sehen sind.

<figure>
<img src="assets/img/shot_refract_ps1.png" id="fig:shot_refract_ps1" alt="Unterschiedlich getöntes Glas" />
<figcaption aria-hidden="true">Unterschiedlich getöntes Glas</figcaption>
</figure>

<figure>
<img src="assets/img/shot_refract_ps2.png" id="fig:shot_refract_ps2" alt="Chromoberfläche" />
<figcaption aria-hidden="true">Chromoberfläche</figcaption>
</figure>

## Willkürliche Evolution über allen Parametern

In dem letzten Experiment wird der Fall behandelt, dass in dem Shader Template so wenig wie nötig vorgegeben ist. Alles was der erzeugte Effekt darstellt, entsteht durch die zufällige Kombination der definierten Parameter und Funktionen. Selbst die Vektorposition wird in den Evolutionsprozess mit aufgenommen. Das führt zwar unter Umständen dazu, dass Individuen gar nicht mehr zu sehen sind. Solche unerwünschten Fälle lassen sich aber durch Bewertung mit einer geringen Fitness schnell aus der Population entfernen.

Gerade die Freiheit alle Parameter willkürlich verwenden zu können, macht eine Vielzahl von verschiedenen Beleuchtungsmodellen, Mustern, Animationen oder Texturkombinationen möglich. Sicher spielt der Zufall bei der Entstehung dieser Shader und die bedachte Auswahl der zugrunde liegenden Parameter– und Funktionsmenge eine Rolle. Die vorherigen Experimente haben allerdings gezeigt, dass einmal im Ansatz vorhandenen Effekte mittels der Evolutionären Algorithmen leicht ausgeprägt werden können.

Folgende Konfigurationseinstellungen müssen durchgeführt werden, um dieses Experiment nachzuvollziehen:

-   für die Evolution von Vertex Shadern

    ```
    vertex_shader [EVOLVE]
    vertex_shader_config_dir ../config/vertShader
    pixel_shader ../config/pixShader/ps_default.cg
    ```

-   für die Evolution von Pixel Shadern

    ```
    vertex_shader ../config/vertShader/vs_default.cg
    pixel_shader [EVOLVE]
    pixel_shader_config_dir ../config/pixShader
    ```

Mehr muss an dieser Stelle über die Einstellmöglichkeiten nicht gesagt werden. Wie bereits angesprochen enthalten die Template Dateien in diesem Experiment nur das aller nötigste. Die Parameter– und Funktionsmenge umfasst alles, was in den bisherigen Experimenten schon verwendet wurde.

Die einzige Funktion der Default Shader (ps_default.cg bzw. vs_default.cg) ist es, die Eingabeparameter unverändert auszugeben. Um bei der Vertex Shader Evolution zusätzlich Texturen verwenden zu können, muss nur ein Parameter in der Datei settings.cfg modifiziert werden.

```
vertex_shader [EVOLVE]
vertex_shader_config_dir ../config/vertShader
pixel_shader ../config/pixShader_texture/ps_default.cg
```

Wie in allen vorhergehenden Experimentalteilen, sollen auch dieser Stelle Screenshots den Abschluss bilden. Es wurde bereits angesprochen, dass mit obigen Einstellungen theoretisch jeder Effekt erzeugbar ist. Die im Folgenden kurz beschriebenen Abbildungen, sind das Ergebnis einer Reihe von Experimenten nach diesem Schema. Sowohl Vertex Shader, als auch Pixel Shader Evolution.

<figure>
<img src="assets/img/shot_all_fraktal.png" id="fig:shot_all_fraktal" alt="Chaotische Symmetrie" />
<figcaption aria-hidden="true">Chaotische Symmetrie</figcaption>
</figure>

<figure>
<img src="assets/img/shot_all_glowinbunny.png" id="fig:shot_all_glowinbunny" alt="Strahlender Hase" />
<figcaption aria-hidden="true">Strahlender Hase</figcaption>
</figure>

<figure>
<img src="assets/img/shot_all_planet.png" id="fig:shot_all_planet" alt="Nicht ganz Jupiter" />
<figcaption aria-hidden="true">Nicht ganz Jupiter</figcaption>
</figure>

Abbildung <a href="#fig:shot_all_fraktal" data-reference-type="ref" data-reference="fig:shot_all_fraktal">13</a> zeigt eine Kugel. Besser gesagt deren Vektoren in geordneter Unordnung. Das Interessante hierbei ist die Animation. Es scheint kein System in der Bewegung zu sein und doch ist sie symmetrisch. Mit folgenden Änderungen in der Datei settings.cfg kann dieser Shader ausgeführt werden. Das dargestellte Objekt sollte eine Kugel sein, die noch nicht rotiert wurde, da das die Symmetrie zerstört. In der Anfangsphase (Programmstart) läuft die Animation nicht ganz rund.

```
vertex_shader ../save/shaders/chaos.cg
pixel_shader ../config/pixShader/ps_default.cg
```

Die Abbildung <a href="#fig:shot_all_glowinbunny" data-reference-type="ref" data-reference="fig:shot_all_glowinbunny">14</a> demonstriert, was sich für Beleuchtungsmodelle entwickeln können. Der Hase scheint zu strahlen.

Der Shader in Abbildung <a href="#fig:shot_all_planet" data-reference-type="ref" data-reference="fig:shot_all_planet">15</a> ist ziemlich trivial entstanden. Die sichtbaren Spuren sind die Farbpunkte einer Ziegelsteintextur. Aufgrund verfälschter Texturkoordinaten hat sich das gezeigte Bild ergeben. Im Gegensatz zu einer Texturierung lassen sich hier keine Pixel erkennen, was zu einem sehr detaillierten Muster führt.

Ein weiteres chaotisches Gebilde stellt die Abbildung <a href="#fig:shot_all_fraktal2" data-reference-type="ref" data-reference="fig:shot_all_fraktal2">16</a> dar. Im Gegensatz zu Screenshot <a href="#fig:shot_all_fraktal" data-reference-type="ref" data-reference="fig:shot_all_fraktal">13</a> scheint dieses Objekt organisch wie beispielsweise eine Blume oder ein Salatkopf. Auch in diesem Fall spielt die Animation eine große Rolle. Mit folgenden Konfigurationseinstellungen kann diese im Shader–Evolver betrachtet werden. Auch bei diesem Screenshot war das dargestellte Objekt eine Kugel.

```
vertex_shader ../save/shaders/salat.cg
pixel_shader ../config/pixShader/ps_default.cg
```

Ein anderer Effekt ist in Abbildung <a href="#fig:shot_all_schleife" data-reference-type="ref" data-reference="fig:shot_all_schleife">17</a> zu sehen. Hier wurde eine Kugel zu einem schwer beschreibbaren geometrisches Objekt verfälscht.

Den Abschluss bildet die Abbildung <a href="#fig:shot_all_texture" data-reference-type="ref" data-reference="fig:shot_all_texture">18</a>. Hier sind zwei verschiedene Texturen (Ziegelsteinmauer und Blasenstruktur) zu einer kombiniert. Solche Effekte entstehen bei der Pixel Shader Evolution.

<figure>
<img src="assets/img/shot_all_fraktal2.png" id="fig:shot_all_fraktal2" alt="Organisches Objekt" />
<figcaption aria-hidden="true">Organisches Objekt</figcaption>
</figure>

<figure>
<img src="assets/img/shot_all_schleife.png" id="fig:shot_all_schleife" alt="Verfälschte Kugel" />
<figcaption aria-hidden="true">Verfälschte Kugel</figcaption>
</figure>

<figure>
<img src="assets/img/shot_all_texture.png" id="fig:shot_all_texture" alt="Kombinierte Texturen" />
<figcaption aria-hidden="true">Kombinierte Texturen</figcaption>
</figure>

# Fazit

Dieses Projektpraktikum soll deutlich machen, ob sich Evolutionäre Algorithmen auf Shader Programme anwenden lassen und welcher Nutzen sich daraus ziehen lässt.

Das eine Verbindung der beiden Techniken möglich ist, hat sich in Experimenten deutlich gezeigt. Merkmale können sich gezielt hervorgehoben und rekombinieren werden. Sicher gibt es bei diesen Operationen keine Erfolgsrate von 100%. Es ist beispielsweise nicht garantiert, das die Kreuzung eines gelben und blauen Shaders in der Folgegeneration grün eingefärbte Objekte hervorbringt. Aber mit etwas Geduld und einer stetigen positiven Bewertung gewünschter Merkmale, lassen sich diese mit hoher Wahrscheinlichkeit ausprägen.

Was den Nutzen betrifft ist die Antwort nicht ganz eindeutig. Gerade auf dem Gebiet der Evolutionären Algorithmen ist dieses Thema neu und bietet Raum für Experimente. Als professionelles Tool zu kreieren von Shadern ist der Einsatz des Shader–Evolvers jedoch schwer vorstellbar. Hier werden oftmals Mathematische Modelle als Vorlage für einen Effekt herangezogen. Wenn sich solche komplexen Formeln überhaupt durch Evolution erzeugen lassen sollten, dann nur mit viel Zeit und Geduld. Gerade erstere ist in der Industrie knapp. Vorstellbar ist jedoch ein Einsatz in dem Sinne, dass Parameter vorhandener Shader durch den Evolutionsprozess optimiert werden.

Schon am Umfang dieser Ausarbeitung zeigt sich, dass in diesem Thema eine Menge Potential steckt. Alleine der Experimentalteil bietet viel Raum für mehr. So könnte eine Versuchsreihe durchgeführt werden, welche den Zusammenhang zwischen den erzeugten Effekten und der Länge des Genoms ermittelt. Auch die Auswirkungen der verschiedenen Selektionsverfahren ist noch nicht untersucht. Möglich ist auch ein Experiment mit einer aufeinander folgenden Evolution von Vertex– und Pixel Shadern. Dazu kann beispielsweise zuerst ein Vertex Shader evolviert werden. Im nächsten Schritt bleibt dieser fest und ein dazu passender Pixel Shader wird generiert. Des weiteren ist denkbar einen vorhandenen Shader, z.B. den Beleuchtungs Shader, in ein Individuum zu übersetzten. Das sollte sich auch manuell bei einfachen Effekten recht schnell durchführen lassen. Möglichkeiten bieten sich auch durch kleine Änderungen am Program. Hier wäre denkbar Pixel– und Vertex Shader kodiert in einem Individuum gleichzeitig zu evolvieren.

Mich persönlich hat dieses Thema sehr interessiert. Gerade die Kombination zweier nicht unbedingt verwandter Techniken war eine spannende Herausforderung, die ich hoffentlich näher bringen konnte. Jede weiterführende Arbeit an diesem Thema ist in meinem Interesse und würde mich freuen.

<div class="appendix">

# Shader–Evolver

## Systemvoraussetzungen

### Minimales System:

-   Prozessor der Intel Pentium/Celeron–Produktfamilie, der AMD Athlon/Duron–Produktfamilie oder kompatible mit 1200 MHz

-   128 MB Arbeitsspeicher

-   Grafikkarte, welche die OpenGL Extension GL_ARB_VERTEX_PROGRAM[^6]  
    und GL_NV_register_combiners[^7] (Üblicherweise Geforce 4x aufwärts) unterstützt

### Empfohlenes System:

-   Prozessor Intel Pentium/Celeron–Produktfamilie, der AMD Athlon/Duron–Produktfamilie oder kompatible mit 2400 MHz

-   256 MB Arbeitsspeicher

-   Grafikkarte, welche die OpenGL Extension GL_ARB_VERTEX_PROGRAM[^8]  
    und GL_ARB_FRAGMENT_PROGRAM[^9] (Üblicherweise Geforce FX und Radeon 9500 aufwärts) unterstützt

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
    Für diesen Schlüssel gibt es sechs mögliche Werte (siehe Kapitel <a href="#selektionsverfahren" data-reference-type="ref" data-reference="selektionsverfahren">2.1.2</a>):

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

Diese Konfigurationsdatei existiert, um zu vermeiden das in den folgenden Dateien undefinierte Datentypen verwendet werden. Nur Werte die zwischen den `<type>` Elementen stehen werden in operators.xml und parameters.xml als Datentypen akzeptiert. Der Datentyp `<type>OPEN</type>` hat eine besondere Bedeutung auf die später näher eingegangen wird (siehe Kapitel <a href="#pos:operators" data-reference-type="ref" data-reference="pos:operators">6.2.4</a>).

``` xml
<?xml version="1.0" standalone="yes"?>
<datatypes>
  <type>OPEN</type>
  <type>float</type>
  <type>float3</type>
</datatypes>
```

### parameters.xml

Mit dieser Konfigurationsdatei wird die Parametermenge (siehe Kapitel <a href="#pos:befehlevariablen" data-reference-type="ref" data-reference="pos:befehlevariablen">3.3</a>) definiert (`<parameter>`). Das Schema ist intuitiv.

Jeder Parameter hat einen Variablennamen (`<variable>`), einen Typ (`<type>`, muss in datatypes.xml definiert sein) und einen Initialwert (`<init>`). Dies ist der Wert, welchen der Parameter bei der Initialisierung im Cg Programm zugewiesen bekommt. Wenn eine Initialisierung nicht notwendig ist, weil die Variable z.B. bereits im Template definiert wurde, muss `<init>NONE</init>` angegeben werden.

Ein zusätzliches Feld, welches optional für einem Parameter definiert werden kann, ist `<access>`. Hierbei wird `<access>OUT</access>` zur Kennzeichnung von Ausgabeparameter (siehe Kapitel <a href="#pos:bspausgabeparam" data-reference-type="ref" data-reference="pos:bspausgabeparam">3.4</a>) verwendet.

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

Die Menge der Befehle (siehe Kapitel <a href="#pos:befehlevariablen" data-reference-type="ref" data-reference="pos:befehlevariablen">3.3</a>) ist in dieser XML–Datei gepeichert. Ein einzelner Befehl (`<operator>`) besteht aus einem Namen (`<name>`) und genau einem Syntax–Block (`<syntax>`) der einem Command–Block (`<command>`) und nichts weiter enthält. Dies ist dann der default–Syntax.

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

Diese Datei ist das Gerüst des zu erzeugenden Shaders (siehe Kapitel <a href="#pos:cgprogrammerzeugung" data-reference-type="ref" data-reference="pos:cgprogrammerzeugung">3.2</a>). Hier ist nur wichtig, dass der Tag `%GENERATED_SHADER%` enthalten ist an dessen Stelle später erzeugte Vertex oder Pixel Shader Code stehen soll. Es wird immer die erste vorkommende Marke ersetzt.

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

In Abbildung <a href="#fig:screen2" data-reference-type="ref" data-reference="fig:screen2">19</a> ist ein Screenshot der Programoberfläche zu sehen. Im Folgenden werden die einzelnen Funktionen beschrieben. Den meisten Platz nehmen die angezeigten Shader ein. Diese sind immer so dimensioniert und verteilt, dass alle zu sehen sind. Auch hier sei noch einmal darauf hingeweisen, dass es sich bei diesem Programm um ein Werkzeug handelt, welches nicht zu 100% auf Benutzerfreundlichkeit ausgelegt ist.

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
    Mit dem Befehl `:ws <Dateiname>}` wird das aktuell markierte Individuum (siehe Kapitel <a href="#pos:screenmarkiert" data-reference-type="ref" data-reference="pos:screenmarkiert">6.3.6</a>) unter dem angegebenen Namen gespeichert.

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

-   -v: Anzeigen von Laufzeitinformationen auf der Konsole

-   -v2: Anzeigen von zusätzlichen Laufzeitinformationen auf der Konsole

## Tastaturbefehle

Folgende Tastaturbefehle sind möglich.

-   W: Umschalten vom Vollbildmodus in den Fenstermodus

-   F: Umschalten vom Fenstermodus in den Vollbildmodus

-   S: Verwendung von Shadern an/ausschalten

-   B: Skybox an/ausschalten

-   O: Durchschalten des gerade sichtbaren Objektes (Fläche, Kugel, Hase)

-   C: Umschalten zwischen den beiden Interpretationsmethoden der für einen Befehl benötigten Parameter (siehe Kapitel <a href="#pos:parameteranzahl" data-reference-type="ref" data-reference="pos:parameteranzahl">3.1.3</a>).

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

gcc[^10] unter Linux bzw. Windows.

### IDE–Software:

Dev–C++[^11] unter Windows, make unter Linux.

### Zusatzmodule:

-   OpenGL– und GLUT–Bibliotheken (Kilgard 1996) für den jeweiligen Compiler.

-   CenterPoint - XML[^12] zum einlesen der Befehls– und Parameterbeschreibungen

-   GAlib[^13] zur Evolution

-   Cg–Bibliotheken [^14] für den jeweiligen Compiler.

</div>

<div id="refs" class="references csl-bib-body hanging-indent">

<div id="ref-nvidia:cg" class="csl-entry">

Corporation, Nvidia. 2003. *Cg Language Toolkit*. Nvidia Corporation.

</div>

<div id="ref-ea:ebner" class="csl-entry">

Ebner, Marc. 2001. “Vorlesungsskript, Evolutionäre Algorithmen.”

</div>

<div id="ref-opengl:glut" class="csl-entry">

Kilgard, Mark J. 1996. *The OpenGL Utility Toolkit (GLUT) Programming Interface API Version 3*. Silicon Graphics, Inc.

</div>

<div id="ref-opengl:red" class="csl-entry">

Shreiner, Dave et al. 2003. *The Official Guide to Learning OpenGL, Version 1.4, Fourth Edition*. Addison-Wesley Publishing Company.

</div>

<div id="ref-opengl:blue" class="csl-entry">

Shreiner, Dave. 2004. *OpenGL 1.4 Reference Manual, Fourth Edition*. Addison Wesley Professional.

</div>

</div>

[^1]: http://developer.nvidia.com/page/cg_main.html

[^2]: <http://developer.nvidia.com/object/cg_toolkit.html>

[^3]: <http://www.nzone.com/object/nzone_downloads_nvidia.html>

[^4]: <http://garage.cps.msu.edu/software/software-index.html#lilgp>

[^5]: Sechs Texturen, welche die Umgebung darstellen

[^6]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/vertex_program.txt>

[^7]: <http://oss.sgi.com/projects/ogl-sample/registry/NV/register_combiners.txt>

[^8]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/vertex_program.txt>

[^9]: <http://oss.sgi.com/projects/ogl-sample/registry/ARB/fragment_program.txt>

[^10]: <http://gcc.gnu.org/>

[^11]: <http://www.bloodshed.net/dev/>

[^12]: <http://www.cpointc.com/XML/>

[^13]: <http://lancet.mit.edu/ga/>

[^14]: <http://developer.nvidia.com/object/cg_toolkit.html>
{% endraw %}
