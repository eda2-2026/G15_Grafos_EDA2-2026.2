# ============================================================================
# Arquivo: Makefile
# Responsavel: Pedro Lucas (Pwdrinho)
#
# Resumo do que deve conter:
# - Regra de compilacao conectando todos os modulos em src/ com os headers em
#   include/ e gerando o executavel ./planejador (ou planejador.exe no Windows).
# ============================================================================

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude

ifeq ($(OS),Windows_NT)
    LDFLAGS = -lws2_32
    TARGET = planejador.exe
    RM = del /Q
else
    LDFLAGS =
    TARGET = planejador
    RM = rm -f
endif

SRCS = src/main.c \
       src/grafo.c \
       src/bfs.c \
       src/dfs.c \
       src/topologica.c \
       src/servidor.c

all: $(TARGET)

$(TARGET): $(SRCS) include/grafo.h include/algoritmos.h include/servidor.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS)

clean:
	$(RM) $(TARGET)
