#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "../../structs/node.h"
#include "../../structs/hashmap.h"
#include "../auxiliares/tipo_token.h"
#include "../auxiliares/prioridade.h"

// Função para adicionar um operador e seu nível no hash
// ex: queremos adicionar um operador no nível 1
void adicionar_operador(HashOperadores* hash, int nivel, const char* op, int idx_token) {
    // Verifica se já existe o nível
    for (int i = 0; i < hash->qtd_niveis; i++) {
        if (hash->niveis[i].key == nivel) {
            int idx_op = hash->niveis[i].qtd_operadores++;

            hash->niveis[i].operadores[idx_op].operador = op;
            hash->niveis[i].operadores[idx_op].index = idx_token;
            return;
        }
    }

    // Se o nível não existe no dicionario
    int idx_nivel = hash->qtd_niveis;
    hash->niveis[idx_nivel].key = nivel;
    hash->niveis[idx_nivel].qtd_operadores = 1;
    hash->niveis[idx_nivel].operadores[0].operador = op;
    hash->niveis[idx_nivel].operadores[0].index = idx_token;

    hash->qtd_niveis++;

}

//----------------------------------------------------------------------------------------------------------------------------------

// A função parser recebe uma lista de tokens e decide qual token deve ser retornado para a construção da árvore sintática
const char* parser(char* tokens[], int qtd_tokens, int* idx_operador_principal) {
    *idx_operador_principal = -1;
    HashOperadores niveis = { .qtd_niveis = 0 };

    if (qtd_tokens == 0) {
        fprintf(stderr, "Erro: lista de tokens vazia.\n");
        exit(1);
    }

    // Quanto mais aninhado um operador, maior seu nível, por exemplo:
    // p & (q | (r -> s) & p1) nível 0: &; nível 1: |, &; nível 2: ->
    int nivel_atual = 0;
    const char* var_proposicional = NULL;

    // analisa token a token da lista
    for (int i = 0; i < qtd_tokens; i++){
        char* token = tokens[i];

        // A cada parênteses aberto, incrementa o nível
        if(strcmp(token, "(") == 0) {
            nivel_atual++;
            continue;
        
        // // A cada parênteses fechado, diminui o nível
        } else if(strcmp(token, ")") == 0) {
            nivel_atual--;
            continue;
        
        // A cada operador achado, adiciona no hash de níveis e armazena seu índice na lista de tokens
        // O índice do operador na lista de tokens será usado para dividir a lista de tokens entre esquerda e direita 
        // Dessa forma, podemos chamar recursivamente a função parser para construir a árvore sintática
        } else if(tipo_token(token) == 1) {
            adicionar_operador(&niveis, nivel_atual, token, i);
        
        // Caso a lista de tokens não contenha um operador, por exmeplo, ["(", "p"]
        // Então devemos retornar a variável proposicional
        } else if(tipo_token(token) == 0) {
            var_proposicional = token; // Salva a última variável encontrada
            continue;

        } else {
            printf("O token: %s não é válido", token);
        }
    }

    // Se nenhum operador foi encontrado, então nada foi adicionado no hashmap de operadores por nível
    if(niveis.qtd_niveis == 0) {
        // Se var_proposicional é diferente de NULL, significa que havia uma variável entre os tokens, ela será retornada
        if (var_proposicional != NULL) {
            *idx_operador_principal = 0;
            return var_proposicional;
        } else {
            // Se não havia nem uma variável nem um operador na lista de tokens passada, retorna null
            // ex: isso pode ocorrer se a lista for [")", ")"]
            return NULL;
        }

    } else {
        // Procura qual é o menor nível no hashmap
        int menor_nivel = 10000;
        int idx_menor_nivel = -1;

        // Compara todos os níveis existentes no hashmap, pega o menor nível encontrado
        for (int i = 0; i < niveis.qtd_niveis; i++) {
            int nivel_avaliado = niveis.niveis[i].key;

            if(nivel_avaliado < menor_nivel) {
                idx_menor_nivel = i;
                menor_nivel = nivel_avaliado;
            }
        }

        if (idx_menor_nivel == -1) {
            fprintf(stderr, "Erro interno: não foi possível encontrar nível mínimo.\n");
            exit(1);
        }

        // procura qual o operador de menor prioridade dentre os operadores do menor nível encontrado
        HashOpEntrada operadores_nivel = niveis.niveis[idx_menor_nivel];
        int menor_prioridade = 1000;
        OperadorInfo operador_menor_prioridade;

        for(int i = 0; i < operadores_nivel.qtd_operadores; i++) {
            OperadorInfo operador_avaliado = operadores_nivel.operadores[i];

            // A comparação deve ser menor ou igual pois com operadores de mesma prioridade, o mais á esquerda tem prioridade meior
            // Ex: p & (q1 | q2) & r -> os operadores do nível 0 são [&, &], como ambos tem a mesma prioridade, o mais á direita é o principal
            int prioridade_operador_avaliado = prioridade(operador_avaliado.operador);
            if(prioridade_operador_avaliado <= menor_prioridade) {
                menor_prioridade = prioridade_operador_avaliado;
                operador_menor_prioridade = operador_avaliado;
            }
        }
        
        // Atualiza a variável do índice do operador principal (já foi explicado anteriormente o que ele faz) e retorna o operador achado
        *idx_operador_principal = operador_menor_prioridade.index;
        return operador_menor_prioridade.operador;
    }
}