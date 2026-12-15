# TinyTeX is not always on PATH on macOS, so add its folder here.
TEXPATH := $(PATH):$(HOME)/Library/TinyTeX/bin/universal-darwin

PDF := EWU_AIRStrike.pdf

.PHONY: all theme clean
all:
	mkdir -p build
	PATH="$(TEXPATH)" latexmk -g -outdir=build main.tex
	cp build/main.pdf $(PDF)
	@grep "Package notebook Warning" -A1 build/main.log || true

# One page that shows how every kind of token is coloured.
theme:
	mkdir -p build
	PATH="$(TEXPATH)" latexmk -g -outdir=build preview/theme.tex
	cp build/theme.pdf preview/theme.pdf

clean:
	rm -rf build
