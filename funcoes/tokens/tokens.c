#include <stdlib.h>  // malloc, free, strdup
#include <string.h>  // strncpy, strdup
#include <ctype.h>   // isspace, isdigit

// Transforma uma lista de char em uma lista de Tokens, a criação da árvore sintática é feita com a lista de tokens
char** tokens(const char* formula, int* qtd_tokens) {
    char** lista_tokens = malloc(100 * sizeof(char*)); // espaço para até 100 tokens, por exemplo
    int i = 0;          // índice para percorrer a fórmula
    int count = 0;      // quantidade de tokens encontrados

    while (formula[i] != '\0') {
        if (isspace(formula[i])) {
            i++;
            continue;
        }
        // Se o char avaliado for um desses, eles são um token, portanto, são criados e adicionados na lista
        if (formula[i] == '(' || formula[i] == ')' || formula[i] == '~' || formula[i] == '&' || formula[i] == '|') {
            // Token de apenas um caractere
            char temp[2] = {formula[i], '\0'};
            lista_tokens[count++] = strdup(temp);  //strdup cria uma cópia da string na heap e retorna o ponteiro para o primeiro char da string
            i++;
        
        // Se o char avaliado for - e o próximo char depois dele for >, é o token de implicação
        } else if (formula[i] == '-' && formula[i+1] == '>') {
            // cria a string do token com strdup, explicado anteriormente, e retorna seu ponteiro
            lista_tokens[count++] = strdup("->");
            i += 2;
        
        // Para quando o token for <->
        } else if (formula[i] == '<' && formula[i+1] == '-' && formula[i+2] == '>') {
            // mesmo procedimento feito anteriormente
            lista_tokens[count++] = strdup("<->");
            i += 3;
        
        // Caso o char avaliado for uma das letras utilizadas nas variávaeis proposicionais
        // Avalia todos os próximos char para verificar o número, pois variáveis propisicionais seguem o padrão
        // ex: p, p1, q12, s385, s, r12
        } else if (formula[i] == 'p' || formula[i] == 'q' || formula[i] == 'r' || formula[i] == 's') {
            // Variável proposicional = letra + dígitos (mas os dígitos são opcionais)
            int start = i;
            i++;
            while (isdigit(formula[i])) i++;
            int len = i - start;

            char* var = malloc(len + 1);
            strncpy(var, formula + start, len);
            var[len] = '\0';
            lista_tokens[count++] = var;
            
        } else {
            // caractere inválido ou não esperado
            i++;
        }
    }

    // Atualiza a variável qtd_tokens, ela será utilizada para a criação da árvore, e retorna a lista de tokens
    *qtd_tokens = count;
    return lista_tokens;
}
