#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cartoes.h"
#include "interface.h"

//defines das cores 
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define TAM_TEXTO 256
//cartoes exemplos
int main(void) {
    Lista lista = {0};
    if (!adicionarCartao(&lista, "O que cada no de uma lista dupla guarda?",
                         "Os dados e os ponteiros para o anterior e o proximo.") ||
        !adicionarCartao(&lista, "Qual ponteiro permite voltar?", "anterior") ||
        !adicionarCartao(&lista, "Qual funcao libera memoria em C?", "free")) {
        fputs("Nao foi possivel carregar os cartoes de exemplo.\n", stderr);
        liberarLista(&lista);
        return EXIT_FAILURE;
    }

    //interface principal
    int executando = 1;
    while (executando) {
        puts(ANSI_COLOR_CYAN "\n========== CARTOES DE ESTUDO ==========" ANSI_COLOR_RESET);
        printf("Pendentes: %zu | Aprendidos: %zu\n",
               lista.pendentes, lista.aprendidos);
        puts(ANSI_COLOR_GREEN "\n1 - Iniciar / continuar cartoes" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_YELLOW "2 - Cadastrar novo cartao" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_RED "0 - Sair" ANSI_COLOR_RESET);

        switch (lerOpcao()) {
            case '1':
                executando = estudar(&lista);
                break;
            case '2':
                executando = cadastrarCartao(&lista);
                break;
            case '0':
            case EOF:
                executando = 0;
                break;
            default:
                puts(ANSI_COLOR_RED "Opcao invalida." ANSI_COLOR_RESET);
        }
    }

    liberarLista(&lista);
    puts(ANSI_COLOR_YELLOW "Sessao de estudo encerrada." ANSI_COLOR_RESET);
    return EXIT_SUCCESS;
}
