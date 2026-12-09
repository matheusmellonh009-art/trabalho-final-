#include <stdio.h>
#include <string.h>
#include "dados.h"

void listar_equipes(const Equipe equipes[], int total) {
    int i;
    puts("\nID   EQUIPE                             CONFERENCIA  DIVISAO");
    puts("-----------------------------------------------------------------------");
    for (i = 0; i < total; i++) if (equipes[i].ativo)
        printf("%-4d %-34s %-12s %s\n", equipes[i].id, equipes[i].nome, equipes[i].conferencia, equipes[i].divisao);
}

int buscar_equipe_nome(const Equipe equipes[], int total, const char *nome) {
    int i;
    for (i = 0; i < total; i++) if (equipes[i].ativo && strcmp(equipes[i].nome, nome) == 0) return i;
    return -1;
}

int cadastrar_equipe(Equipe equipes[], int *total, Equipe nova) {
    if (*total >= MAX_EQUIPES || !equipe_valida(nova) || indice_equipe(equipes, *total, nova.id) >= 0) return 0;
    equipes[(*total)++] = nova;
    return 1;
}

int alterar_equipe(Equipe equipes[], int total, int id, Equipe atualizada) {
    int i = indice_equipe(equipes, total, id);
    if (i < 0 || !equipes[i].ativo || !equipe_valida(atualizada)) return 0;
    atualizada.id = id;
    equipes[i] = atualizada;
    return 1;
}

int excluir_equipe(Equipe equipes[], int total, int id) {
    int i = indice_equipe(equipes, total, id);
    if (i < 0 || !equipes[i].ativo) return 0;
    equipes[i].ativo = 0;
    return 1;
}
