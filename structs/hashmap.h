#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdbool.h>
#define MAX_OPERADORES 100
#define MAX_ENTRADA 100

// Struct utilizada para armazenar um operador e seu índice na lista de tokens
typedef struct {
    const char* operador;
    int index;
} OperadorInfo;

// Struct utilizada para armazenar todos os operadores que estão no mesmo nível (o nível é a key)
typedef struct {
    int key;
    OperadorInfo operadores[MAX_OPERADORES]; // Espaço para armazenar os operadores em um determinado nível
    int qtd_operadores;                      // Valor que armazena a quantidade de operadores em cada nível
} HashOpEntrada;

// Struct utilizada para armazenar todos os níveis
typedef struct {
    HashOpEntrada niveis[MAX_ENTRADA]; // Espaço para guardar a struct com key e o vetor de operadores
    int qtd_niveis;                           // Variável que armazena quantos níveis estão armazenados
} HashOperadores;

//----------------------------------------------------------------------------------------------

// Struct utilizada para armazenar uma variável proposicional e sua valoração
typedef struct {
    const char* nome;  // nome da variável proposicional
    bool valor;  // true ou false
} Variavel;

// Struct utilizada para armazeanr todas as variáveis proposicionais encontradas na fórmula e suas valorações
typedef struct {
    int qtd_variaveis;
    Variavel variaveis[MAX_ENTRADA];
} HashVariaveis;

#endif
