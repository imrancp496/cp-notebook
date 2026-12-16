# Colour the code files first, then run XeLaTeX.
# Windows has no python3.exe (only a Microsoft Store stub), so call python there.
my $python = $^O eq 'MSWin32' ? 'python' : 'python3';
system("$python tools/highlight.py") == 0 or die "tools/highlight.py failed\n";

$pdf_mode = 5;
$xelatex = 'xelatex -interaction=nonstopmode -halt-on-error -file-line-error %O %S';
