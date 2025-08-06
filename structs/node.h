#ifndef NODE_H
#define NODE_H

// Struct utilizada para montar a árvore sintática
typedef struct Node {
    int tipo;                    // 0 = armazena variável proposicional; 1 = armazena operador
    char* operacao;              // atributo da Struct que armazena o operador da FBF (~, &, |, ->, <->)
    char* variavel;              // atributo que armazena a variável proposicional
    struct Node* esquerda;
    struct Node* direita;
} Node;

#endif