#!/usr/bin/perl
# Markup-only fixes so pandoc can read the 2004 LaTeX sources; the text is unchanged.
# Usage: perl ci/latex-prep.pl < in.tex > out.tex
use strict;
use warnings;

local $/;
my $tex = <STDIN>;

# pandoc cannot write math for Jekyll: keep the TeX as an opaque hex token, which
# convert-docs.sh turns back into $$...$$ for MathJax after the conversion
$tex =~ s/(?<!\\)\$\$(.+?)\$\$/ '\\texttt{MATH' . unpack('H*', $1) . '}' /ge;
$tex =~ s/(?<!\\)\$(.+?)(?<!\\)\$/ '\\texttt{MATH' . unpack('H*', $1) . '}' /ge;

# Figures with several minipages become one figure per image, so each keeps its caption
$tex =~ s|\\end\{minipage\}\s*(?:%[^\n]*\n\s*)*\\begin\{minipage\}\{[^\}]*\}|\\end{figure}\n\\begin{figure}|g;
$tex =~ s/\\(?:begin\{minipage\}\{[^\}]*\}|end\{minipage\}|begin\{center\}|end\{center\})//g;

# \centerline{\psfig{figure=./gfx/x.ps,...}} -> \includegraphics{assets/img/x.png}
$tex =~ s|\\centerline\{\s*\\psfig\{figure=\./gfx/(\w+)\.ps,[^\}]*\}\s*\}|\\includegraphics{assets/img/$1.png}|g;

# URLs that were wrapped over several lines
$tex =~ s|\\url\{([^\}]*)\}| my $u = $1; $u =~ s/\s+//g; "\\url{$u}" |ge;

# Page numbers do not exist on the web; picture-mode boxes become [n]
$tex =~ s|\\newcommand\{\\see\}\[1\]\{[^\n]*|\\newcommand{\\see}[1]{(siehe Kapitel \\ref{#1})}|;
$tex =~ s|\\newcommand\{\\bn\}\[1\]\{[^\n]*|\\newcommand{\\bn}[1]{\\texttt{[#1]}}|;

# pandoc misreads \verb!..%..! inside table rows: use \texttt there
my @lines = split /\n/, $tex, -1;
for (@lines) {
  next unless /&/;
  s|\\verb!([^!]*)!| my $t = $1; $t =~ s/([%&_#{}\$])/\\$1/g; "\\texttt{$t}" |ge;
}
print join("\n", @lines);
