# TinyTeX is not always on PATH on macOS, so add its folder here.
TEXPATH := $(PATH):$(HOME)/Library/TinyTeX/bin/universal-darwin

PDF := EWU_AIRStrike.pdf

.PHONY: all clean
all:
	mkdir -p build
	PATH="$(TEXPATH)" latexmk -g -outdir=build main.tex
	cp build/main.pdf $(PDF)
	@grep "Package notebook Warning" -A1 build/main.log || true

clean:
	rm -rf build
