# nome do executavel final
TARGET = central_despacho

# compilador e flags exigidas na disciplina
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

# todos os arquivos .c do projeto
SRCS = main.c \
       instalacao.c \
       chamados.c \
       equipes.c \
       historico.c

# transforma cada .c em um .o automaticamente
OBJS = $(SRCS:.c=.o)

# regra padrao: so digitar "make" ja compila tudo
all: $(TARGET)

# junta os .o no executavel final
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# compila cada .c separadamente (so recompila o que mudou!)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# apaga os .o e o executavel pra recompilar do zero
clean:
	rm -f $(OBJS) $(TARGET)

# compila e roda checando vazamento de memoria
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# evita conflito se existir algum arquivo com esses nomes na pasta
.PHONY: all clean valgrind