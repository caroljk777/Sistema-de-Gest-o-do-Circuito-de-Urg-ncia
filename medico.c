//aqui e o perfil do medico

#include "header.h"

//FUNCAO- devolve quem esta em consulta, -1 se o medico estiver livre
int procurarEmConsulta(void) {
    for (int i = 0; i < totalUtentes; i++) {
        if (listaUtentes[i].estado == EM_CONSULTA) {
            return i;
        }
    }
    return -1;
}

// Devolve 1 se o utente a deve ser chamado antes do b. Criterios por ordem:
// 1) menor cor (0 = vermelho ... 3 = verde, menor numero = mais urgente)
// 2) referenciado (canal 1, 2 ou 3) antes de iniciativa propria (canal 4)
// 3) admitido ha mais tempo (hora de admissao convertida em minutos)
int temPrioridade(utente a, utente b) {
    // 1.o criterio: gravidade
    if (a.cor != b.cor) {
        return a.cor < b.cor;
    }
    // 2.o criterio: refA/refB valem 1 se for referenciado, 0 se for iniciativa propria
    int refA = (a.canal != 4);
    int refB = (b.canal != 4);
    if (refA != refB) {
        return refA > refB;
    }
    // 3.o criterio: converte hora e minuto num unico numero para comparar
    int minA = a.hora * 60 + a.minuto;
    int minB = b.hora * 60 + b.minuto;
    return minA < minB;
}

void medico (void) {
    int opcao;

    do {
        limparEcra();
        printf("\n**********************************************\n");
        printf("**************** PERFIL MEDICO ***************\n");
        printf("**********************************************\n\n");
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
                limparEcra();
                 // bloqueio de ocupacao: so chama outro utente se o medico estiver livre
                if (procurarEmConsulta() != -1) {
                    printf("[ERRO]: O medico esta a atender um utente. De alta primeiro.\n");
                } else {
                    // melhor = posicao do melhor candidato ate agora (-1 = ainda nenhum).
                    // Cada utente que aguarda consulta e comparado com o melhor atual; se tiver prioridade, passa a ser o melhor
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
                        printf("Hora da chamada:\n");
                        lerHora(&listaUtentes[melhor].horaChamada, &listaUtentes[melhor].minutoChamada, listaUtentes[melhor].horaTriagem, listaUtentes[melhor].minutoTriagem);

                    // Em consulta: so a partir daqui o utente deixa de aguardar, e o medico fica ocupado
                        listaUtentes[melhor].estado = EM_CONSULTA;
                        printf("Utente chamado: %s (ID %d)\n", listaUtentes[melhor].nome, listaUtentes[melhor].id);
                    }
                }
                pausar();
                break;

            case 2:
                {
                    limparEcra();
                    int pos = procurarEmConsulta();
                    if (pos == -1) {
                        printf("Nao ha nenhum utente em consulta.\n");
                    } else {
                        printf("A dar alta a: %s\n", listaUtentes[pos].nome);
                        printf("Hora da alta:\n");
                        lerHora(&listaUtentes[pos].horaAlta, &listaUtentes[pos].minutoAlta, listaUtentes[pos].horaChamada, listaUtentes[pos].minutoChamada);

                         // Alta da consulta: depois de ficar ALTA_MEDICA, procurarEmConsulta ja devolve -1 e o medico fica livre
                        listaUtentes[pos].estado = ALTA_MEDICA;
                        printf("Alta registada. Medico livre.\n");
                    }
                }
                pausar();
                break;

            case 3:
                {
                    limparEcra();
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
                        // Lista os utentes da sala; depois o medico escolhe um pelo ID (0 cancela)
                        // encontrado = 1 se o ID escolhido existir e estiver mesmo nessa sala
                        int idEscolhido, encontrado = 0;
                        printf("\nID do utente a transferir para a Sala de Observacao (0 para cancelar): ");
                        idEscolhido = lerInteiro();
                        for (int i = 0; i < totalUtentes && idEscolhido != 0; i++) {
                            if (listaUtentes[i].id == idEscolhido && listaUtentes[i].estado == SALA_EMERGENCIA) {
                                printf("Hora da transferencia:\n");
                                lerHora(&listaUtentes[i].horaObservacao, &listaUtentes[i].minutoObservacao, listaUtentes[i].horaEmergencia, listaUtentes[i].minutoEmergencia);

                                listaUtentes[i].estado = SALA_OBSERVACAO;
                                printf("Utente transferido para a Sala de Observacao.\n");
                                encontrado = 1;
                            }
                        }
                        if (idEscolhido != 0 && encontrado == 0) {
                            printf("[ERRO]: ID invalido ou utente nao esta na sala de emergencia.\n");
                        }
                    }
                }
                pausar();
                break;

            case 4:
                {
                    limparEcra();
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
                        // Lista os utentes da sala; depois o medico escolhe um pelo ID (0 cancela)
                        // encontrado = 1 se o ID escolhido existir e estiver mesmo nessa sala
                        int idEscolhido, encontrado = 0;
                        printf("\nID do utente a dar alta (0 para cancelar): ");
                        idEscolhido = lerInteiro();
                        for (int i = 0; i < totalUtentes && idEscolhido != 0; i++) {
                            if (listaUtentes[i].id == idEscolhido && listaUtentes[i].estado == SALA_OBSERVACAO) {
                                printf("Hora da alta:\n");
                                lerHora(&listaUtentes[i].horaAlta, &listaUtentes[i].minutoAlta, listaUtentes[i].horaObservacao, listaUtentes[i].minutoObservacao);

                                listaUtentes[i].estado = ALTA_MEDICA;
                                printf("Alta registada.\n");
                                encontrado = 1;
                            }
                        }
                        if (idEscolhido != 0 && encontrado == 0) {
                            printf("[ERRO]: ID invalido ou utente nao esta na sala de observacao.\n");
                        }
                    }
                }
                pausar();
                break;

            case 5:
            // Grelha de sinais vitais: so utentes sob responsabilidade do medico (consulta, emergencia, observacao)
                {
                    limparEcra();
                    int contador = 0;
                    for (int i = 0; i < totalUtentes; i++) {
                        if (listaUtentes[i].estado == EM_CONSULTA ||
                            listaUtentes[i].estado == SALA_EMERGENCIA ||
                            listaUtentes[i].estado == SALA_OBSERVACAO) {
                           printf("ID: %d | Nome: %s | Temp: %.1f | SpO2: %d | FC: %d | Estado: ", listaUtentes[i].id, listaUtentes[i].nome, listaUtentes[i].temperatura, listaUtentes[i].spo2, listaUtentes[i].fc);
                            imprimirEstado(listaUtentes[i].estado);
                            printf("\n");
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
                printf("[ERRO]: Opcao invalida. Tente novamente.\n");
                pausar();
        }
    } while(opcao != 0);
}