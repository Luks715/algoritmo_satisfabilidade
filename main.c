#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "funcoes/tokens/tokens.h"
#include "funcoes/arvore/arvore_sintatica.h"
#include "funcoes/avaliar.h"

// Função que recebe o resultado da satisfabilidade, a fórmula e o hash com os valores que valorizam a fórmula
void print_resultado(bool satisfativel, HashVariaveis* variaveis) {
    if (satisfativel) {
        printf("SIM,[");
        for (int i = 0; i < variaveis->qtd_variaveis; i++) {
            printf("[%s,%s]", 
                   variaveis->variaveis[i].nome, 
                   variaveis->variaveis[i].valor ? "V" : "F");
            if (i != variaveis->qtd_variaveis - 1) {
                printf(",");
            }
        }
        printf("]\n");
    } else {
        printf("NAO\n");
    }
}

// Função que gera a string com o resultado
char* gera_string_resultado(bool satisfativel, HashVariaveis* variaveis) {
    char buffer[1024];  // buffer temporário
    if (satisfativel) {
        strcpy(buffer, "SIM,[");
        for (int i = 0; i < variaveis->qtd_variaveis; i++) {
            char temp[128];
            snprintf(temp, sizeof(temp), "[%s,%s]%s", 
                     variaveis->variaveis[i].nome, 
                     variaveis->variaveis[i].valor ? "V" : "F",
                     i != variaveis->qtd_variaveis - 1 ? "," : "");
            strcat(buffer, temp);
        }
        strcat(buffer, "]\n");
    } else {
        strcpy(buffer, "NAO\n");
    }
    return strdup(buffer);  // duplica a string para uso posterior
}

// Função que libera a árvore
void liberar_arvore(Node* raiz) {
    if (raiz == NULL) return;
    
    liberar_arvore(raiz->esquerda);
    liberar_arvore(raiz->direita);
    
    if (raiz->variavel != NULL) free(raiz->variavel);
    if (raiz->operacao != NULL) free(raiz->operacao);
    free(raiz);
}

int main(){
    FILE *arquivo;
    char linha[1000];   // pega os 1000 primeiros caracteres da linha, haverá erro se a fórmula for maior que isso

    // Abre o arquivo input.txt para ler as fórmulas
    arquivo = fopen("input.txt", "r");

    // Vetor de strings para guardar os resultados
    char** resultados = NULL;
    int capacidade = 10;
    int total_resultados = 0;
    resultados = malloc(capacidade * sizeof(char*));

    if (arquivo == NULL){
        perror("Erro ao abrir o arquivo");
        return 1;
    }

    // Enquanto houver linhas no arquivo, executa o código a seguir
    while(fgets(linha, sizeof(linha), arquivo) != NULL){
        // Chama a função que transforma a linha/fórmula e uma lista de tokens
        int qtd_tokens = 0;
        char** lista_tokens = tokens(linha, &qtd_tokens);


        // Chama a função que monta a árvore sintática com base na lista de tokens e registra as variáveis
        HashVariaveis variaveis;
        variaveis.qtd_variaveis = 0;
        Node* arvore_formula = arvore_sintatica(lista_tokens, qtd_tokens, &variaveis);

        // Liberar tokens depois de criar a árvore
        for (int i = 0; i < qtd_tokens; i++) {
            free(lista_tokens[i]);
        }
        free(lista_tokens);

        // Calcula todas as combinações possíveis de valorações para as variáveis, 
        // essa operação de andar com os bits para a esquerda é numericamente igual à multiplicar por 2 em números de base 2
        int n_combinacoes = 1 << variaveis.qtd_variaveis;
        bool satisfativel = false;

        // Cria o bitmask com base nas variáveis, por exemplo, p & -q & r
        // se temos 3 variáveis proposicioanais, o bitmask será iniciado com 000
        // Se [[p, F], [q, F], [r, F]] não satisfaz a fórmula, soma-se 1 ao bitmask, ou seja, tenta 001, depois 010, depois 011, depois 100, etc...
        // Segue essa mesma lógica até achar uma combinação que satisfaça a fórmula (101) ou tente todas as combinações (quando o bitmask for 111)
        for (int mascara = 0; mascara < n_combinacoes; mascara++) {
            // Atualiza valores do bitmask
            for(int i = 0; i < variaveis.qtd_variaveis; i++){
                bool valor = (mascara & (1 << i)) != 0;
                variaveis.variaveis[i].valor = valor;
            }

            // Avaliar fórmula utilizando as valorações atuais do bitmask, se falhar, tenta a próxima
            if(avaliar(arvore_formula, &variaveis)){
                satisfativel = true;
                break;
            }
        }
        char* resultado_str = gera_string_resultado(satisfativel, &variaveis);  // printa o resultado

        if (total_resultados == capacidade) {
            capacidade *= 2;
            resultados = realloc(resultados, capacidade * sizeof(char*));
        }

        resultados[total_resultados++] = resultado_str;

        liberar_arvore(arvore_formula);
    }

    fclose(arquivo);

    // Escreve todos os resultados no arquivo de saída
    FILE* out = fopen("output.txt", "w");
    if (!out) {
        perror("Erro ao abrir output.txt");
        return 1;
    }

    for (int i = 0; i < total_resultados; i++) {
        fputs(resultados[i], out);
        free(resultados[i]);  // libera cada string
    }
    free(resultados);         // libera vetor de ponteiros
    fclose(out);

    return 0;
}