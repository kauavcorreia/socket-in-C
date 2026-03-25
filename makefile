# Nome do executável
TARGET = main

# Compilador
CC = gcc

# Flags de compilação (Wall mostra todos os avisos úteis)
CFLAGS = -Wall -Wextra -g

# Arquivo fonte
SRC = main.c

# Comando padrão: compila o programa
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Comando para rodar o servidor (limpa processos antigos antes)
run: all
	@echo "Limpando instâncias antigas..."
	-@pkill -9 $(TARGET) || true
	@echo "Iniciando servidor na porta 8080..."
	./$(TARGET)

# Comando para limpar o executável
clean:
	rm -f $(TARGET)

