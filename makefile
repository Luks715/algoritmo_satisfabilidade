# Nome do executável
EXEC = main

# Compilador
CC = gcc

# Flags de compilação
CFLAGS = -Wall -Wextra -g

# Fontes principais
SRC = main.c \
      funcoes/tokens/tokens.c \
      funcoes/tokens/parser.c \
      funcoes/arvore/arvore_sintatica.c \
      funcoes/avaliar.c \
      funcoes/auxiliares/busca_variavel.c \
      funcoes/auxiliares/tipo_token.c \
      funcoes/auxiliares/prioridade.c

# Objetos (substitui .c por .o)
OBJ = $(SRC:.c=.o)

# Regra padrão
all: $(EXEC)

# Regra para gerar o executável
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Regra para compilar arquivos .c em .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza
clean:
	rm -f $(OBJ) $(EXEC)

# Facilitar rodar o programa
run: $(EXEC)
	./$(EXEC)

# Facilitar rebuild completo
rebuild: clean all

.PHONY: all clean run rebuild
