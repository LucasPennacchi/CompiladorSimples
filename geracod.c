/*+=============================================================
| UNIFAL - Universidade Federal de Alfenas.
| BACHARELADO EM CIENCIA DA COMPUTACAO.
| Trabalho..: Construcao Arvore Sintatica e Geracao de Codigo
| Disciplina: Teoria de Linguagens e Compiladores
| Professor.: Luiz Eduardo da Silva
| Aluno.....: Lucas Hideki Okido
| Data......: 30/11/2025
+=============================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tipos.h"
#include "utils.h"

/* * -------------------------------------------------------------------
 * Estrutura da Tabela de Símbolos
 * -------------------------------------------------------------------
 * Esta estrutura é responsável por mapear os identificadores (nomes de variáveis)
 * para endereços relativos de memória na MVS. O índice no vetor corresponde
 * ao deslocamento (offset) na memória de dados da máquina virtual.
 */
char *tabelaSimbolos[100];
int topoTabela = 0;

/* * Contador global para geração de rótulos (Labels).
 * Utilizado para criar destinos únicos em desvios condicionais e incondicionais.
 */
int rotulo = 0; 

/*
 * -------------------------------------------------------------------
 * Função: registraVariavel
 * -------------------------------------------------------------------
 * Objetivo: Insere um novo identificador na tabela de símbolos.
 * Lógica:
 * 1. Realiza uma busca linear para verificar se a variável já foi registrada.
 * 2. Se não existir, aloca memória para a string e incrementa o topo da tabela.
 * Parâmetros:
 * nome: String contendo o identificador da variável.
 */
void registraVariavel(char *nome) {
    // Verifica a existência prévia do identificador para garantir a unicidade
    for (int i = 0; i < topoTabela; i++) {
        if (strcmp(tabelaSimbolos[i], nome) == 0) return;
    }
    // Armazena o novo identificador e atualiza o contador de endereços
    tabelaSimbolos[topoTabela] = strdup(nome);
    topoTabela++;
}

/*
 * -------------------------------------------------------------------
 * Função: buscaEndereco
 * -------------------------------------------------------------------
 * Objetivo: Recupera o endereço de memória associado a um identificador.
 * Retorno:
 * Índice (inteiro) correspondente à posição da variável na memória da MVS.
 * Retorna 0 caso o identificador não seja encontrado (tratamento padrão).
 */
int buscaEndereco(char *nome) {
    for (int i = 0; i < topoTabela; i++) {
        if (strcmp(tabelaSimbolos[i], nome) == 0)
            return i;
    }
    return 0; 
}

/*
 * -------------------------------------------------------------------
 * Função Principal: geracod
 * -------------------------------------------------------------------
 * Objetivo: Percorre recursivamente a Árvore Sintática Abstrata (AST) e
 * emite as instruções Assembly correspondentes para a MVS.
 * Parâmetros:
 * no: Ponteiro para o nó atual da árvore sendo visitado.
 */
void geracod(ptno no) {
    if (!no) return;

    int endereco;
    int rot1, rot2;

    switch (no->tipo) {
        /*
         * Caso: Programa Principal
         * Gera as instruções de inicialização (INPP) e finalização (FIMP).
         * Ordem de visitação: Declaração de Variáveis -> Lista de Comandos.
         */
        case TipoPrograma:
            printf("\tINPP\n");
            
            /* * Navegação na Árvore:
             * O parser construiu a árvore de forma que:
             * - Filho[0]: Identificador do Programa (Ignorado na geração)
             * - Irmão do Filho[0]: Nó de Declaração de Variáveis
             * - Irmão do nó anterior: Lista de Comandos
             */
            
            // 1. Gera código para alocação de variáveis, se houver
            if (no->filho->irmao) {
                geracod(no->filho->irmao);
            }
            // 2. Gera código para a sequência de comandos do programa
            geracod(no->filho->irmao->irmao);
            
            printf("\tFIMP\n");
            break;

        /*
         * Caso: Declaração de Variáveis
         * Responsável por registrar variáveis na tabela de símbolos e emitir
         * a instrução AMEM (Aloca Memória).
         */
        case TipoVariavel:
            {
                int count = 0;
                ptno p = no->filho->irmao; // Ponteiro para o início da lista de variáveis
                
                // Itera sobre a lista encadeada de identificadores deste tipo específico
                while(p && p->tipo == TipoListaVar) {
                    // Se o nó possui um filho, este é o identificador (T_ID)
                    if (p->filho) {
                        registraVariavel(p->filho->svalor);
                        count++;
                    }
                    // Avança para o próximo nó da lista de variáveis
                    p = p->filho->irmao; 
                }
                
                // Emite instrução para reservar espaço na pilha para 'count' variáveis
                printf("\tAMEM\t%d\n", count);
                
                // Processa recursivamente a próxima declaração de tipo, se existir
                if (no->filho->irmao->irmao) { 
                    geracod(no->filho->irmao->irmao); 
                }
            }
            break;

        /*
         * Caso: Lista de Comandos
         * Estrutura recursiva para processar sequências de instruções.
         */
        case TipoComandos:
            geracod(no->filho);        // Processa o comando atual
            geracod(no->filho->irmao); // Processa o restante da lista
            break;

        /*
         * Caso: Atribuição ( Variável <- Expressão )
         * Lógica da Máquina de Pilha:
         * 1. Avalia a expressão (resultado fica no topo da pilha).
         * 2. Armazena o valor do topo no endereço da variável destino.
         */
        case TipoAtribuicao:
            geracod(no->filho->irmao); // Gera código da Expressão (RHS)
            
            // Recupera o endereço da variável destino (LHS) e emite armazenamento
            if (no->filho && no->filho->svalor) {
                endereco = buscaEndereco(no->filho->svalor);
                printf("\tARZG\t%d\n", endereco);
            }
            break;

        /*
         * Caso: Leitura ( leia Variável )
         * Emite instrução de leitura (entrada padrão) e armazena na memória.
         */
        case TipoLeitura:
            printf("\tLEIA\n"); // Lê valor e empilha
            if (no->filho) {
                endereco = buscaEndereco(no->filho->svalor);
                printf("\tARZG\t%d\n", endereco); // Desempilha e salva na variável
            }
            break;

        /*
         * Caso: Escrita ( escreva Expressão )
         * Avalia a expressão e imprime o valor resultante (topo da pilha).
         */
        case TipoEscrita:
            geracod(no->filho); // Avalia a expressão
            printf("\tESCR\n"); // Imprime o topo
            break;

        /*
         * Caso: Condicional ( se ... entao ... [senao] ... )
         * Utiliza rótulos e desvios para controlar o fluxo de execução.
         */
        case TipoSe:
            rot1 = ++rotulo; // Rótulo para o fim do bloco ENTÃO (ou início do SENÃO)
            rot2 = ++rotulo; // Rótulo para o fim do bloco SENÃO (fim do SE)
            
            geracod(no->filho);            // Avalia a condição booleana
            printf("\tDSVF\tL%d\n", rot1); // Desvia se Falso para rot1
            
            geracod(no->filho->irmao);     // Gera código do bloco ENTÃO
            
            // Verifica a existência do bloco SENÃO
            if (no->filho->irmao->irmao) { 
                printf("\tDSVS\tL%d\n", rot2);    // Pula o bloco SENÃO após executar o ENTÃO
                printf("L%d\tNADA\n", rot1);      // Define o ponto de entrada do SENÃO
                geracod(no->filho->irmao->irmao); // Gera código do bloco SENÃO
                printf("L%d\tNADA\n", rot2);      // Define o ponto de fim da estrutura
            } else {
                printf("L%d\tNADA\n", rot1);      // Define o ponto de fim (sem SENÃO)
            }
            break;

        /*
         * Caso: Laço de Repetição ( enquanto ... faca ... )
         * Utiliza rótulos para permitir o retorno ao início (loop) e saída condicional.
         */
        case TipoEnquanto:
            rot1 = ++rotulo; // Rótulo de início do laço (avaliação da condição)
            rot2 = ++rotulo; // Rótulo de saída do laço
            
            printf("L%d\tNADA\n", rot1);   // Ponto de retorno
            geracod(no->filho);            // Avalia a condição
            printf("\tDSVF\tL%d\n", rot2); // Se Falso, sai do laço
            
            geracod(no->filho->irmao);     // Executa o corpo do laço
            printf("\tDSVS\tL%d\n", rot1); // Volta incondicionalmente para o início
            printf("L%d\tNADA\n", rot2);   // Ponto de saída
            break;

        /* * -------------------------------------------------------------------
         * Operações Aritméticas e Lógicas
         * -------------------------------------------------------------------
         * Seguem a notação pós-fixa (Polonesa Reversa).
         * Ordem: Avalia Operando Esquerdo -> Avalia Operando Direito -> Opera.
         */
        
        // Aritmética
        case TipoSoma: 
            geracod(no->filho);         // Empilha operando esquerdo
            geracod(no->filho->irmao);  // Empilha operando direito
            printf("\tSOMA\n");         // Soma os dois do topo
            break;
        case TipoSub:  
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tSUBT\n"); 
            break;
        case TipoMult: 
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tMULT\n"); 
            break;
        case TipoDiv:  
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tDIVI\n"); 
            break;
        
        // Relacional (Gera 1 para Verdadeiro, 0 para Falso)
        case TipoMaior: 
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tCMMA\n"); 
            break;
        case TipoMenor: 
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tCMME\n"); 
            break;
        case TipoIgual: 
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tCMIG\n"); 
            break;
        
        // Lógica Booleana
        case TipoE:     
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tCONJ\n"); // Conjunção (AND)
            break;
        case TipoOu:    
            geracod(no->filho); 
            geracod(no->filho->irmao); 
            printf("\tDISJ\n"); // Disjunção (OR)
            break;
        
        case TipoNao:   
            geracod(no->filho); 
            printf("\tNEGA\n"); // Negação unária (NOT)
            break;

        /*
         * Casos: Terminais (Folhas da Árvore)
         * Encerram a recursão carregando valores na pilha.
         */
        case TipoConstante:
            printf("\tCRCT\t%d\n", no->valor); // Carrega constante literal
            break;
            
        case TipoId:
            // Busca o valor da variável na memória e empilha
            endereco = buscaEndereco(no->svalor);
            printf("\tCRVG\t%d\n", endereco);
            break;

        default:
            break;
    }
}