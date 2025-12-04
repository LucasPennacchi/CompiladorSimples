/*+=============================================================
| UNIFAL - Universidade Federal de Alfenas.
| BACHARELADO EM CIENCIA DA COMPUTACAO.
| Trabalho..: Construcao Arvore Sintatica e Geracao de Codigo
| Disciplina: Teoria de Linguagens e Compiladores
| Professor.: Luiz Eduardo da Silva
| Aluno.....: Lucas Hideki Okido
| Data......: 30/11/2025
+=============================================================*/

#ifndef TIPOS_H
#define TIPOS_H

typedef enum {
    // Estruturas de Programa
    TipoPrograma,      // PRG
    TipoVariavel,      // Variável (declaração)
    TipoListaVar,      // Lista de variáveis
    
    // Comandos
    TipoSe,            // SE
    TipoSenao,         // SENAO
    TipoEnquanto,      // ENQUANTO (REP)
    TipoAtribuicao,    // <-
    TipoLeitura,       // LEIA
    TipoEscrita,       // ESCREVA
    TipoComandos,      // Bloco de comandos

    // Operadores Aritméticos
    TipoSoma,          // +
    TipoSub,           // -
    TipoMult,          // *
    TipoDiv,           // div
    
    // Operadores Relacionais
    TipoMaior,         // >
    TipoMenor,         // <
    TipoIgual,         // =
    
    // Operadores Lógicos
    TipoE,             // e
    TipoOu,            // ou
    TipoNao,           // nao
    
    // Tipos de Dados e Folhas
    TipoInteiro,       // Palavra reservada 'inteiro'
    TipoLogico,        // Palavra reservada 'logico'
    TipoConstante,     // Números (10, 20) ou V/F
    TipoId             // Identificadores (variaveis usadas)
} TipoNo;

#endif