#include "header.h"

// Vetor global com os utentes do turno (maximo 25: posições 0 a 24)
// totalUtentes conta quantos ja foram admitidos e tambem a proxima posicao livre
utente listaUtentes[25];
int totalUtentes = 0;

// FUNCAO - escreve o texto do estado (imprime e nao muda de linha)
void imprimirEstado(int estado) {
    switch(estado) {
        case AGUARDA_TRIAGEM:
            printf("Aguarda Triagem");
            break;
        case ALTA_MEDICA:
            printf("Alta Medica");
            break;
        case EM_TRIAGEM:
            printf("Em Triagem");
            break;
        case AGUARDA_CONSULTA:
            printf("Aguarda Consulta");
            break;
        case SALA_EMERGENCIA:
            printf("Sala Emergencia");
            break;
        case EM_CONSULTA:
            printf("Em Consulta");
            break;
        case SALA_OBSERVACAO:
            printf("Sala Observacao");
            break;
        default:
            printf("Nao indetificado");
    }
}

//FUNCAO - escreve o texto do canal de providencia ("")
void imprimirCanal(int canal) {
    switch(canal) {
        case 1:
            printf("SNS 24");
            break;
        case 2:
            printf("Ambulancia");
            break;
        case 3:
            printf("Referencia de medico do centro de saude");
            break;
        case 4:
            printf("Iniciativa propria");
            break;
        default:
            printf("Nao indetificado");
    }
}


//FUNCAO - comAlta = 0 -> lista untentes ativos (sem alta) | comAlta = 1 -> lista utentes com alta
void listarTabela(int comAlta) {
    int contador = 0;

    for (int i = 0; i < totalUtentes; i++) {
        int temAlta = (listaUtentes[i].estado == ALTA_MEDICA);
        if (temAlta == comAlta) {
            printf("ID: %d | Nome: %s | Hora de Entrada: %02d:%02d | Estado: \n", listaUtentes[i].id, listaUtentes[i].nome, listaUtentes[i].hora, listaUtentes[i].minuto);
            imprimirEstado(listaUtentes[i].estado);
            printf("\n");
            contador++;
        }
    }
    if (contador == 0) {
        if (comAlta) {
            printf("Nenhum utente com alta registado.\n");
        } else {
            printf("Nenhum utente ativo de momento.\n");
        }
    }
}


// Recebe uma copia de um utente (u) e mostra a ficha completa
void mostrarFicha(utente u) {
    printf("\n----------- Ficha do Utente -----------\n");
    printf("ID:        %d\n", u.id);
    printf("Nome:      %s\n", u.nome);
    printf("Idade:     %d\n", u.idade);
    printf("Canal:     ");
    imprimirCanal(u.canal);
    printf("\n");
    printf("Entrada:   %02d:%02d\n", u.hora, u.minuto);
    printf("Estado:    ");
    imprimirEstado(u.estado);
    printf("\n");
    printf("---------------------------------------\n");
}

// ID e unico, por isso para no primeiro que encontra (return)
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


//Comparacao exata com strcmp. Nao ha return no ciclo porque pode haver varios utentes com o mesmo nome (so o ID e unico)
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
        limparEcra(); 
        printf("\n**********************************************\n");
        printf("\n**********************************************\n");
        printf("\n*********** PERFIL ADMINISTRACAO *************\n");
        printf("\n**********************************************\n");
        printf("\n**********************************************\n\n\n");
        printf("1 - Admitir Novo Utente\n");
        printf("2 - Listar Utentes Ativos\n");
        printf("3 - Listar Utentes com Alta\n");
        printf("4 - Pesquisar por ID\n");
        printf("5 - Pesquisar por Nome Completo\n");   
        printf("0 - Voltar ao Menu Principal\n");      
        printf("Escolha uma opcao: ");
        opcao = lerInteiro();                                

        switch(opcao) {
            case 1:
                printf("A abrir admissao de utente...\n");
                // Vetor que guarda ate 25 utentes e o contador de quantos ja la estao -> 0 a 24 = 25 untentes
                if (totalUtentes < 25) {                        
                    int novoId;
                    // Repete ate o ID ter os 9 digitos
                    do {
                         printf("Digite o numero de utente do SNS (9 digitos): ");      
                         novoId = lerInteiro();
                         if (novoId < 100000000 || novoId > 999999999) {
                            printf("[ERRO]: O numero tem de ter 9 digitos.\n");
                        }
                    } while (novoId < 100000000 || novoId > 999999999);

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
                        limparEcra();
                        printf("\n**********************************************\n");
                        printf("\n**********************************************\n");
                        printf("\n*********** Registo Utente *************\n");
                        printf("\n**********************************************\n");
                        printf("\n**********************************************\n");


                        printf("Insira o Nome Completo :\n");
                        scanf(" %99[^\n]", listaUtentes[totalUtentes].nome);     
                        limparBuffer();          // limparBuffer apaga o \n que o scanf deixou, para nao estragar a leitura seguinte

                        printf("Insira a idade do utente\n");
                        listaUtentes[totalUtentes].idade = lerInteiro();       
                        while (listaUtentes[totalUtentes].idade < 0 || listaUtentes[totalUtentes].idade > 120){
                            printf("[ERRO]: Idade invalida. Digite novamente:\n");
                            listaUtentes[totalUtentes].idade = lerInteiro();   
                        }

                        do {
                            limparEcra();
                            printf("Canal de Proveniencia:\n");
                            printf("1 - SNS 24\n");
                            printf("2 - Ambulancia\n");
                            printf("3 - Referencia de medico do centro de saude\n");
                            printf("4 - Iniciativa propria\n");
                            printf("Escolha: ");
                            listaUtentes[totalUtentes].canal = lerInteiro();   
                        } while (listaUtentes[totalUtentes].canal < 1 || listaUtentes[totalUtentes].canal > 4);

                        do{
                            printf("Hora de admissao:\n");                     
                            printf("Hora (0-23): ");                          
                            listaUtentes[totalUtentes].hora = lerInteiro();    
                            printf("Minuto (0-59): ");                         
                            listaUtentes[totalUtentes].minuto = lerInteiro();  
                        } while (listaUtentes[totalUtentes].hora < 0 || listaUtentes[totalUtentes].hora > 23 || listaUtentes[totalUtentes].minuto < 0 || listaUtentes[totalUtentes].minuto > 59);
                        
                        // Estado inicial obrigatorio; so aqui o utente passa a "existir" (totalUtentes++)
                        listaUtentes[totalUtentes].estado = AGUARDA_TRIAGEM;
                        totalUtentes++;
                        printf("\nUtente admitido com sucesso! Estado: Aguarda Triagem\n");
                    }
                } else {
                    printf("\nVai ser reencaminhado para outro hospital ou centro de saude.\n");
                }
                pausar();
                break;
            case 2:
                printf("A listar utentes ativos...\n");
                listarTabela(0);
                pausar();
                break;
            case 3:
                printf("A listar utentes com alta...\n");
                listarTabela(1);
                pausar();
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
                printf("Opcao invalida. Tente novamente.\n");
                pausar();
        }
    } while(opcao != 0);
}
