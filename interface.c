#include "interface.h"

#include <stdio.h>
#include <string.h>

//ler o texto digitado pelo usuario, com tratamento de erros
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
        puts(ANSI_COLOR_CYAN "Digite algum texto." ANSI_COLOR_RESET);
    }
}

//ler a opcao digitada pelo usuario, com tratamento de erros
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
//Cadastrar cartao
int cadastrarCartao(Lista *lista) {
    char pergunta[TAM_TEXTO];
    char resposta[TAM_TEXTO];

    puts("\n=== CADASTRAR CARTAO ===");
    if (!lerTexto("Pergunta: ", pergunta, sizeof pergunta) ||
        !lerTexto("Resposta: ", resposta, sizeof resposta)) {
        return 0;
    }

    if (adicionarCartao(lista, pergunta, resposta)) {
        puts(ANSI_COLOR_GREEN "Cartao cadastrado!" ANSI_COLOR_RESET);
    } else {
        puts(ANSI_COLOR_RED "Memoria insuficiente para cadastrar o cartao." ANSI_COLOR_RESET);
    }
    return 1;
}

int estudar(Lista *lista) {
    if (lista->atual == NULL) {
        puts(ANSI_COLOR_CYAN "Nenhum cartao pendente. Cadastre um cartao no menu inicial." ANSI_COLOR_RESET);
        return 1;
    }
//mostra a resposta do cartao, se o usuario quiser, e permite navegar entre os cartoes
    int mostrarResposta = 0;
    while (lista->atual != NULL) {
        puts(ANSI_COLOR_CYAN "\n========== ESTUDAR CARTOES ==========" ANSI_COLOR_RESET);
        printf("Pendentes: %zu | Aprendidos: %zu\n",
               lista->pendentes, lista->aprendidos);
        printf("\nPergunta: %s\n", lista->atual->pergunta);
        if (mostrarResposta) {
            printf("Resposta: %s\n", lista->atual->resposta);
        }

        puts(ANSI_COLOR_GREEN "\n1 - Revelar resposta" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_YELLOW "2 - Proximo cartao" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_YELLOW "3 - Voltar ao cartao anterior" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_GREEN "4 - Marcar como aprendido e retirar" ANSI_COLOR_RESET);
        puts(ANSI_COLOR_RED "0 - Voltar ao menu inicial" ANSI_COLOR_RESET);

        switch (lerOpcao()) {
            case '1':
                mostrarResposta = 1;
                break;
            case '2':
                if (lista->atual->proximo != NULL) {
                    lista->atual = lista->atual->proximo;
                    mostrarResposta = 0;
                } else {
                    puts(ANSI_COLOR_CYAN "Voce ja esta no ultimo cartao." ANSI_COLOR_RESET);
                }
                break;
            case '3':
                if (lista->atual->anterior != NULL) {
                    lista->atual = lista->atual->anterior;
                    mostrarResposta = 0;
                } else {
                    puts(ANSI_COLOR_YELLOW "Voce ja esta no primeiro cartao." ANSI_COLOR_RESET);
                }
                break;
            case '4':
                marcarAprendido(lista);
                mostrarResposta = 0;
                puts(ANSI_COLOR_GREEN "Cartao retirado da sequencia de estudo." ANSI_COLOR_RESET);
                break;
            case '0':
                return 1;
            case EOF:
                return 0;
            default:
                puts(ANSI_COLOR_RED "Opcao invalida." ANSI_COLOR_RESET);
        }
    }

    puts(ANSI_COLOR_GREEN "\nVoce aprendeu todos os cartoes!" ANSI_COLOR_RESET);
    return 1;
}
