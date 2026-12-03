#include <stdio.h>
#include <string.h>
#include "dados.h"

static void menu(void) {
    puts("\n1 Cadastrar equipe  2 Listar equipes  3 Buscar equipe  4 Alterar equipe  5 Excluir equipe\n"
         "6 Cadastrar partida 7 Listar partidas 8 Buscar partida 9 Alterar partida 10 Excluir partida\n"
         "11 Classificacao  0 Salvar e sair");
}

int main(void) {
    Equipe equipes[MAX_EQUIPES];
    Partida partidas[MAX_PARTIDAS];
    int ne, np, opcao;
    carregar_dados(equipes, &ne, partidas, &np);
    printf("Campeonato de basquete: %d equipes e %d partidas carregadas.\n", ne, np);
    do {
        menu();
        opcao = ler_numero("Opcao: ");
        switch (opcao) {
        case 1: {
            Equipe e = ler_equipe(0);
            if (ne >= MAX_EQUIPES || !equipe_valida(e) || indice_equipe(equipes, ne, e.id) >= 0)
                puts("Dados invalidos, ID duplicado ou limite atingido.");
            else { cadastrar_equipe(equipes, &ne, e); puts("Equipe cadastrada."); }
            break;
        }