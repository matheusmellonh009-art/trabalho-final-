#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== dados.h ===== */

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

/* ===== util.c ===== */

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

/* ===== equipes.c ===== */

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

/* ===== partidas.c ===== */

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

/* ===== arquivo.c ===== */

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

    /* Dados ficticios de exemplo quando os arquivos nao existem ou estao vazios. */
    if (*ne == 0) {
        static const Equipe exemplos[] = {
            {1, 1, "Boston Celtics", "Leste", "Atlantic"},
            {2, 1, "New York Knicks", "Leste", "Atlantic"},
            {3, 1, "Milwaukee Bucks", "Leste", "Central"},
            {4, 1, "Miami Heat", "Leste", "Southeast"},
            {5, 1, "Los Angeles Lakers", "Oeste", "Pacific"},
            {6, 1, "Golden State Warriors", "Oeste", "Pacific"},
            {7, 1, "Denver Nuggets", "Oeste", "Northwest"},
            {8, 1, "Dallas Mavericks", "Oeste", "Southwest"}
        };
        memcpy(equipes, exemplos, sizeof exemplos);
        *ne = (int)(sizeof exemplos / sizeof exemplos[0]);
    }
    if (*np == 0) {
        static const Partida exemplos[] = {
            {1, 1, 2, 112, 105, 1, "2026-10-20"},
            {2, 3, 4, 108, 101, 1, "2026-10-21"},
            {3, 5, 6, 119, 114, 1, "2026-10-21"},
            {4, 7, 8, 110, 106, 1, "2026-10-22"},
            {5, 2, 3, 0, 0, 0, "2026-11-25"}
        };
        memcpy(partidas, exemplos, sizeof exemplos);
        *np = (int)(sizeof exemplos / sizeof exemplos[0]);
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

/* ===== classificacao.c ===== */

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

/* ===== main.c ===== */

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
        case 2: listar_equipes(equipes, ne); break;
        case 3: {
            int id = ler_numero("ID (0 para buscar pelo nome): "), i;
            if (id) i = indice_equipe(equipes, ne, id);
            else {
                char nome[TAM_NOME];
                ler_texto("Nome exato: ", nome, sizeof nome);
                i = buscar_equipe_nome(equipes, ne, nome);
            }
            if (i >= 0 && equipes[i].ativo)
                printf("%d | %s | %s | %s\n", equipes[i].id, equipes[i].nome, equipes[i].conferencia, equipes[i].divisao);
            else puts("Equipe nao encontrada.");
            break;
        }
        case 4: {
            int id = ler_numero("ID da equipe a alterar: ");
            Equipe e = ler_equipe(id);
            if (alterar_equipe(equipes, ne, id, e)) puts("Equipe alterada.");
            else puts("Equipe inexistente ou dados invalidos.");
            break;
        }
        case 5: {
            int id = ler_numero("ID da equipe a excluir: ");
            if (excluir_equipe(equipes, ne, id)) puts("Equipe inativada.");
            else puts("Equipe nao encontrada.");
            break;
        }
        case 6: {
            int id = ler_numero("ID da partida: ");
            Partida p = ler_partida(id);
            if (np >= MAX_PARTIDAS || indice_partida(partidas, np, id) >= 0 || !partida_valida(p, equipes, ne))
                puts("Dados invalidos/duplicados ou limite atingido.");
            else if (cadastrar_partida(partidas, &np, p)) puts("Partida cadastrada.");
            break;
        }
        case 7: listar_partidas(partidas, np, equipes, ne); break;
        case 8: {
            int i = indice_partida(partidas, np, ler_numero("ID da partida: "));
            if (i < 0) puts("Partida nao encontrada.");
            else printf("%d | %s | %s %d x %d %s | %s\n", partidas[i].id, partidas[i].data,
                        nome_equipe(equipes, ne, partidas[i].casa), partidas[i].pontos_casa,
                        partidas[i].pontos_visitante, nome_equipe(equipes, ne, partidas[i].visitante),
                        partidas[i].realizada ? "Finalizada" : "Agendada");
            break;
        }
        case 9: {
            int id = ler_numero("ID da partida a alterar: ");
            Partida p = ler_partida(id);
            if (!partida_valida(p, equipes, ne) || !alterar_partida(partidas, np, id, p))
                puts("Partida inexistente ou dados invalidos.");
            else puts("Partida alterada.");
            break;
        }
        case 10: {
            int id = ler_numero("ID da partida a excluir: ");
            if (excluir_partida(partidas, &np, id)) puts("Partida excluida.");
            else puts("Partida nao encontrada.");
            break;
        }
        case 11: mostrar_classificacao(equipes, ne, partidas, np); break;
        case 0: break;
        default: puts("Opcao invalida.");
        }
        if (opcao != 0 && !salvar_dados(equipes, ne, partidas, np)) puts("Erro ao gravar os arquivos.");
    } while (opcao != 0);
    if (!salvar_dados(equipes, ne, partidas, np)) puts("Erro ao gravar os arquivos.");
    else puts("Dados salvos. Ate logo.");
    return 0;
}
