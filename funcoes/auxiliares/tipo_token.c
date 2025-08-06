#include <string.h>

// Retorna 1 se o token for um operador e 0 se for outra coisa
int tipo_token(const char* token) {
    if (strcmp(token, "~") == 0 || strcmp(token, "&") == 0 || strcmp(token, "|") == 0 || 
        strcmp(token, "->") == 0 || strcmp(token, "<->") == 0) return 1;
    return 0; // Valor grande para desconhecido
}