#include <stdio.h>
#include "dados.h"

void carregar_dados(Equipe equipes[], int *ne, Partida partidas[], int *np) {
    FILE *f;
    char linha[256];
    Equipe e;
    Partida p;
    *ne = *np = 0;
    if ((f = fopen("equipes.txt", "r"))) {
        while (*ne < MAX_EQUIPES && fgets(linha, sizeof linha, f))
            if (sscanf(linha, "%d;%63[^;];%15[^;];%31[^;];%d", &e.id, e.nome, e.conferencia, e.divisao, &e.ativo) == 5)
                equipes[(*ne)++] = e;
        fclose(f);
    }
    if ((f = fopen("partidas.txt", "r"))) {
        while (*np < MAX_PARTIDAS && fgets(linha, sizeof linha, f))
            if (sscanf(linha, "%d;%d;%d;%d;%d;%10[^;];%d", &p.id, &p.casa, &p.visitante,
                       &p.pontos_casa, &p.pontos_visitante, p.data, &p.realizada) == 7)
                partidas[(*np)++] = p;
        fclose(f);
    }
}

int salvar_dados(const Equipe equipes[], int ne, const Partida partidas[], int np) {
    FILE *f;
    int i;
    if (!(f = fopen("equipes.txt", "w"))) return 0;
    for (i = 0; i < ne; i++)
        fprintf(f, "%d;%s;%s;%s;%d\n", equipes[i].id, equipes[i].nome, equipes[i].conferencia, equipes[i].divisao, equipes[i].ativo);
    fclose(f);
    if (!(f = fopen("partidas.txt", "w"))) return 0;
    for (i = 0; i < np; i++)
        fprintf(f, "%d;%d;%d;%d;%d;%s;%d\n", partidas[i].id, partidas[i].casa, partidas[i].visitante,
                partidas[i].pontos_casa, partidas[i].pontos_visitante, partidas[i].data, partidas[i].realizada);
    fclose(f);
    return 1;
}
