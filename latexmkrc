# Colour the code files first, then run XeLaTeX.
system('python3 tools/highlight.py') == 0 or die "tools/highlight.py failed\n";

$pdf_mode = 5;
$xelatex = 'xelatex -interaction=nonstopmode -halt-on-error -file-line-error %O %S';
