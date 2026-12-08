#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dados.h"

int ler_numero(const char *pergunta) {
    char linha[80], *fim;
    long valor;
    for (;;) {
        printf("%s", pergunta);
        if (!fgets(linha, sizeof linha, stdin)) return 0;
        valor = strtol(linha, &fim, 10);
        if (fim != linha && (*fim == '\n' || *fim == '\0')) return (int)valor;
        puts("Digite um numero inteiro valido.");
    }
}

void ler_texto(const char *pergunta, char *destino, int tamanho) {
    size_t n;
    printf("%s", pergunta);
    if (!fgets(destino, tamanho, stdin)) { destino[0] = '\0'; return; }
    n = strlen(destino);
    if (n && destino[n - 1] == '\n') destino[n - 1] = '\0';
}

int indice_equipe(const Equipe equipes[], int total, int id) {
    int i;
    for (i = 0; i < total; i++) if (equipes[i].id == id) return i;
    return -1;
}

int indice_partida(const Partida partidas[], int total, int id) {
    int i;
    for (i = 0; i < total; i++) if (partidas[i].id == id) return i;
    return -1;
}

const char *nome_equipe(const Equipe equipes[], int total, int id) {
    int i = indice_equipe(equipes, total, id);
    return i < 0 ? "[equipe inexistente]" : equipes[i].nome;
}

Equipe ler_equipe(int id) {
    Equipe e;
    e.id = id ? id : ler_numero("ID da equipe: ");
    e.ativo = 1;
    ler_texto("Nome: ", e.nome, sizeof e.nome);
    ler_texto("Conferencia (Leste/Oeste): ", e.conferencia, sizeof e.conferencia);
    ler_texto("Divisao: ", e.divisao, sizeof e.divisao);
    return e;
}

Partida ler_partida(int id) {
    Partida p;
    p.id = id;
    p.casa = ler_numero("ID da equipe da casa: ");
    p.visitante = ler_numero("ID da equipe visitante: ");
    ler_texto("Data (AAAA-MM-DD): ", p.data, sizeof p.data);
    p.realizada = ler_numero("Partida realizada? (1 sim, 0 nao): ") == 1;
    p.pontos_casa = p.realizada ? ler_numero("Pontos da equipe da casa: ") : 0;
    p.pontos_visitante = p.realizada ? ler_numero("Pontos da equipe visitante: ") : 0;
    return p;
}

int equipe_valida(const Equipe e) {
    return e.id > 0 && e.nome[0] != '\0' &&
           (!strcmp(e.conferencia, "Leste") || !strcmp(e.conferencia, "Oeste"));
}

int partida_valida(const Partida p, const Equipe equipes[], int total) {
    int casa = indice_equipe(equipes, total, p.casa);
    int visitante = indice_equipe(equipes, total, p.visitante);
    return p.id > 0 && casa >= 0 && visitante >= 0 && casa != visitante &&
           equipes[casa].ativo && equipes[visitante].ativo &&
           p.pontos_casa >= 0 && p.pontos_visitante >= 0 &&
           (!p.realizada || p.pontos_casa != p.pontos_visitante);
}
