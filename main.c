#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"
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

static int lerTexto(const char *rotulo, char *texto, size_t capacidade) {
    for (;;) {
        printf("%s", rotulo);
        if (fgets(texto, capacidade, stdin) == NULL) {
            return 0;
        }

        char *quebra = strchr(texto, '\n');
        if (quebra != NULL) {
            *quebra = '\0';
        } else {
            int caractere = getchar();
            if (caractere != '\n' && caractere != EOF) {
                while (caractere != '\n' && caractere != EOF) {
                    caractere = getchar();
                }
                printf("Digite ate %zu bytes de texto.\n", capacidade - 1);
                continue;
            }
        }

        if (texto[strspn(texto, " \t\r")] != '\0') {
            return 1;
        }
        puts("Digite algum texto.");
    }
}

static int lerOpcao(void) {
    char entrada[32];
    if (!lerTexto("Opcao: ", entrada, sizeof entrada)) {
        return EOF;
    }

    char opcao, extra;
    if (sscanf(entrada, " %c %c", &opcao, &extra) != 1) {
        return '?';
    }
    return opcao;
}

static int adicionarCartao(Lista *lista, const char *pergunta,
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

static void marcarAprendido(Lista *lista) {
    Cartao *removido = lista->atual;
    Cartao *anterior = removido->anterior;
    Cartao *proximo = removido->proximo;

    /* Liga os vizinhos e atualiza as extremidades quando necessario. */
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

static void liberarLista(Lista *lista) {
    while (lista->inicio != NULL) {
        Cartao *removido = lista->inicio;
        lista->inicio = removido->proximo;
        free(removido);
    }
    *lista = (Lista){0};
}

static int cadastrarCartao(Lista *lista) {
    char pergunta[TAM_TEXTO];
    char resposta[TAM_TEXTO];

    puts("\n=== CADASTRAR CARTAO ===" );
    if (!lerTexto("Pergunta: ", pergunta, sizeof pergunta) ||
        !lerTexto("Resposta: ", resposta, sizeof resposta)) {
        return 0;
    }

    if (adicionarCartao(lista, pergunta, resposta)) {
        puts("Cartao cadastrado!");
    } else {
        puts("Memoria insuficiente para cadastrar o cartao.");
    }
    return 1;
}

static int estudar(Lista *lista) {
    if (lista->atual == NULL) {
        puts("Nenhum cartao pendente. Cadastre um cartao no menu inicial.");
        return 1;
    }

    int mostrarResposta = 0;
    while (lista->atual != NULL) {
        puts("\n========== ESTUDAR CARTOES ==========");
        printf("Pendentes: %zu | Aprendidos: %zu\n",
               lista->pendentes, lista->aprendidos);
        printf("\nPergunta: %s\n", lista->atual->pergunta);
        if (mostrarResposta) {
            printf("Resposta: %s\n", lista->atual->resposta);
        }

        puts("\n1 - Revelar resposta");
        puts("2 - Proximo cartao");
        puts("3 - Voltar ao cartao anterior");
        puts("4 - Marcar como aprendido e retirar");
        puts("0 - Voltar ao menu inicial");

        switch (lerOpcao()) {
            case '1':
                mostrarResposta = 1;
                break;
            case '2':
                if (lista->atual->proximo != NULL) {
                    lista->atual = lista->atual->proximo;
                    mostrarResposta = 0;
                } else {
                    puts("Voce ja esta no ultimo cartao.");
                }
                break;
            case '3':
                if (lista->atual->anterior != NULL) {
                    lista->atual = lista->atual->anterior;
                    mostrarResposta = 0;
                } else {
                    puts("Voce ja esta no primeiro cartao.");
                }
                break;
            case '4':
                marcarAprendido(lista);
                mostrarResposta = 0;
                puts("Cartao retirado da sequencia de estudo.");
                break;
            case '0':
                return 1;
            case EOF:
                return 0;
            default:
                puts("Opcao invalida.");
        }
    }

    puts("\nVoce aprendeu todos os cartoes!");
    return 1;
}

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
                puts("Opcao invalida.");
        }
    }

    liberarLista(&lista);
    puts("Sessao de estudo encerrada.");
    return EXIT_SUCCESS;
}
