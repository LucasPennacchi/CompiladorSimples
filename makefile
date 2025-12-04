# Gera o compilador
simples: lexico.l sintatico.y utils.c geracod.c
	@echo "Compilando..."
	flex -o lexico.c lexico.l
	bison -v -d sintatico.y -o sintatico.c
	gcc sintatico.c lexico.c utils.c geracod.c -o simples

limpa:
	@echo "limpando..."
	rm -f simples lexico.c sintatico.c sintatico.h sintatico.output *.dot *.png *.mvs

# Limpeza auxiliar para Windows
limpa_win:
	del simples.exe lexico.c sintatico.c sintatico.h sintatico.output *.dot *.png *.mvs