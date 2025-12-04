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
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "tipos.h"

/* * Variável global que armazena a raiz da Árvore Sintática Abstrata (AST).
 * É preenchida ao final da análise sintática (regra 'programa').
 */
ptno raiz;

/* * Declarações de funções e variáveis externas fornecidas pelo Flex (Analisador Léxico)
 * e pelos módulos auxiliares (utils, geracod).
 */
extern int yylex();
extern FILE *yyin;
extern char* yytext;
extern void geracod(ptno no); /* Função definida em geracod.c */

/* Protótipo do tratador de erros sintáticos */
void yyerror(const char *s);
%}

/*
 * Definição da União Semântica (%union).
 * Define o tipo de dado que será transportado pelos símbolos terminais e não-terminais.
 * Neste caso, todos os símbolos carregam um ponteiro para um nó da árvore (ptno).
 */
%union {
    ptno pt; 
}

/* * Definição dos Tokens (Terminais).
 * Mapeamento dos símbolos retornados pelo analisador léxico.
 * O tipo <pt> indica que esses tokens possuem valor semântico associado (nó da árvore).
 */
%token <pt> T_PROGRAMA T_INICIO T_FIM_PROGRAMA
%token <pt> T_LEIA T_ESCREVA
%token <pt> T_SE T_ENTAO T_SENAO T_FIM_SE
%token <pt> T_ENQUANTO T_FACA T_FIM_ENQUANTO
%token <pt> T_MAIS T_MENOS T_MULT T_DIV
%token <pt> T_MAIOR T_MENOR T_IGUAL
%token <pt> T_E T_OU T_NAO
%token <pt> T_ATRIB T_ABRE T_FECHA
%token <pt> T_INTEIRO T_LOGICO
%token <pt> T_V T_F
%token <pt> T_ID T_NUM

/* * Definição dos Não-Terminais.
 * Também associados ao tipo <pt> da união para construção da árvore.
 */
%type <pt> programa variaveis lista_vars declaracao_vars tipo
%type <pt> lista_comandos comando
%type <pt> cmd_atrib cmd_leia cmd_escreva cmd_se cmd_enquanto
%type <pt> expressao termo fator logico relacional

/* * Definição de Precedência e Associatividade de Operadores.
 * Resolve ambiguidades e conflitos de deslocamento/redução (shift/reduce).
 * Ordem crescente de prioridade (de baixo para cima).
 */
%left T_OU          /* Menor prioridade */
%left T_E
%left T_IGUAL T_MAIOR T_MENOR
%left T_MAIS T_MENOS
%left T_MULT T_DIV
%left T_NAO         /* Maior prioridade */

%%

/* * --- Regras de Produção da Gramática --- 
 * As ações semânticas ({...}) são responsáveis por alocar nós e montar a estrutura da AST.
 */

/* * Regra Inicial: programa
 * Estrutura: cabeçalho, declarações, corpo e fim.
 */
programa: 
    T_PROGRAMA T_ID variaveis T_INICIO lista_comandos T_FIM_PROGRAMA
    {
        $$ = criaNo(TipoPrograma, 0);
        /* * Construção da Árvore N-ária:
         * A função 'adicionaFilho' insere o novo nó na cabeça da lista de filhos.
         * Portanto, os filhos devem ser adicionados na ordem INVERSA (da direita para a esquerda)
         * para que apareçam na ordem correta (esquerda para direita) na visualização e percurso.
         */
        adicionaFilho($$, $5); // 3º filho: Lista de Comandos
        adicionaFilho($$, $3); // 2º filho: Declaração de Variáveis
        adicionaFilho($$, $2); // 1º filho: Identificador (Nome do Programa)
        raiz = $$;             // Define a raiz global para uso no main
    }
    ;

/* Bloco de Declaração de Variáveis (Opcional) */
variaveis: 
    /* vazio */ { $$ = NULL; }
    | declaracao_vars { $$ = $1; }
    ;

/* Declaração de Variáveis Tipadas */
declaracao_vars: 
    tipo lista_vars declaracao_vars
    {
        $$ = criaNo(TipoVariavel, 0);
        adicionaFilho($$, $3); // Encadeamento para a próxima declaração (se houver)
        adicionaFilho($$, $2); // Lista de identificadores desta declaração
        adicionaFilho($$, $1); // Nó de Tipo (inteiro/logico)
    }
    | tipo lista_vars
    {
        $$ = criaNo(TipoVariavel, 0);
        adicionaFilho($$, $2);
        adicionaFilho($$, $1);
    }
    ;

/* Tipos de Dados Suportados */
tipo:
    T_INTEIRO { $$ = criaNoStr(TipoInteiro, "inteiro"); } 
    | T_LOGICO { $$ = criaNoStr(TipoLogico, "logico"); }
    ;

/* Lista de Identificadores (Recursiva) */
lista_vars:
    T_ID lista_vars 
    { 
        $$ = criaNo(TipoListaVar, 0);
        adicionaFilho($$, $2); // Próximo da lista
        adicionaFilho($$, $1); // Identificador atual
    }
    | T_ID 
    { 
        $$ = criaNo(TipoListaVar, 0);
        adicionaFilho($$, $1);
    }
    ;

/* Lista de Comandos (Recursiva) */
lista_comandos:
    comando lista_comandos
    {
        $$ = criaNo(TipoComandos, 0);
        adicionaFilho($$, $2); // Próximos comandos
        adicionaFilho($$, $1); // Comando atual
    }
    | comando
    {
        $$ = criaNo(TipoComandos, 0);
        adicionaFilho($$, $1);
    }
    ;

/* Comandos Disponíveis na Linguagem */
comando:
    cmd_atrib   { $$ = $1; }
    | cmd_leia    { $$ = $1; }
    | cmd_escreva { $$ = $1; }
    | cmd_se      { $$ = $1; }
    | cmd_enquanto{ $$ = $1; }
    ;

/* Comando de Atribuição: ID <- Expressão */
cmd_atrib:
    T_ID T_ATRIB expressao
    {
        $$ = criaNo(TipoAtribuicao, 0);
        adicionaFilho($$, $3); // Valor (Expressão)
        adicionaFilho($$, $1); // Destino (Variável)
    }
    ;

/* Comando de Leitura: leia ID */
cmd_leia:
    T_LEIA T_ID
    {
        $$ = criaNo(TipoLeitura, 0);
        adicionaFilho($$, $2); // Variável a ser lida
    }
    ;

/* Comando de Escrita: escreva Expressão */
cmd_escreva:
    T_ESCREVA expressao
    {
        $$ = criaNo(TipoEscrita, 0);
        adicionaFilho($$, $2); // Expressão a ser impressa
    }
    ;

/* Estrutura Condicional: Se..Entao..[Senao] */
cmd_se:
    T_SE expressao T_ENTAO lista_comandos T_FIM_SE
    {
        $$ = criaNo(TipoSe, 0);
        adicionaFilho($$, $4); // Bloco ENTÃO
        adicionaFilho($$, $2); // Condição
    }
    | T_SE expressao T_ENTAO lista_comandos T_SENAO lista_comandos T_FIM_SE
    {
        $$ = criaNo(TipoSe, 0);
        adicionaFilho($$, $6); // Bloco SENÃO
        adicionaFilho($$, $4); // Bloco ENTÃO
        adicionaFilho($$, $2); // Condição
    }
    ;

/* Estrutura de Repetição: Enquanto..Faca */
cmd_enquanto:
    T_ENQUANTO expressao T_FACA lista_comandos T_FIM_ENQUANTO
    {
        $$ = criaNo(TipoEnquanto, 0);
        adicionaFilho($$, $4); // Bloco de Comandos (Corpo)
        adicionaFilho($$, $2); // Condição de parada
    }
    ;

/* * --- Análise de Expressões ---
 * Estruturada hierarquicamente para garantir a precedência correta:
 * Expressão (Lógica) -> Relacional -> Termo (Aditivo) -> Fator (Multiplicativo)
 */

expressao: 
    logico { $$ = $1; }
    ;

/* Operações Lógicas (OU, E, NÃO) */
logico:
    logico T_OU logico  { $$ = criaNo(TipoOu, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | logico T_E logico { $$ = criaNo(TipoE, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | T_NAO logico      { $$ = criaNo(TipoNao, 0); adicionaFilho($$, $2); }
    | relacional        { $$ = $1; }
    ;

/* Operações Relacionais (>, <, =) */
relacional:
    relacional T_MAIOR relacional { $$ = criaNo(TipoMaior, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | relacional T_MENOR relacional { $$ = criaNo(TipoMenor, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | relacional T_IGUAL relacional { $$ = criaNo(TipoIgual, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | termo { $$ = $1; }
    ;

/* Operações Aditivas (+, -) */
termo:
    termo T_MAIS termo  { $$ = criaNo(TipoSoma, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | termo T_MENOS termo { $$ = criaNo(TipoSub, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | fator { $$ = $1; }
    ;

/* Operações Multiplicativas (*, /) e Terminais */
fator:
    fator T_MULT fator  { $$ = criaNo(TipoMult, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | fator T_DIV fator   { $$ = criaNo(TipoDiv, 0); adicionaFilho($$, $3); adicionaFilho($$, $1); }
    | T_ABRE expressao T_FECHA { $$ = $2; } // Expressão entre parênteses
    | T_ID    { $$ = $1; } // Identificador (Variável)
    | T_NUM   { $$ = $1; } // Constante Numérica
    | T_V     { $$ = $1; } // Constante Lógica Verdadeiro
    | T_F     { $$ = $1; } // Constante Lógica Falso
    ;

%%

/* * Função de tratamento de erros sintáticos.
 * Exibe a mensagem de erro padrão e o token onde a análise parou.
 */
void yyerror(const char *s) {
    fprintf(stderr, "Erro Sintatico: %s. O compilador parou perto de: '%s'\n", s, yytext);
}

/* * Função Principal (Entry Point).
 * Gerencia a abertura do arquivo fonte, invoca o parser,
 * gera a visualização da árvore (DOT) e o código objeto (MVS).
 */
int main(int argc, char **argv) {
    /* Configuração da entrada: Arquivo ou Stdin */
    if (argc > 0) {
        if (argc > 1) yyin = fopen(argv[1], "r");
        else yyin = stdin;
        
        if (!yyin) return 1;
    }

    /* Executa a análise sintática */
    yyparse();
    
    /* Se a árvore foi construída com sucesso, segue para as etapas de backend */
    if (raiz) {
        // Etapa 1: Gera representação gráfica da AST (Arquivo .dot)
        geraDot(raiz);

        // Etapa 2: Percorre a AST gerando instruções para a MVS
        geracod(raiz);
    }
    
    if (yyin && yyin != stdin) fclose(yyin);
    return 0;
}