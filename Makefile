# TinyTeX is not always on PATH on macOS, so add its folder here.
# On Windows the installer puts TinyTeX on PATH, and overriding PATH breaks the shell.
ifeq ($(OS),Windows_NT)
LATEXMK := latexmk
else
LATEXMK := PATH="$(PATH):$(HOME)/Library/TinyTeX/bin/universal-darwin" latexmk
endif

PDF := EWU_AIRStrike.pdf

.PHONY: all theme clean
all:
	mkdir -p build
	$(LATEXMK) -g -outdir=build main.tex
	cp build/main.pdf $(PDF)
	@grep "Package notebook Warning" -A1 build/main.log || true

# One page that shows how every kind of token is coloured.
theme:
	mkdir -p build
	$(LATEXMK) -g -outdir=build preview/theme.tex
	cp build/theme.pdf preview/theme.pdf

clean:
	rm -rf build
