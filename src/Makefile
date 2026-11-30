# Compila todos os .c deste diretorio.
# Novos arquivos .c sao incluidos automaticamente (wildcard em tempo de build).

CC     = gcc
CFLAGS = -fdiagnostics-color=always -g
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET = main
SRCS  := $(wildcard *.c)
HDRS  := $(wildcard *.h)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o $@ $(LDLIBS)

.PHONY: all run clean
all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
