#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estados
#define AGUARDA_TRIAGEM 0
#define ALTA_MEDICA 1
#define EM_TRIAGEM 2
#define AGUARDA_CONSULTA 3
#define SALA_EMERGENCIA 4
#define EM_CONSULTA 5
#define SALA_OBSERVACAO 6

#define COR_VERMELHO 0
#define COR_LARANJA 1
#define COR_AMARELO 2
#define COR_VERDE 3


//Estrutura do Utente
typedef struct Utente{
    int id;
    char nome[100];
    int idade;
    int canal;
    int hora;
    int minuto;
    int estado;
    // Enfermagem
    float temperatura;
    int spo2;
    int fc;
    int horaTriagem, minutoTriagem;
    int cor;
    int horaEmergencia, minutoEmergencia;
    // Medico
    int horaChamada, minutoChamada;
    int horaObservacao, minutoObservacao;
    int horaAlta, minutoAlta;
} utente;

typedef struct Pulseira{
    int vermelha;
    int laranja;
    int amarela;
    int verde;
}pulseira;


//***********VER A QUESTAO DAS TABELAS *************/


extern utente listaUtentes[25];
extern int totalUtentes;

// Funcoes de leitura (definidas no main.c)
void limparBuffer(void);
void limparEcra(void);
int lerInteiro(void);
float lerDecimal(void);

void pausar(void);  
void imprimirEstado(int estado);           // novo
void mostrarFicha(utente u);   // novo
void pesquisarPorId(void);     // novo
void pesquisarPorNome(void);   // novo

void menuPrincipal(void);
void administracao(void);
void enfermagem(void);
void medico(void);
void gestao(void);

#endif