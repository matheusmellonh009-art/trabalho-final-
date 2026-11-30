/* Gerenciador de campeonato de basquete inspirado na NBA.
   Compila em um arquivo; os dados ficam em equipes.txt e partidas.txt. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EQUIPES 60
#define MAX_PARTIDAS 500
#define TAM_NOME 64

typedef struct { int id, ativo; char nome[TAM_NOME], conferencia[16], divisao[32]; } Equipe;
typedef struct { int id, casa, visitante, pc, pv, realizada; char data[11]; } Partida;
typedef struct { int equipe, v, d, feitos, sofridos; } Estatistica;