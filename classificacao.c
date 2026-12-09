#include <stdio.h>
#include <string.h>
#include "dados.h"

typedef struct { int indice, vitorias, derrotas, feitos, sofridos; } Estatistica;

static int saldo(Estatistica x) { return x.feitos - x.sofridos; }
static int vem_antes(Estatistica a, Estatistica b, const Equipe e[]) {
    if (a.vitorias != b.vitorias) return a.vitorias > b.vitorias;
    if (saldo(a) != saldo(b)) return saldo(a) > saldo(b);
    return strcmp(e[a.indice].nome, e[b.indice].nome) < 0;
}

void mostrar_classificacao(const Equipe e[], int ne, const Partida p[], int np) {
    const char *conferencias[] = {"Leste", "Oeste"};
    int c, i, j, k;
    for (c = 0; c < 2; c++) {
        Estatistica t[MAX_EQUIPES];
        int n = 0;
        for (i = 0; i < ne; i++) if (e[i].ativo && strcmp(e[i].conferencia, conferencias[c]) == 0)
            t[n++] = (Estatistica){i, 0, 0, 0, 0};
        for (i = 0; i < np; i++) if (p[i].realizada) for (j = 0; j < n; j++) {
            if (e[t[j].indice].id == p[i].casa) {
                t[j].feitos += p[i].pontos_casa; t[j].sofridos += p[i].pontos_visitante;
                if (p[i].pontos_casa > p[i].pontos_visitante) t[j].vitorias++;
                else if (p[i].pontos_casa < p[i].pontos_visitante) t[j].derrotas++;
            } else if (e[t[j].indice].id == p[i].visitante) {
                t[j].feitos += p[i].pontos_visitante; t[j].sofridos += p[i].pontos_casa;
                if (p[i].pontos_visitante > p[i].pontos_casa) t[j].vitorias++;
                else if (p[i].pontos_visitante < p[i].pontos_casa) t[j].derrotas++;
            }
        }
        for (i = 0; i < n; i++) for (j = i + 1; j < n; j++)
            if (!vem_antes(t[i], t[j], e)) { Estatistica temp = t[i]; t[i] = t[j]; t[j] = temp; }
        printf("\n=== CONFERENCIA %s ===\nPOS EQUIPE                            V  D  APROV.  SALDO\n", conferencias[c]);
        for (k = 0; k < n; k++) {
            int jogos = t[k].vitorias + t[k].derrotas;
            printf("%-3d %-34s %-2d %-2d %6.3f %6d\n", k + 1, e[t[k].indice].nome,
                   t[k].vitorias, t[k].derrotas, jogos ? (double)t[k].vitorias / jogos : 0.0, saldo(t[k]));
        }
    }
}

