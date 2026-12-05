# ============================================================================
# Arquivo: Makefile
# Responsavel: Pedro Lucas (Pwdrinho)
#
# Resumo do que deve conter:
# - Regra de compilacao conectando todos os modulos em src/ com os headers em
#   include/ e gerando o executavel ./planejador.
# ============================================================================

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude

SRCS = src/main.c \
       src/grafo.c \
       src/bfs.c \
       src/bipartido.c \
       src/dfs.c \
       src/kosaraju.c \
       src/topologica.c \
       src/servidor.c

TARGET = planejador

all: $(TARGET)

$(TARGET): $(SRCS) include/grafo.h include/algoritmos.h include/servidor.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
