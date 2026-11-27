#ifndef INTERFACE_H
#define INTERFACE_H

#include "cartoes.h"

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

int lerOpcao(void);
int cadastrarCartao(Lista *lista);
int estudar(Lista *lista);

#endif