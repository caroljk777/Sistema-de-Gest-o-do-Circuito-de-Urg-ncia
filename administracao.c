#include "header.h"

//Vetor que guarda até 25 utentes e o contador de quantos já lá estão
utente listaUtentes[25];
int totalUtentes = 0;

// NOVO: limpa o que sobrou no buffer
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// NOVO: substitui o scanf("%d"). So devolve quando for um inteiro valido
int lerInteiro(void) {// ver isto e tirar o void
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

void pausar(void) {
    printf("\nDigite 0 para voltar ao menu: ");
    (void)lerInteiro();
}

void mostrarFicha(utente u) {
    printf("\n----------- Ficha do Utente -----------\n");
    printf("ID:        %d\n", u.id);
    printf("Nome:      %s\n", u.nome);
    printf("Idade:     %d\n", u.idade);
    printf("Canal:     %d\n", u.canal);
    printf("Entrada:   %02d:%02d\n", u.hora, u.minuto);
    printf("---------------------------------------\n");
}
//novo
//FUNCAO DAS PESQUISAS EM FALTA
void pesquisarPorId(void) {
    printf("ID a pesquisar: ");
    int id = lerInteiro();

    for (int i = 0; i < totalUtentes; i++) {
        if (listaUtentes[i].id == id) {
            mostrarFicha(listaUtentes[i]);
            return;
        }
    }
    printf("Utente nao encontrado.\n");
}

void pesquisarPorNome(void) {
    char nome[100];
    printf("Nome completo: ");
    scanf(" %99[^\n]", nome);
    limparBuffer();

    int encontrado = 0;
    for (int i = 0; i < totalUtentes; i++) {
        if (strcmp(listaUtentes[i].nome, nome) == 0) {
            mostrarFicha(listaUtentes[i]);
            encontrado = 1;
        }
    }
    if (!encontrado) {
        printf("Nenhum utente com esse nome.\n");
    }
}

void administracao(void) {
    int opcao;

    do {
        system("clear"); //apenas no mac- colocar cls dps no codeblocks
        printf("\n**********************************************\n");
        printf("\n**********************************************\n");
        printf("\n*********** PERFIL ADMINISTRACAO *************\n");
        printf("\n**********************************************\n");
        printf("\n**********************************************\n\n\n");
        printf("1 - Admitir Novo Utente\n");
        printf("2 - Listar Utentes Ativos\n");
        printf("3 - Listar Utentes com Alta\n");
        printf("4 - Pesquisar por ID\n");
        printf("5 - Pesquisar por Nome Completo\n");    //novo
        printf("0 - Voltar ao Menu Principal\n");        //novo
        printf("Escolha uma opcao: ");
        opcao = lerInteiro();                                   // ALTERADO

        switch(opcao) {
            case 1:
                printf("A abrir admissao de utente...\n");
                if (totalUtentes < 26) {                        // ALTERADO (era <= e tive de mudar pq no vetor se fosse <=25 ia ler só 24)
                    int novoId;
                    printf("Digite o numero de utente do SNS (9 digitos):\n");   // ALTERADO
                    novoId = lerInteiro();                      // ALTERADO
                    while (novoId < 100000000 || novoId > 999999999) {          // NOVO
                        printf("[ERRO]: O numero tem de ter 9 digitos. Digite novamente:\n");
                        novoId = lerInteiro();
                    }

                    //verificação se o ID já existe
                    int repetido = 0;
                    for(int i = 0; i < totalUtentes; i++) {
                        if(listaUtentes[i].id == novoId) {
                            repetido = 1;
                        }
                    }
                    if(repetido == 1) {
                        printf("\n[ERRO]: Ja existe um utente com este ID.\n");
                    } else {
                        listaUtentes[totalUtentes].id = novoId;

                        printf("\n**********************************************\n");
                        printf("\n**********************************************\n");
                        printf("\n*********** Registo Utente *************\n");
                        printf("\n**********************************************\n");
                        printf("\n**********************************************\n");


                        printf("Insira o Nome Completo :\n");
                        scanf(" %[^\n]", listaUtentes[totalUtentes].nome);     //o espaço antes do % descarta o \n que ficou no buffer

                        printf("Insira a idade do utente\n");
                        listaUtentes[totalUtentes].idade = lerInteiro();       // ALTERADO
                        while (listaUtentes[totalUtentes].idade < 0 || listaUtentes[totalUtentes].idade > 120){
                            printf("[ERRO]: Idade invalida. Digite novamente:\n");
                            listaUtentes[totalUtentes].idade = lerInteiro();   // ALTERADO
                        }

                        do {
                            printf("Canal de Proveniencia:\n");
                            printf("1 - SNS 24\n");
                            printf("2 - Ambulancia\n");
                            printf("3 - Referencia de medico do centro de saude\n");
                            printf("4 - Iniciativa propria\n");
                            printf("Escolha: ");
                            listaUtentes[totalUtentes].canal = lerInteiro();   // ALTERADO
                        } while (listaUtentes[totalUtentes].canal < 1 || listaUtentes[totalUtentes].canal > 4);

                        do{
                            printf("Hora de admissao:\n");                     // ALTERADO
                            printf("Hora (0-23): ");                           // ALTERADO
                            listaUtentes[totalUtentes].hora = lerInteiro();    // ALTERADO
                            printf("Minuto (0-59): ");                         // ALTERADO
                            listaUtentes[totalUtentes].minuto = lerInteiro();  // ALTERADO
                        } while (listaUtentes[totalUtentes].hora < 0 || listaUtentes[totalUtentes].hora > 23 || listaUtentes[totalUtentes].minuto < 0 || listaUtentes[totalUtentes].minuto > 59);

                        listaUtentes[totalUtentes].estado = AGUARDA_TRIAGEM;
                        totalUtentes++;
                        printf("\nUtente admitido com sucesso! Estado: Aguarda Triagem\n");
                    }   
                } else {
                    printf("\nVai ser reencaminhado para outro hospital ou centro de saude.\n");
                }
                {
                int continuar;
                printf("\n Digite 0 para voltar ao menu:");
                continuar = lerInteiro();                                      // ALTERADO
                }             //Criei a variavel continuar, para conseguir continuar
                break;
            case 2:
                printf("A listar utentes ativos...\n");
                {
                    int contador = 0;
                    for (int i = 0; i < totalUtentes; i++) {
                        if (listaUtentes[i].estado != ALTA_MEDICA) {
                            printf("ID: %d | Nome: %s | Hora de Entrada: %02d:%02d\n", listaUtentes[i].id, listaUtentes[i].nome, listaUtentes[i].hora, listaUtentes[i].minuto);
                            contador++;
                        }
                    }
                    if (contador == 0) {
                        printf("Nenhum utente ativo de momento.\n");
                    }
                }
                {
                    int continuar;
                    printf("\nDigite 0 para voltar ao menu:");
                    continuar = lerInteiro();                                  // ALTERADO
                }

                break;
            case 3:
                printf("A listar utentes com alta...\n");
                {
                    int contador = 0;
                    for(int i = 0; i < totalUtentes; i++) {
                        if(listaUtentes[i].estado == ALTA_MEDICA) {
                            printf("ID: %d | Nome: %s | Hora de Entrada: %02d:%02d\n", listaUtentes[i].id, listaUtentes[i].nome, listaUtentes[i].hora, listaUtentes[i].minuto);
                            contador++;
                        }
                    }
                    if (contador == 0) {
                        printf("Nenhum utente com alta registado.\n");
                    }
                }
                {
                    int continuar;
                    printf("\nDigite 0 para voltar ao menu");
                    continuar = lerInteiro();                                  // ALTERADO
                }
                break;
            case 4:
                pesquisarPorId();
                pausar();
                break;
            case 5:
                pesquisarPorNome();
                pausar();
                break;
                
            case 0:
               //aqui vai apenas voltar ao menu principal, esse é o motivo pelo qual n existe printf
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while(opcao != 0);
}