# XeLaTeX, with shell escape so that minted can run Pygments
$pdf_mode = 5;
$xelatex = 'xelatex -shell-escape -interaction=nonstopmode -halt-on-error -file-line-error %O %S';
