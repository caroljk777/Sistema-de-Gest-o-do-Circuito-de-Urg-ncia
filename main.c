#include <stdio.h>
#include <stdlib.h>
#include "header.h"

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

// Pede hora e minuto, validando 0-23 e 0-59.
// A hora tem de ser igual ou posterior ao minimo (horaMin:minutoMin).
// Se nao houver minimo, chamar com 0 e 0.
void lerHora(int *hora, int *minuto, int horaMin, int minutoMin) {
    int valido = 0;

    while (valido == 0) {
        printf("Hora (0-23): ");
        *hora = lerInteiro();
        printf("Minuto (0-59): ");
        *minuto = lerInteiro();

        if (*hora < 0 || *hora > 23 || *minuto < 0 || *minuto > 59) {
            printf("[ERRO]: Hora invalida.\n");
        } else if (*hora * 60 + *minuto < horaMin * 60 + minutoMin) {
            printf("[ERRO]: A hora nao pode ser antes de %02d:%02d.\n", horaMin, minutoMin);
        } else {
            valido = 1;
        }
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
        printf("[ERRO]: Introduza apenas um numero (use ponto, ex: 36.5): ");
    }
}

// Limpa o ecra (cls no Windows/Code::Blocks, clear no Mac/Linux)
void limparEcra(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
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
    menuPrincipal(); // Chama o menu que esta no menuPrincipal.c
    return 0;
}