#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "../structs/hashmap.h"
#include "../structs/node.h"
#include "auxiliares/busca_variavel.h"

// Função que avalia a satisfatibilidade de uma fórmula com base em sua árvore e em um Hash com as valorações de cada variável existente na fórmula
bool avaliar(Node* node, HashVariaveis* variaveis){

    // Se o nó atual for uma variável, retorna sua valoração (true ou false)
    if(node->tipo == 0){
        Variavel* resultado = busca_variavel(node->variavel, variaveis);
        
        if(resultado != NULL){
            return resultado->valor;
        } else {
            return false;
        }
    
    // Se o nó é uma operação, usa recursão para avaliar or esto da árvore até chegar no caso base (quando o nó é uma variável)
    } else {
        if(strcmp(node->operacao, "~") == 0){
            return !avaliar(node->direita, variaveis);

        } else if(strcmp(node->operacao, "|") == 0){
            return avaliar(node->esquerda, variaveis)  || avaliar(node->direita, variaveis);

        } else if(strcmp(node->operacao, "&") == 0){
            return avaliar(node->esquerda, variaveis)  && avaliar(node->direita, variaveis);

        } else if(strcmp(node->operacao, "->") == 0){
            // Partindo do princípio que p -> q é igual a -p | q
            return !avaliar(node->esquerda, variaveis)  || avaliar(node->direita, variaveis);

        } else if(strcmp(node->operacao, "<->") == 0){
            return avaliar(node->esquerda, variaveis) == avaliar(node->direita, variaveis);
        }
    }
    return false;
}