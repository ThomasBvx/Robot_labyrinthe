# Nom du fichier principal sans extension
MAIN = main
OUTPUT = rapport

# Commande LaTeX
LATEX = pdflatex

# Options pour pdflatex
LATEXFLAGS = -interaction=nonstopmode --shell-escape 

# Fichiers générés lors de la compilation
AUXFILES = $(MAIN).aux $(MAIN).log $(MAIN).bbl $(MAIN).blg $(MAIN).out \
           $(MAIN).toc $(MAIN).lot $(MAIN).lof $(MAIN).fls $(MAIN).fdb_latexmk

# Règle principale : compilation complète
all: $(OUTPUT).pdf

# Compilation avec pdflatex et renommage du PDF
$(OUTPUT).pdf: $(MAIN).tex
	$(LATEX) $(LATEXFLAGS) $^
	$(LATEX) $(LATEXFLAGS) $^
	mv $(MAIN).pdf $(OUTPUT).pdf

# Nettoyer les fichiers temporaires
clean:
	rm -rf svg-inkscape
	rm -f $(AUXFILES)
	rm -f $(OUTPUT).pdf