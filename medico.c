//aqui é o perfil do medico

#include "header.h"

//FUNCAO- verficar se ha vaga para utente
int procurarEmConsulta(void) {
    for (int i = 0; i < totalUtentes; i++) {
        if (listaUtentes[i].estado == EM_CONSULTA) {
            return i;
        }
    }
    return -1;
}
int temPrioridade(utente a, utente b) {
    if (a.cor != b.cor) {
        return a.cor < b.cor;
    }
    int refA = (a.canal != 4);
    int refB = (b.canal != 4);
    if (refA != refB) {
        return refA > refB;
    }
    int minA = a.hora * 60 + a.minuto;
    int minB = b.hora * 60 + b.minuto;
    return minA < minB;
}

void medico (void) {
    int opcao;

    do {
        system("cls");
        printf("\n**********************************************\n");
        printf("\n************** PERFIL MEDICO *****************\n");
        printf("\n**********************************************\n\n\n");
        printf("1 - Chamar Proximo Utente\n");
        printf("2 - Dar Alta (Consulta)\n");
        printf("3 - Sala de Emergencia\n");
        printf("4 - Sala de Observacao\n");
        printf("5 - Monitorizacao de Sinais Vitais\n");
        printf("0 - Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        opcao = lerInteiro();

        switch(opcao) {
            case 1:
                if (procurarEmConsulta() != -1) {
                    printf("[ERRO]: O medico esta a atender um utente. De alta primeiro.\n");
                } else {
                    int melhor = -1;
                    for (int i = 0; i < totalUtentes; i++) {
                        if (listaUtentes[i].estado == AGUARDA_CONSULTA) {
                            if (melhor == -1 || temPrioridade(listaUtentes[i], listaUtentes[melhor])) {
                                melhor = i;
                            }
                        }
                    }
                    if (melhor == -1) {
                        printf("Nao ha utentes a aguardar consulta.\n");
                    } else {
                        do {
                            printf("Hora da chamada:\n");
                            printf("Hora (0-23): ");
                            listaUtentes[melhor].horaChamada = lerInteiro();
                            printf("Minuto (0-59): ");
                            listaUtentes[melhor].minutoChamada = lerInteiro();
                        } while (listaUtentes[melhor].horaChamada < 0 || listaUtentes[melhor].horaChamada > 23 ||
                                 listaUtentes[melhor].minutoChamada < 0 || listaUtentes[melhor].minutoChamada > 59);

                        listaUtentes[melhor].estado = EM_CONSULTA;
                        printf("Utente chamado: %s (ID %d)\n", listaUtentes[melhor].nome, listaUtentes[melhor].id);
                    }
                }
                pausar();
                break;

            case 2:
                {
                    int pos = procurarEmConsulta();
                    if (pos == -1) {
                        printf("Nao ha nenhum utente em consulta.\n");
                    } else {
                        printf("A dar alta a: %s\n", listaUtentes[pos].nome);
                        do {
                            printf("Hora da alta:\n");
                            printf("Hora (0-23): ");
                            listaUtentes[pos].horaAlta = lerInteiro();
                            printf("Minuto (0-59): ");
                            listaUtentes[pos].minutoAlta = lerInteiro();
                        } while (listaUtentes[pos].horaAlta < 0 || listaUtentes[pos].horaAlta > 23 ||
                                 listaUtentes[pos].minutoAlta < 0 || listaUtentes[pos].minutoAlta > 59);

                        listaUtentes[pos].estado = ALTA_MEDICA;
                        printf("Alta registada. Medico livre.\n");
                    }
                }
                pausar();
                break;

            case 3:
                {
                    int contador = 0;
                    for (int i = 0; i < totalUtentes; i++) {
                        if (listaUtentes[i].estado == SALA_EMERGENCIA) {
                            printf("ID: %d | Nome: %s | Temp: %.1f | SpO2: %d | FC: %d\n", listaUtentes[i].id, listaUtentes[i].nome,
                                   listaUtentes[i].temperatura, listaUtentes[i].spo2, listaUtentes[i].fc);
                            contador++;
                        }
                    }
                    if (contador == 0) {
                        printf("Nao ha utentes na sala de emergencia.\n");
                    } else {
                        int idEscolhido, encontrado = 0;
                        printf("\nID do utente a transferir para a Sala de Observacao (0 para cancelar): ");
                        idEscolhido = lerInteiro();
                        for (int i = 0; i < totalUtentes && idEscolhido != 0; i++) {
                            if (listaUtentes[i].id == idEscolhido && listaUtentes[i].estado == SALA_EMERGENCIA) {
                                do {
                                    printf("Hora da transferencia:\n");
                                    printf("Hora (0-23): ");
                                    listaUtentes[i].horaObservacao = lerInteiro();
                                    printf("Minuto (0-59): ");
                                    listaUtentes[i].minutoObservacao = lerInteiro();
                                } while (listaUtentes[i].horaObservacao < 0 || listaUtentes[i].horaObservacao > 23 ||
                                         listaUtentes[i].minutoObservacao < 0 || listaUtentes[i].minutoObservacao > 59);

                                listaUtentes[i].estado = SALA_OBSERVACAO;
                                printf("Utente transferido para a Sala de Observacao.\n");
                                encontrado = 1;
                            }
                        }
                        if (idEscolhido != 0 && encontrado == 0) {
                            printf("ID invalido ou utente nao esta na sala de emergencia.\n");
                        }
                    }
                }
                pausar();
                break;

            case 4:
                {
                    int contador = 0;
                    for (int i = 0; i < totalUtentes; i++) {
                        if (listaUtentes[i].estado == SALA_OBSERVACAO) {
                            printf("ID: %d | Nome: %s | Temp: %.1f | SpO2: %d | FC: %d\n", listaUtentes[i].id, listaUtentes[i].nome,
                                   listaUtentes[i].temperatura, listaUtentes[i].spo2, listaUtentes[i].fc);
                            contador++;
                        }
                    }
                    if (contador == 0) {
                        printf("Nao ha utentes na sala de observacao.\n");
                    } else {
                        int idEscolhido, encontrado = 0;
                        printf("\nID do utente a dar alta (0 para cancelar): ");
                        idEscolhido = lerInteiro();
                        for (int i = 0; i < totalUtentes && idEscolhido != 0; i++) {
                            if (listaUtentes[i].id == idEscolhido && listaUtentes[i].estado == SALA_OBSERVACAO) {
                                do {
                                    printf("Hora da alta:\n");
                                    printf("Hora (0-23): ");
                                    listaUtentes[i].horaAlta = lerInteiro();
                                    printf("Minuto (0-59): ");
                                    listaUtentes[i].minutoAlta = lerInteiro();
                                } while (listaUtentes[i].horaAlta < 0 || listaUtentes[i].horaAlta > 23 ||
                                         listaUtentes[i].minutoAlta < 0 || listaUtentes[i].minutoAlta > 59);

                                listaUtentes[i].estado = ALTA_MEDICA;
                                printf("Alta registada.\n");
                                encontrado = 1;
                            }
                        }
                        if (idEscolhido != 0 && encontrado == 0) {
                            printf("ID invalido ou utente nao esta na sala de observacao.\n");
                        }
                    }
                }
                pausar();
                break;

            case 5:
                {
                    int contador = 0;
                    for (int i = 0; i < totalUtentes; i++) {
                        if (listaUtentes[i].estado == EM_CONSULTA ||
                            listaUtentes[i].estado == SALA_EMERGENCIA ||
                            listaUtentes[i].estado == SALA_OBSERVACAO) {
                            printf("ID: %d | Nome: %s | Temp: %.1f | SpO2: %d | FC: %d\n", listaUtentes[i].id, listaUtentes[i].nome,
                                   listaUtentes[i].temperatura, listaUtentes[i].spo2, listaUtentes[i].fc);
                            contador++;
                        }
                    }
                    if (contador == 0) {
                        printf("Nenhum utente sob responsabilidade do medico.\n");
                    }
                }
                pausar();
                break;

            case 0:
                break;

            default:
                printf("Opcao invalida. Tente novamente.\n");
                pausar();
        }
    } while(opcao != 0);
}