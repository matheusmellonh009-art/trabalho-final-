#include <stdio.h>
#include "dados.h"

void listar_partidas(const Partida partidas[], int total, const Equipe equipes[], int total_equipes) {
    int i;
    if (!total) { puts("Nenhuma partida cadastrada."); return; }
    puts("\nID   DATA       CASA                         PLACAR   VISITANTE                    STATUS");
    puts("---------------------------------------------------------------------------------------------");
    for (i = 0; i < total; i++)
        printf("%-4d %-10s %-28s %3d x %-3d %-28s %s\n", partidas[i].id, partidas[i].data,
               nome_equipe(equipes, total_equipes, partidas[i].casa), partidas[i].pontos_casa,
               partidas[i].pontos_visitante, nome_equipe(equipes, total_equipes, partidas[i].visitante),
               partidas[i].realizada ? "Finalizada" : "Agendada");
}

int cadastrar_partida(Partida partidas[], int *total, Partida nova) {
    if (*total >= MAX_PARTIDAS || indice_partida(partidas, *total, nova.id) >= 0 || nova.casa == nova.visitante) return 0;
    partidas[(*total)++] = nova;
    return 1;
}

int alterar_partida(Partida partidas[], int total, int id, Partida atualizada) {
    int i = indice_partida(partidas, total, id);
    if (i < 0 || atualizada.casa == atualizada.visitante) return 0;
    atualizada.id = id;
    partidas[i] = atualizada;
    return 1;
}

int excluir_partida(Partida partidas[], int *total, int id) {
    int i = indice_partida(partidas, *total, id), j;
    if (i < 0) return 0;
    for (j = i; j < *total - 1; j++) partidas[j] = partidas[j + 1];
    (*total)--;
    return 1;
}
