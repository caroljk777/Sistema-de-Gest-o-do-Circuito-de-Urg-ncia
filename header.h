#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AGUARDA_TRIAGEM 0
#define ALTA_MEDICA 1

//Estrutura do Utente
typedef struct {
    int id;
    char nome[100];
    int idade;
    int canal;
    int hora;
    int minuto;
    char estado;
} Utente;

extern Utente listaUtentes[25];
extern int totalUtentes;

void menuPrincipal(void);
void administracao(void);
void enfermagem(void);
void medico(void);
void gestao(void);

#endif