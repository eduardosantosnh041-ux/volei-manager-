/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/

#include <stdio.h>

#define TIMES 6
#define PARTIDAS 15

typedef struct {
    char nome[30];
    char escola[40];
    char treinador[30];
} Time;

typedef struct {
    int time1;
    int time2;
    int rodada;
    int sets1;
    int sets2;
    int realizado;
} Partida;

Time times[TIMES] = {
    {"IFSUL Noia", "IFSUL NH", "Yuri malvadao"},
    {"Liberato", "Instituto Liberato", "Pedrin"},
    {"IACS", "IACS", "Marcos"},
    {"Sinodal SL", "Instituto Sinodal", "Vitor"},
    {"Dohms", "Dom Pastor", "Kleber"},
    {"Rio Branco", "Instituto Rio Branco", "Trator"}
};

/* Todas as partidas ja selecionadas */

Partida partidas[PARTIDAS] = {
    {0, 5, 1, 0, 0, 0},
    {1, 4, 1, 0, 0, 0},
    {2, 3, 1, 0, 0, 0},

    {0, 4, 2, 0, 0, 0},
    {5, 3, 2, 0, 0, 0},
    {1, 2, 2, 0, 0, 0},

    {0, 3, 3, 0, 0, 0},
    {4, 2, 3, 0, 0, 0},
    {5, 1, 3, 0, 0, 0},

    {0, 2, 4, 0, 0, 0},
    {3, 1, 4, 0, 0, 0},
    {4, 5, 4, 0, 0, 0},

    {0, 1, 5, 0, 0, 0},
    {2, 5, 5, 0, 0, 0},
    {3, 4, 5, 0, 0, 0}
};

void listarRodadas() {
    int i;

    printf("\n===== RODADAS DA SERIE OURO =====\n");

    for (int r = 1; r <= 5; r++) {

        printf("\n--- RODADA %d ---\n", r);

        for (i = 0; i < PARTIDAS; i++) {

            if (partidas[i].rodada == r) {

                printf("Jogo %02d: %s x %s",
                    i + 1,
                    times[partidas[i].time1].nome,
                    times[partidas[i].time2].nome);

                if (partidas[i].realizado) {
                    printf(" | %d x %d",
                        partidas[i].sets1,
                        partidas[i].sets2);
                } else {
                    printf(" | PENDENTE");
                }

                printf("\n");
            }
        }
    }
}

void adicionarResultado() {
    int id, s1, s2;

    listarRodadas();

    printf("\nDigite o numero do jogo: ");
    scanf("%d", &id);

    if (id < 1 || id > PARTIDAS) {
        printf("Jogo invalido!\n");
        return;
    }

    id--;

    printf("\n%s x %s\n",
        times[partidas[id].time1].nome,
        times[partidas[id].time2].nome);

    do {
        printf("Sets do primeiro time: ");
        scanf("%d", &s1);

        printf("Sets do segundo time: ");
        scanf("%d", &s2);

        if (!((s1 == 2 && (s2 == 0 || s2 == 1)) ||
              (s2 == 2 && (s1 == 0 || s1 == 1)))) {

            printf("Resultado invalido! Digite um placar valido.\n");
        }

    } while (!((s1 == 2 && (s2 == 0 || s2 == 1)) ||
               (s2 == 2 && (s1 == 0 || s1 == 1))));

    partidas[id].sets1 = s1;
    partidas[id].sets2 = s2;
    partidas[id].realizado = 1;

    printf("\nResultado registrado com sucesso!\n");
}

void classificacao() {

    int pontos[TIMES] = {0};
    int vitorias[TIMES] = {0};
    int derrotas[TIMES] = {0};
    int setsPro[TIMES] = {0};
    int setsContra[TIMES] = {0};

    int i, j;

    for (i = 0; i < PARTIDAS; i++) {

        if (!partidas[i].realizado)
            continue;

        int a = partidas[i].time1;
        int b = partidas[i].time2;

        int s1 = partidas[i].sets1;
        int s2 = partidas[i].sets2;

        setsPro[a] += s1;
        setsContra[a] += s2;

        setsPro[b] += s2;
        setsContra[b] += s1;

        if (s1 > s2) {
            vitorias[a]++;
            derrotas[b]++;

            pontos[a] += (s2 == 0) ? 3 : 2;

            if (s2 == 1)
                pontos[b]++;
        } else {
            vitorias[b]++;
            derrotas[a]++;

            pontos[b] += (s1 == 0) ? 3 : 2;

            if (s1 == 1)
                pontos[a]++;
        }
    }

    int ordem[TIMES];

    for (i = 0; i < TIMES; i++)
        ordem[i] = i;

    for (i = 0; i < TIMES - 1; i++) {
        for (j = i + 1; j < TIMES; j++) {

            int a = ordem[i];
            int b = ordem[j];

            int saldoA = setsPro[a] - setsContra[a];
            int saldoB = setsPro[b] - setsContra[b];

            if (pontos[b] > pontos[a] ||
               (pontos[b] == pontos[a] &&
                vitorias[b] > vitorias[a]) ||
               (pontos[b] == pontos[a] &&
                vitorias[b] == vitorias[a] &&
                saldoB > saldoA)) {

                int aux = ordem[i];
                ordem[i] = ordem[j];
                ordem[j] = aux;
            }
        }
    }

    printf("\n========== CLASSIFICACAO ==========\n");

    printf("%-4s %-18s %3s %3s %3s %4s\n",
        "POS", "EQUIPE", "PJ", "V", "D", "PTS");

    for (i = 0; i < TIMES; i++) {

        int t = ordem[i];
        int pj = vitorias[t] + derrotas[t];

        printf("%-4d %-18s %3d %3d %3d %4d\n",
            i + 1,
            times[t].nome,
            pj,
            vitorias[t],
            derrotas[t],
            pontos[t]);
    }

    printf("===================================\n");
}

int main() {

    int opcao;

    do {

        printf("\n");
        printf("=================================\n");
        printf("       VOLEI MANAGER\n");
        printf("       SERIE OURO\n");
        printf("=================================\n");

        printf("1 - Ver equipes\n");
        printf("2 - Ver rodadas e partidas\n");
        printf("3 - Adicionar/alterar resultados\n");
        printf("4 - Classificacao\n");
        printf("0 - Sair\n");

        printf("\nEscolha: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:

                printf("\n===== EQUIPES CADASTRADAS =====\n");

                for (int i = 0; i < TIMES; i++) {

                    printf("\n%d - %s\n", i + 1, times[i].nome);
                    printf("Escola: %s\n", times[i].escola);
                    printf("Treinador: %s\n", times[i].treinador);
                }

                break;

            case 2:
                listarRodadas();
                break;

            case 3:
                adicionarResultado();
                break;

            case 4:
                classificacao();
                break;

            case 0:
                printf("\nEncerrando campeonato...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
