#!/bin/bash
# Converts the original LaTeX documentation in doc/ into Markdown pages for the
# Jekyll site in docs/. The text stays as written in 2004; only the markup changes.
# Run from the repository root:
#   docker run --rm -v "$PWD:/repo" -w /repo debian:bookworm bash ci/convert-docs.sh
set -euo pipefail

if ! command -v pandoc >/dev/null || ! command -v gs >/dev/null; then
  apt-get update -qq && apt-get install -y -qq pandoc ghostscript >/dev/null
fi

out=docs
work=$(mktemp -d)
cp -r doc/. "$work"
mkdir -p "$out/assets/img"
# The 2004 sources are Latin-1; pandoc reads UTF-8
for f in "$work"/*.tex "$work"/*.bib "$work"/listings/*; do
  iconv -f latin1 -t utf-8 "$f" > "$f.tmp" && mv "$f.tmp" "$f"
done
# BibTeX spells "et al" as "and others"; otherwise citeproc reads "al" as the surname
sed -i 's/Shreiner et al}/Shreiner and others}/' "$work/mtk.bib"

# PostScript screenshots -> PNG
for ps in doc/gfx/*.ps; do
  name=$(basename "$ps" .ps)
  gs -q -dSAFER -dBATCH -dNOPAUSE -dEPSCrop -sDEVICE=png16m -r110 \
     -dTextAlphaBits=4 -dGraphicsAlphaBits=4 \
     -sOutputFile="$out/assets/img/$name.png" "$ps"
done

nav='[Overview](./) · [Manual (EN)](manual-en.html) · [Anleitung (DE)](anleitung-de.html) · [Ausarbeitung (DE)](ausarbeitung.html) · [Pflichtenheft (DE)](pflichtenheft.html)'

convert_tex() { # tex-file target-page title lang description
  local src="$work/$1" page="$out/$2" title="$3" lang="$4" desc="$5" extra=()
  perl ci/latex-prep.pl < "$src" > "$src.utf8"
  if grep -q '\\cite' "$src.utf8"; then
    extra=(--citeproc --bibliography="$work/mtk.bib")
  fi
  {
    printf -- '---\nlayout: default\ntitle: "%s"\ndescription: "%s"\nlang: %s\n---\n\n%s\n\n' \
      "$title" "$desc" "$lang" "$nav"
    echo '{% raw %}' # keep Liquid away from TeX braces such as {{|x|}}
    (cd "$work" && pandoc "$src.utf8" -f latex -t gfm --wrap=none "${extra[@]}" |
      # restore the math tokens from latex-prep.pl as kramdown/MathJax math
      perl -pe 's/`MATH([0-9a-f]+)`/"\$\$" . pack("H*", $1) . "\$\$"/ge')
    echo '{% endraw %}'
  } > "$page"
}

convert_tex anleitung_en.tex manual-en.md "Shader-Evolver Manual" en \
  "Markus Reinhardt, 2004"
convert_tex anleitung_de.tex anleitung-de.md "Shader-Evolver Anleitung" de \
  "Markus Reinhardt, 2004"
convert_tex ausarbeitung.tex ausarbeitung.md "Evolution von Pixel- und Vertex Shader Programmen" de \
  "Projekt-Praktikum, Universität Würzburg, Lehrstuhl für Informatik II, Prof. Dr. Jürgen Albert, Betreuer: Dr. Marc Ebner. Markus Reinhardt, 2004"
convert_tex pflichtenheft.tex pflichtenheft.md "Pflichtenheft: Evolution von Pixel- und Vertex-Shader-Programmen" de \
  "Markus Reinhardt, 2004"

rm -rf "$work"
