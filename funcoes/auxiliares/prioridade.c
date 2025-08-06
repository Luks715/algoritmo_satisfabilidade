#include <string.h>

// A função não trata da prioridade de tokens que não são operadores (como parênteses ou variáveis)
// Pois ela só é chamada depois da verificação se o token é um operador
int prioridade(const char* token) {
    if (strcmp(token, "~") == 0) return 5;
    if (strcmp(token, "&") == 0) return 4;
    if (strcmp(token, "|") == 0) return 3;
    if (strcmp(token, "->") == 0) return 2;
    if (strcmp(token, "<->") == 0) return 1;
    return 99; // Valor grande para desconhecido
}