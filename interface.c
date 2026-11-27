#include "interface.h"

#include <stdio.h>
#include <string.h>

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

int lerOpcao(void) {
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

int cadastrarCartao(Lista *lista) {
    char pergunta[TAM_TEXTO];
    char resposta[TAM_TEXTO];

    puts("\n=== CADASTRAR CARTAO ===");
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

int estudar(Lista *lista) {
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
