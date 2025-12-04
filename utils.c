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
#include "utils.h"

/*
 * -------------------------------------------------------------------
 * Função: criaNo
 * -------------------------------------------------------------------
 * Objetivo: Aloca e inicializa um novo nó da Árvore Sintática Abstrata (AST)
 * para armazenar valores inteiros (constantes numéricas ou tipos enumerados).
 * * Parâmetros:
 * tipo: Categoria sintática do nó (ex: TipoInteiro, TipoSoma).
 * valor: Valor inteiro associado ao nó.
 * * Retorno:
 * Ponteiro para a estrutura alocada (ptno).
 */
ptno criaNo(TipoNo tipo, int valor) {
    ptno n = (ptno) malloc(sizeof(struct no));
    n->tipo = tipo;
    n->valor = valor;
    n->svalor = NULL;  // Campo de string nulo para nós numéricos
    n->filho = NULL;   // Inicializa sem filhos
    n->irmao = NULL;   // Inicializa sem irmãos
    return n;
}

/*
 * -------------------------------------------------------------------
 * Função: criaNoStr
 * -------------------------------------------------------------------
 * Objetivo: Aloca e inicializa um novo nó da AST especializado para
 * armazenar identificadores ou literais string.
 * * Detalhes: Utiliza 'strdup' para duplicar a string recebida, garantindo
 * que o nó possua sua própria cópia persistente na memória heap.
 * * Parâmetros:
 * tipo: Categoria sintática (geralmente TipoId ou literais).
 * svalor: String contendo o nome do identificador.
 * * Retorno:
 * Ponteiro para a estrutura alocada.
 */
ptno criaNoStr(TipoNo tipo, char *svalor) {
    ptno n = (ptno) malloc(sizeof(struct no));
    n->tipo = tipo;
    n->valor = 0;      // Campo inteiro zerado para nós de string
    
    // Aloca memória e copia a string, se fornecida
    if (svalor) n->svalor = strdup(svalor); 
    else n->svalor = NULL;
    
    n->filho = NULL;
    n->irmao = NULL;
    return n;
}

/*
 * -------------------------------------------------------------------
 * Função: adicionaFilho
 * -------------------------------------------------------------------
 * Objetivo: Estabelece a relação hierárquica entre nós na árvore n-ária.
 * * Estrutura de Dados:
 * A árvore é implementada utilizando a representação "Filho-Esquerdo,
 * Irmão-Direito". O ponteiro 'filho' do pai aponta para o primeiro filho,
 * e os demais filhos são encadeados através do ponteiro 'irmao'.
 * * Lógica:
 * Insere o novo filho na cabeça da lista encadeada de filhos do pai.
 */
void adicionaFilho(ptno pai, ptno filho) {
    if (filho) {
        filho->irmao = pai->filho; // O atual primeiro filho vira irmão do novo
        pai->filho = filho;        // O novo nó torna-se o primeiro filho
    }
}

/*
 * -------------------------------------------------------------------
 * Função: nomeTipo
 * -------------------------------------------------------------------
 * Objetivo: Mapeia os valores enumerados de 'TipoNo' para suas representações
 * textuais correspondentes. Utilizado para rotular os nós na visualização gráfica.
 * * Retorno:
 * String constante representando o tipo do nó (ex: "repeticao", "soma").
 */
char* nomeTipo(TipoNo tipo) {
    switch(tipo) {
        // Estruturas de Controle e Blocos
        case TipoPrograma: return "programa";
        case TipoVariavel: return "declaracao de variaveis";
        case TipoListaVar: return "lista variaveis";
        case TipoComandos: return "lista comandos";
        
        // Comandos Específicos
        case TipoSe: return "selecao";
        case TipoSenao: return "senao";
        case TipoEnquanto: return "repeticao";
        case TipoAtribuicao: return "atribuicao";
        case TipoLeitura: return "leitura";
        case TipoEscrita: return "escrita";

        // Operadores Aritméticos
        case TipoSoma: return "soma";
        case TipoSub: return "subtrai";
        case TipoMult: return "multiplica";
        case TipoDiv: return "divide";
        
        // Operadores Relacionais
        case TipoMaior: return "compara maior";
        case TipoMenor: return "compara menor";
        case TipoIgual: return "igual";
        
        // Operadores Lógicos
        case TipoE: return "e";
        case TipoOu: return "ou";
        case TipoNao: return "nao";
        
        // Terminais e Identificadores
        case TipoInteiro: return "tipo";
        case TipoLogico: return "tipo";
        case TipoConstante: return "numero";
        case TipoId: return "identificador";
        
        default: return "outro";
    }
}

/*
 * -------------------------------------------------------------------
 * Função: geraNosDot
 * -------------------------------------------------------------------
 * Objetivo: Percorre a árvore recursivamente para emitir as definições
 * dos nós no formato DOT (Graphviz).
 * * Formato:
 * n<ENDERECO_MEMORIA> [label="<TIPO> | <VALOR>"]
 * Utiliza o endereço de memória do ponteiro como identificador único do nó.
 */
void geraNosDot(FILE *f, ptno no) {
    if (!no) return;
    
    // Define o nó usando o endereço de memória como ID único
    fprintf(f, "\tn%p [label=\"%s", no, nomeTipo(no->tipo));
    
    // Adiciona o valor do nó ao rótulo (String ou Inteiro)
    if (no->svalor) 
        fprintf(f, "|%s\"];\n", no->svalor);
    else if (no->tipo == TipoConstante)
        fprintf(f, "|%d\"];\n", no->valor);
    else 
        fprintf(f, "| \"];\n");

    // Chamada recursiva para processar toda a subárvore
    geraNosDot(f, no->filho);
    geraNosDot(f, no->irmao);
}

/*
 * -------------------------------------------------------------------
 * Função: geraLigacoesDot
 * -------------------------------------------------------------------
 * Objetivo: Percorre a árvore recursivamente para emitir as arestas (ligações)
 * entre pais e filhos no formato DOT.
 * * Lógica:
 * Itera sobre a lista encadeada de filhos de cada nó pai e cria
 * uma aresta direcionada (->) para cada filho.
 */
void geraLigacoesDot(FILE *f, ptno pai) {
    if (!pai) return;
    
    ptno filho = pai->filho;
    while (filho) {
        // Cria a aresta: Pai -> Filho
        fprintf(f, "\tn%p -> n%p;\n", pai, filho);
        
        // Recursão para gerar as ligações dos descendentes deste filho
        geraLigacoesDot(f, filho); 
        
        filho = filho->irmao; // Avança para o próximo irmão na lista
    }
}

/*
 * -------------------------------------------------------------------
 * Função: geraDot
 * -------------------------------------------------------------------
 * Objetivo: Gerencia o processo completo de geração do arquivo de visualização.
 * Cria o arquivo, escreve o cabeçalho do grafo, invoca as funções de percurso
 * e fecha o arquivo.
 * * Saída:
 * Arquivo "saida.dot" contendo a representação gráfica da árvore.
 */
void geraDot(ptno raiz) {
    FILE *f = fopen("saida.dot", "w");
    if (!f) {
        printf("Erro ao criar arquivo saida.dot\n");
        return;
    }
    
    // Cabeçalho do Digraph
    fprintf(f, "digraph {\n");
    fprintf(f, "\tnode [shape=record, height=.1];\n");
    
    // Etapa 1: Definição dos Nós
    geraNosDot(f, raiz);
    
    // Etapa 2: Definição das Arestas
    geraLigacoesDot(f, raiz);
    
    fprintf(f, "}\n");
    fclose(f);
}