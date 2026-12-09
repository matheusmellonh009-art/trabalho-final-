#ifndef DADOS_H
#define DADOS_H

#define MAX_EQUIPES 60
#define MAX_PARTIDAS 500
#define TAM_NOME 64

typedef struct {
    int id, ativo;
    char nome[TAM_NOME], conferencia[16], divisao[32];
} Equipe;

typedef struct {
    int id, casa, visitante, pontos_casa, pontos_visitante, realizada;
    char data[11];
} Partida;

int ler_numero(const char *pergunta);
void ler_texto(const char *pergunta, char *destino, int tamanho);
int indice_equipe(const Equipe equipes[], int total, int id);
int indice_partida(const Partida partidas[], int total, int id);
const char *nome_equipe(const Equipe equipes[], int total, int id);
Equipe ler_equipe(int id);
Partida ler_partida(int id);
int equipe_valida(const Equipe equipe);
int partida_valida(const Partida partida, const Equipe equipes[], int total_equipes);

void listar_equipes(const Equipe equipes[], int total);
int cadastrar_equipe(Equipe equipes[], int *total, Equipe nova);
int alterar_equipe(Equipe equipes[], int total, int id, Equipe atualizada);
int excluir_equipe(Equipe equipes[], int total, int id);
int buscar_equipe_nome(const Equipe equipes[], int total, const char *nome);

void listar_partidas(const Partida partidas[], int total, const Equipe equipes[], int total_equipes);
int cadastrar_partida(Partida partidas[], int *total, Partida nova);
int alterar_partida(Partida partidas[], int total, int id, Partida atualizada);
int excluir_partida(Partida partidas[], int *total, int id);

void carregar_dados(Equipe equipes[], int *total_equipes, Partida partidas[], int *total_partidas);
int salvar_dados(const Equipe equipes[], int total_equipes, const Partida partidas[], int total_partidas);
void mostrar_classificacao(const Equipe equipes[], int total_equipes, const Partida partidas[], int total_partidas);

#endif
