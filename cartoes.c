#include "cartoes.h"

#include <stdlib.h>
#include <string.h>

//adiciona um cartao no final da lista, atualizando os ponteiros e o contador de pendentes
int adicionarCartao(Lista *lista, const char *pergunta,
                    const char *resposta) {
    Cartao *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return 0;
    }

    strcpy(novo->pergunta, pergunta);
    strcpy(novo->resposta, resposta);
    novo->anterior = lista->fim;
    novo->proximo = NULL;

    if (lista->fim != NULL) {
        lista->fim->proximo = novo;
    } else {
        lista->inicio = novo;
        lista->atual = novo;
    }
    lista->fim = novo;
    lista->pendentes++;
    return 1;
}

//marca o cartao atual como aprendido, removendo-o da lista e atualizando os ponteiros e contadores
void marcarAprendido(Lista *lista) {
    Cartao *removido = lista->atual;
    Cartao *anterior = removido->anterior;
    Cartao *proximo = removido->proximo;

    // Liga os vizinhos e atualiza as extremidades quando necessario. 
    if (anterior != NULL) {
        anterior->proximo = proximo;
    } else {
        lista->inicio = proximo;
    }

    if (proximo != NULL) {
        proximo->anterior = anterior;
    } else {
        lista->fim = anterior;
    }

    lista->atual = proximo != NULL ? proximo : anterior;
    lista->pendentes--;
    lista->aprendidos++;
    free(removido);
}

//liberar a lista
void liberarLista(Lista *lista) {
    while (lista->inicio != NULL) {
        Cartao *removido = lista->inicio;
        lista->inicio = removido->proximo;
        free(removido);
    }
    *lista = (Lista){0};
}
