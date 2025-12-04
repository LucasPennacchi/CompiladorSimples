/*+=============================================================
| UNIFAL - Universidade Federal de Alfenas.
| BACHARELADO EM CIENCIA DA COMPUTACAO.
| Trabalho..: Construcao Arvore Sintatica e Geracao de Codigo
| Disciplina: Teoria de Linguagens e Compiladores
| Professor.: Luiz Eduardo da Silva
| Aluno.....: Lucas Hideki Okido
| Data......: 30/11/2025
+=============================================================*/

#ifndef UTILS_H
#define UTILS_H

#include "tipos.h" // Inclui o enum TipoNo que criamos antes

/* Estrutura do Nó da Árvore Sintática */
typedef struct no *ptno;

struct no {
    TipoNo tipo;       // Tipo do nó (ex: TipoSe, TipoSoma)
    int valor;         // Para números inteiros e constantes lógicas
    char *svalor;      // Para identificadores (ex: "x", "contador")
    ptno filho;        // Ponteiro para o primeiro filho
    ptno irmao;        // Ponteiro para o próximo irmão
};

/* Protótipos das funções implementadas em utils.c */
ptno criaNo(TipoNo tipo, int valor);
ptno criaNoStr(TipoNo tipo, char *svalor); // Variação para Identificadores
void adicionaFilho(ptno pai, ptno filho);
void mostra(ptno raiz, int nivel);         // Para debug no terminal
void geraDot(ptno raiz);                   // Gera o arquivo .dot (Gráfico)

#endif