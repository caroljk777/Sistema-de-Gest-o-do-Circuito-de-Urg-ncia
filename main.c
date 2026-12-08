#include <stdio.h>
#include <stdlib.h>
#include "header.h"

// Limpa o que sobrou no buffer do teclado (o buffer é o lixo mariana)
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Le um inteiro. So devolve quando for um inteiro valido (rejeita letras e lixo(buffer))
int lerInteiro(void) {
    int valor;
    char extra;
    int lidos;

    while (1) {
        extra = 'x';
        lidos = scanf("%d%c", &valor, &extra);

        if (extra != '\n') {
            limparBuffer();
        }
        if (lidos == 2 && extra == '\n') {
            return valor;
        }
        printf("[ERRO]: Introduza apenas um numero inteiro: ");
    }
}

// Le um decimal (usar ponto, ex: 36.5)
float lerDecimal(void) {
    float valor;
    char extra;
    int lidos;

    while (1) {
        extra = 'x';
        lidos = scanf("%f%c", &valor, &extra);

        if (extra != '\n') {
            limparBuffer();
        }
        if (lidos == 2 && extra == '\n') {
            return valor;
        }
        printf("ERRO: Introduza apenas um numero (use ponto, ex: 36.5): ");
    }
}

// Limpa o ecra (cls no Windows/Code::Blocks, clear no Mac/Linux)
void limparEcra(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif //isto foi apenas uma forma que arranjei por eu ter mac e yah
}

// Pausa ate o utilizador carregar numa tecla
void pausar(void) {
#ifdef _WIN32
    system("pause");
#else
    printf("\nPrima ENTER para continuar . . .");
    limparBuffer();      // o buffer esta vazio, por isso espera pelo Enter
#endif
}

int main(void) {
    menuPrincipal(); // Chama o menu que está no menuPrincipal.c
    return 0;
}
