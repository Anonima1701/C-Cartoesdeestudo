#ifndef CARTOES_H
#define CARTOES_H

#include <stddef.h>

#define TAM_TEXTO 256

typedef struct Cartao {
    char pergunta[TAM_TEXTO];
    char resposta[TAM_TEXTO];
    struct Cartao *anterior;
    struct Cartao *proximo;
} Cartao;

typedef struct {
    Cartao *inicio;
    Cartao *fim;
    Cartao *atual;
    size_t pendentes;
    size_t aprendidos;
} Lista;

int adicionarCartao(Lista *lista, const char *pergunta, const char *resposta);
void marcarAprendido(Lista *lista);
void liberarLista(Lista *lista);

#endif
