#include "header.h"

void menuPrincipal(void) {
    int opcao;

    do {
        limparEcra();
        printf("\n**********************************************\n");
        printf("*************** MENU PRINCIPAL ***************\n");
        printf("**********************************************\n\n");
        printf("1 - Administracao\n");
        printf("2 - Enfermagem\n");
        printf("3 - Medico\n");
        printf("4 - Gestao\n");
        printf("5 - Sair\n");
        printf("Escolha uma opcao: ");
        opcao = lerInteiro();
        switch(opcao) {
            case 1:
                administracao(); // Entra no ficheiro administracao.c
                break;
            case 2:
                enfermagem();
                break;
            case 3:
                medico();
                break;
            case 4:
                gestao();
                break;
            case 5:
                printf("Final de turno, a sair..\n");
                break;
            default:
                printf("[ERRO]: Opcao invalida. Tente novamente.\n");
                pausar();
        }
    } while(opcao != 5);
}