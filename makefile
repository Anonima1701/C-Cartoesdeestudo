CC = gcc
CFLAGS = -std=c11 -Wall -Wextra

ifeq ($(OS),Windows_NT)
PROGRAMA = cartoes.exe
else
PROGRAMA = cartoes
endif

$(PROGRAMA): main.o cartoes.o interface.o
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

main.o: main.c cartoes.h interface.h
cartoes.o: cartoes.c cartoes.h
interface.o: interface.c interface.h cartoes.h

.PHONY: clean
clean:
	$(RM) cartoes cartoes.exe main.o cartoes.o interface.o

