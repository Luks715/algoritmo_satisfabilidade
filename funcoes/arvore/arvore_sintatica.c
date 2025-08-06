#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "../../structs/node.h"
#include "../../structs/hashmap.h"
#include "../tokens/parser.h"
#include "../auxiliares/tipo_token.h"
#include "../auxiliares/busca_variavel.h"

Node* arvore_sintatica(char* lista_tokens[], int qtd_tokens, HashVariaveis* variaveis) {
    // Parse retorna o próximo node a ser colocado na árvore
    int idx_operador_principal;
    const char* token = parser(lista_tokens, qtd_tokens, &idx_operador_principal);

    // Se não retornou nenhum token, encerra a função
    if(token == NULL){
        return NULL;
    }

    // Se retornou um token, verifica o tipo do token e cria o nó respectivo
    Node* raiz = malloc(sizeof(Node));

    if (tipo_token(token) == 1) {
        raiz->operacao = strdup(token);
        raiz->variavel = NULL;
        raiz->tipo = 1;
        raiz->esquerda = NULL;
        raiz->direita = NULL;
    } else {
        raiz->variavel = strdup(token);
        raiz->operacao = NULL;
        raiz->tipo = 0;
        raiz->esquerda = NULL;
        raiz->direita = NULL;

        // Procura se a variável já está no hash de variáveis, se não, adiciona ela
        if(busca_variavel(token, variaveis) == NULL){
            Variavel nova_variavel;
            nova_variavel.nome = strdup(token);
            nova_variavel.valor = false;

            variaveis->variaveis[variaveis->qtd_variaveis++] = nova_variavel;

            // Terminamos a criação do nó se o token for uma variável
            // Impede mais recursões pois não é necessário criar nós filhos para a variável
            return raiz;
        }
    }

    // Calcula o tamanho das duas listas de subtokens à esquerda e à direita da raiz
    int qtd_esq = idx_operador_principal;
    int qtd_dir = qtd_tokens - idx_operador_principal - 1;

    // Usa recursão para calcular a subárvore à esquerda do token de raiz
    if (qtd_esq > 0) {
        char** tokens_esq = malloc(sizeof(char*) * qtd_esq);
        for (int i = 0; i < qtd_esq; i++) {
            // Cria a lista de tokens à esquerda do operador principal
            tokens_esq[i] = lista_tokens[i];
        }

        raiz->esquerda = arvore_sintatica(tokens_esq, qtd_esq, variaveis);
        free(tokens_esq);
    }

    // Usa recursão para calcular a subárvore à direita do token de raiz
    if (qtd_dir > 0) {
        char** tokens_dir = malloc(sizeof(char*) * qtd_dir);
        for (int i = 0; i < qtd_dir; i++) {
            // Cria a lista de tokens à direita do operador principal
            tokens_dir[i] = lista_tokens[idx_operador_principal + 1 + i];
        }

        raiz->direita = arvore_sintatica(tokens_dir, qtd_dir, variaveis);
        free(tokens_dir);
    }

    // Depois de calcular todas as subárvores do nó, retorna o nó completo
    return raiz;
}
