#include "header.h"

// -1 = enfermeiro livre; senao guarda a posicao do utente que esta a atender
int indiceEmTriagem = -1;


//Chama para triagem o utente AGUARDA_TRIAGEM  que chegou primeiro   | Bloqueia se ja ha alguem em triagem ou se ha doentes na sala de emergencia
void chamarProximo(void) {
    int emergencia = 0;          
    int p = -1;                    // p = posicao do utente que espera ha mais tempo ( -1 = ainda nenhum)

    // Ha alguem na Sala de Emergencia?
    for (int i = 0; i < totalUtentes; i++) {
        if (listaUtentes[i].estado == SALA_EMERGENCIA) {
            emergencia = 1;
        }
    }

    // Quem espera ha mais tempo pela triagem?
    for (int i = 0; i < totalUtentes; i++) {
        if (listaUtentes[i].estado == AGUARDA_TRIAGEM) {
            if (p == -1 ||
                listaUtentes[i].hora * 60 + listaUtentes[i].minuto <
                listaUtentes[p].hora * 60 + listaUtentes[p].minuto) {
                p = i;
            }
        }
    }

    if (indiceEmTriagem != -1) {
        printf("\n[ERRO]: Ainda esta a atender %s. Conclua o registo clinico primeiro.\n",
               listaUtentes[indiceEmTriagem].nome);
    } else if (emergencia == 1) {
        printf("\n[BLOQUEADO]: Ha doentes criticos na Sala de Emergencia. Preste-lhes apoio clinico primeiro.\n");
    } else if (p == -1) {
        printf("\nNao ha utentes a aguardar triagem.\n");
    } else {
        listaUtentes[p].estado = EM_TRIAGEM;
        indiceEmTriagem = p;
        printf("\nChamado para triagem: %s (ID %d, chegada %02d:%02d)\n",
               listaUtentes[p].nome, listaUtentes[p].id,
               listaUtentes[p].hora, listaUtentes[p].minuto);
    }
}


// le e valida os sinais vitais do utente em triagem, atribui a cor e decide o estado seguinte ( vermelho -> emergencia; outros -> aguarda consulta)
void registarSinaisVitais(void) {
    if (indiceEmTriagem == -1) {
        printf("\n[ERRO]: Nao ha nenhum utente em triagem. Chame um utente primeiro.\n");
    } else {
        int p = indiceEmTriagem;
        printf("\nSinais vitais de %s\n\n", listaUtentes[p].nome);

        printf("Temperatura (34.0 a 43.0): ");
        listaUtentes[p].temperatura = lerDecimal();
        while (listaUtentes[p].temperatura < 34.0 || listaUtentes[p].temperatura > 43.0) {
            printf("[ERRO]: Temperatura invalida. Digite novamente: ");
            listaUtentes[p].temperatura = lerDecimal();
        }

        printf("Saturacao SpO2 (50 a 100): ");
        listaUtentes[p].spo2 = lerInteiro();
        while (listaUtentes[p].spo2 < 50 || listaUtentes[p].spo2 > 100) {
            printf("[ERRO]: SpO2 invalida. Digite novamente: ");
            listaUtentes[p].spo2 = lerInteiro();
        }

        printf("Frequencia cardiaca (30 a 220): ");
        listaUtentes[p].fc = lerInteiro();
        while (listaUtentes[p].fc < 30 || listaUtentes[p].fc > 220) {
            printf("[ERRO]: Frequencia invalida. Digite novamente: ");
            listaUtentes[p].fc = lerInteiro();
        }

        do {
            printf("Hora de conclusao da triagem:\n");
            printf("Hora (0-23): ");
            listaUtentes[p].horaTriagem = lerInteiro();
            printf("Minuto (0-59): ");
            listaUtentes[p].minutoTriagem = lerInteiro();
        } while (listaUtentes[p].horaTriagem < 0 || listaUtentes[p].horaTriagem > 23 ||
                 listaUtentes[p].minutoTriagem < 0 || listaUtentes[p].minutoTriagem > 59);

        // Protocolo de Manchester (a ordem dos if e importante) ->o primeiro que for verdadeiro define a cor
        if (listaUtentes[p].spo2 < 90 || listaUtentes[p].fc > 130) {
            listaUtentes[p].cor = COR_VERMELHO;
            printf("\nPrioridade: VERMELHO (Emergente)\n");
        } else if (listaUtentes[p].temperatura >= 39.5 || listaUtentes[p].fc > 110) {
            listaUtentes[p].cor = COR_LARANJA;
            printf("\nPrioridade: LARANJA (Muito Urgente)\n");
        } else if (listaUtentes[p].temperatura >= 38.0 || listaUtentes[p].spo2 <= 94) {
            listaUtentes[p].cor = COR_AMARELO;
            printf("\nPrioridade: AMARELO (Urgente)\n");
        } else {
            listaUtentes[p].cor = COR_VERDE;
            printf("\nPrioridade: VERDE (Pouco Urgente)\n");
        }

        if (listaUtentes[p].cor == COR_VERMELHO) {
            listaUtentes[p].estado = SALA_EMERGENCIA;
            listaUtentes[p].horaEmergencia = listaUtentes[p].horaTriagem;
            listaUtentes[p].minutoEmergencia = listaUtentes[p].minutoTriagem;
            printf("Transferido imediatamente para a Sala de Emergencia (%02d:%02d).\n",
                   listaUtentes[p].horaEmergencia, listaUtentes[p].minutoEmergencia);
        } else {
            listaUtentes[p].estado = AGUARDA_CONSULTA;
            printf("Estado: Aguarda Consulta Medica.\n");
        }

        indiceEmTriagem = -1;   // enfermeiro livre outra vez
    }
}

//Mostrar os utentes AGUARDA_TRIAGEM por ordem de chegada. ordem[] guarda as posicoes do vetor e ordena com bubble
void listarPorTriar(void) {
    int ordem[25];
    int n = 0;

    for (int i = 0; i < totalUtentes; i++) {
        if (listaUtentes[i].estado == AGUARDA_TRIAGEM) {
            ordem[n] = i;
            n++;
        }
    }

    if (n == 0) {
        printf("\nNenhum utente a aguardar triagem.\n");
    } else {
        // Bubble sort por hora de chegada
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                int a = ordem[j];
                int b = ordem[j + 1];
                if (listaUtentes[a].hora * 60 + listaUtentes[a].minuto >
                    listaUtentes[b].hora * 60 + listaUtentes[b].minuto) {
                    int temp = ordem[j];
                    ordem[j] = ordem[j + 1];
                    ordem[j + 1] = temp;
                }
            }
        }
        
        for (int i = 0; i < n; i++) {
            int k = ordem[i];
            printf("Ordem: %d | ID: %d | Nome: %s | Idade: %d | Chegada: %02d:%02d\n", i + 1, listaUtentes[k].id,
                listaUtentes[k].nome, listaUtentes[k].idade,
                listaUtentes[k].hora, listaUtentes[k].minuto);
        }
    }
}

void enfermagem(void) {
    int opcao;

    do {
        limparEcra();
        printf("\n**********************************************\n");
        printf("*********** PERFIL ENFERMAGEM ****************\n");
        printf("**********************************************\n\n");
        printf("1 - Chamar Proximo Utente para Triagem\n");
        printf("2 - Registar Sinais Vitais\n");
        printf("3 - Consultar Utentes por Triar\n");
        printf("0 - Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        opcao = lerInteiro();

        switch (opcao) {
            case 1:
                limparEcra();
                chamarProximo();
                pausar();
                break;
            case 2:
                limparEcra();
                registarSinaisVitais();
                pausar();
                break;
            case 3:
                limparEcra();
                listarPorTriar();
                pausar();
                break;
            case 0:
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                pausar();
        }
    } while (opcao != 0);
}