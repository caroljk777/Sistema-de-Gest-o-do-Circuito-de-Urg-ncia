//aqui e o perfil da gestao

#include "header.h"

// Mostra o relatorio estatistico do turno
void relatorioEstatistico(void) {
    int espTriagem = 0, emTriagem = 0, espConsulta = 0, emergencia = 0;
    int emConsulta = 0, observacao = 0, altas = 0;
    int criticos = 0, propria = 0, somaIdades = 0;

    if (totalUtentes == 0) {
        printf("\nNao ha utentes admitidos neste turno.\n");
    } else {
        for (int i = 0; i < totalUtentes; i++) {

            // conta quantos utentes ha em cada estado
            if (listaUtentes[i].estado == AGUARDA_TRIAGEM) espTriagem++;
            if (listaUtentes[i].estado == EM_TRIAGEM) emTriagem++;
            if (listaUtentes[i].estado == AGUARDA_CONSULTA) espConsulta++;
            if (listaUtentes[i].estado == SALA_EMERGENCIA) emergencia++;
            if (listaUtentes[i].estado == EM_CONSULTA) emConsulta++;
            if (listaUtentes[i].estado == SALA_OBSERVACAO) observacao++;
            if (listaUtentes[i].estado == ALTA_MEDICA) altas++;

            // so ha cor depois da triagem
            if (listaUtentes[i].estado != AGUARDA_TRIAGEM && listaUtentes[i].estado != EM_TRIAGEM) {
                if (listaUtentes[i].cor == COR_VERMELHO || listaUtentes[i].cor == COR_LARANJA) {
                    criticos++;
                }
            }

            // canal 4 = iniciativa propria
            if (listaUtentes[i].canal == 4) {
                propria++;
            }

            somaIdades = somaIdades + listaUtentes[i].idade;
        }

        printf("\n===== RELATORIO ESTATISTICO DO TURNO =====\n");
        printf("Total de utentes admitidos: %d\n\n", totalUtentes);
        printf("Espera triagem:     %d\n", espTriagem);
        printf("Em triagem:         %d\n", emTriagem);
        printf("Espera consulta:    %d\n", espConsulta);
        printf("Sala de emergencia: %d\n", emergencia);
        printf("Em consulta:        %d\n", emConsulta);
        printf("Sala de observacao: %d\n", observacao);
        printf("Altas:              %d\n\n", altas);

        printf("Casos criticos (vermelhos e laranjas): %.1f%%\n", criticos * 100.0 / totalUtentes);
        printf("Iniciativa propria: %.1f%%\n", propria * 100.0 / totalUtentes);
        printf("Canais referenciados: %.1f%%\n", (totalUtentes - propria) * 100.0 / totalUtentes);
        printf("Media de idades: %.1f anos\n", (float)somaIdades / totalUtentes);
    }
}

// Mostra os horarios de cada utente e os tempos medios de espera
void analiseCronologica(void) {
    int somaTriagem = 0, nTriagem = 0;
    int somaConsulta = 0, nConsulta = 0;

    if (totalUtentes == 0) {
        printf("\nNao ha utentes admitidos neste turno.\n");
    } else {
        printf("\n===== AUDITORIA DE TEMPOS =====\n");

        for (int i = 0; i < totalUtentes; i++) {
            int estado = listaUtentes[i].estado;
            int cor = listaUtentes[i].cor;
            int minAdmissao = listaUtentes[i].hora * 60 + listaUtentes[i].minuto;

            // 1 se ja passou pela triagem, 0 se nao
            int triado = (estado != AGUARDA_TRIAGEM && estado != EM_TRIAGEM);

            printf("\nID: %d | Nome: %s\n", listaUtentes[i].id, listaUtentes[i].nome);
            printf("Admissao: %02d:%02d\n", listaUtentes[i].hora, listaUtentes[i].minuto);

            // triagem
            if (triado == 1) {
                printf("Triagem: %02d:%02d\n", listaUtentes[i].horaTriagem, listaUtentes[i].minutoTriagem);
                somaTriagem = somaTriagem + (listaUtentes[i].horaTriagem * 60 + listaUtentes[i].minutoTriagem) - minAdmissao;
                nTriagem++;
            } else {
                printf("Triagem: --:--\n");
            }

            // chamada medica (vermelhos nao tem)
            if (estado == EM_CONSULTA || (estado == ALTA_MEDICA && cor != COR_VERMELHO)) {
                printf("Chamada medica: %02d:%02d\n", listaUtentes[i].horaChamada, listaUtentes[i].minutoChamada);
                somaConsulta = somaConsulta + (listaUtentes[i].horaChamada * 60 + listaUtentes[i].minutoChamada) - minAdmissao;
                nConsulta++;
            } else {
                printf("Chamada medica: --:--\n");
            }

            // emergencia (so vermelhos)
            if (triado == 1 && cor == COR_VERMELHO) {
                printf("Emergencia: %02d:%02d\n", listaUtentes[i].horaEmergencia, listaUtentes[i].minutoEmergencia);
                somaConsulta = somaConsulta + (listaUtentes[i].horaEmergencia * 60 + listaUtentes[i].minutoEmergencia) - minAdmissao;
                nConsulta++;
            } else {
                printf("Emergencia: --:--\n");
            }

            // sala de observacao (so vermelhos)
            if (cor == COR_VERMELHO && (estado == SALA_OBSERVACAO || estado == ALTA_MEDICA)) {
                printf("Sala de observacao: %02d:%02d\n", listaUtentes[i].horaObservacao, listaUtentes[i].minutoObservacao);
            } else {
                printf("Sala de observacao: --:--\n");
            }

            // alta
            if (estado == ALTA_MEDICA) {
                printf("Alta: %02d:%02d\n", listaUtentes[i].horaAlta, listaUtentes[i].minutoAlta);
            } else {
                printf("Alta: --:--\n");
            }
        }

        printf("\n------------------------------------\n");
        if (nTriagem > 0) {
            printf("Tempo medio ate a triagem: %.1f minutos\n", (float)somaTriagem / nTriagem);
        } else {
            printf("Tempo medio ate a triagem: sem dados\n");
        }
        if (nConsulta > 0) {
            printf("Tempo medio ate ao atendimento medico: %.1f minutos\n", (float)somaConsulta / nConsulta);
        } else {
            printf("Tempo medio ate ao atendimento medico: sem dados\n");
        }
    }
}

// Menu do perfil de gestao
void gestao(void) {
    int opcao;

    do {
        limparEcra();
        printf("\n**********************************************\n");
        printf("**************** PERFIL GESTAO ***************\n");
        printf("**********************************************\n\n");
        printf("1 - Relatorio Estatistico Global\n");
        printf("2 - Analise Cronologica e Tempos de Espera\n");
        printf("0 - Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        opcao = lerInteiro();

        switch(opcao) {
            case 1:
                limparEcra();
                relatorioEstatistico();
                pausar();
                break;
            case 2:
                limparEcra();
                analiseCronologica();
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