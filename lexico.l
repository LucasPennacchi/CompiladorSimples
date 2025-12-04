/*+=============================================================
| UNIFAL - Universidade Federal de Alfenas.
| BACHARELADO EM CIENCIA DA COMPUTACAO.
| Trabalho..: Construcao Arvore Sintatica e Geracao de Codigo
| Disciplina: Teoria de Linguagens e Compiladores
| Professor.: Luiz Eduardo da Silva
| Aluno.....: Lucas Hideki Okido
| Data......: 30/11/2025
+=============================================================*/

%{
#include <stdlib.h>
#include <string.h>
#include "tipos.h"
#include "utils.h"     /* Protótipos das funções de manipulação da AST (criaNo, criaNoStr) */
#include "sintatico.h" /* Cabeçalho gerado pelo Bison contendo os tokens (T_PROGRAMA, etc.) */

/*
 * O analisador léxico (Flex) trabalha em conjunto com o sintático (Bison).
 * Quando um padrão é reconhecido, o Flex retorna o token correspondente (inteiro).
 * Para terminais que possuem valor semântico (como números e identificadores),
 * preenchemos a variável global 'yylval' com o ponteiro para o nó da árvore.
 */
%}

/* * Configuração: noyywrap
 * Indica que o analisador léxico processará apenas um arquivo de entrada.
 * Ao encontrar o EOF (End Of File), a análise é encerrada.
 */
%option noyywrap

/* --- Definições Regulares --- */
identificador  [a-zA-Z]([a-zA-Z0-9])*
numero         [0-9]+
espaco         [ \t\r]+
novalinha      [\n]

%%

    /* --------------------------------------------------------------------------
       Palavras Reservadas
       Retornam tokens específicos definidos na gramática.
       Não geram nós na árvore léxica, apenas estruturam o código.
       -------------------------------------------------------------------------- */

"programa"    { return T_PROGRAMA; }
"inicio"      { return T_INICIO; }
"fimprograma" { return T_FIM_PROGRAMA; }
"leia"        { return T_LEIA; }
"escreva"     { return T_ESCREVA; }

"se"          { return T_SE; }
"entao"       { return T_ENTAO; }
"senao"       { return T_SENAO; }
"fimse"       { return T_FIM_SE; }

"enquanto"    { return T_ENQUANTO; }
"faca"        { return T_FACA; }
"fimenquanto" { return T_FIM_ENQUANTO; }

"inteiro"     { return T_INTEIRO; }
"logico"      { return T_LOGICO; }

    /* --------------------------------------------------------------------------
       Operadores e Pontuação
       Retornam os tokens correspondentes aos símbolos da linguagem.
       -------------------------------------------------------------------------- */

"+"           { return T_MAIS; }
"-"           { return T_MENOS; }
"*"           { return T_MULT; }
"div"         { return T_DIV; }

">"           { return T_MAIOR; }
"<"           { return T_MENOR; }
"="           { return T_IGUAL; }

"e"           { return T_E; }
"ou"          { return T_OU; }
"nao"         { return T_NAO; }

"<-"          { return T_ATRIB; }
"("           { return T_ABRE; }
")"           { return T_FECHA; }

    /* --------------------------------------------------------------------------
       Constantes Lógicas (Literais)
       Possuem prioridade sobre identificadores.
       Ação Semântica: Cria um nó folha do tipo Constante com valor 1 (V) ou 0 (F).
       -------------------------------------------------------------------------- */

"V" { 
    yylval.pt = criaNo(TipoConstante, 1); 
    return T_V; 
}

"F" { 
    yylval.pt = criaNo(TipoConstante, 0); 
    return T_F; 
}

    /* --------------------------------------------------------------------------
       Identificadores
       Casamento de padrão para nomes de variáveis e programas.
       Ação Semântica: Cria um nó folha do tipo ID, armazenando a string do lexema.
       -------------------------------------------------------------------------- */

{identificador} { 
    yylval.pt = criaNoStr(TipoId, yytext); 
    return T_ID; 
}

    /* --------------------------------------------------------------------------
       Constantes Numéricas
       Casamento de padrão para sequências de dígitos.
       Ação Semântica: Converte o lexema (texto) para inteiro (atoi) e cria nó folha.
       -------------------------------------------------------------------------- */

{numero}      { 
    yylval.pt = criaNo(TipoConstante, atoi(yytext)); 
    return T_NUM; 
}

    /* --------------------------------------------------------------------------
       Tratamento de Espaços e Erros
       -------------------------------------------------------------------------- */

{espaco}      /* Ignora espaços em branco, tabulações e retornos de carro */
{novalinha}   /* Ignora quebras de linha */

.             { printf("Erro Lexico: Caractere invalido '%s'\n", yytext); exit(1); }

%%