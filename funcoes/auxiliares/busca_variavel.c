#include "../../structs/hashmap.h"
#include <stddef.h>
#include <string.h>

// Busca se uma variável já existe no Hashmap de variáveis, se não existe retorna NULL
// Utilizado para fazer a avaliação de satisfabilidade 
Variavel* busca_variavel(const char* variavel, HashVariaveis* variaveis) {
    if (variavel == NULL) return NULL;
    
    for(int i = 0; i < variaveis->qtd_variaveis; i++) {
        if (variaveis->variaveis[i].nome != NULL && 
            strcmp(variavel, variaveis->variaveis[i].nome) == 0) {
            return &variaveis->variaveis[i];
        }
    }
    return NULL;
}