#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 5
#define MAX_NOME 30

// Cores ANSI
#define ANSI_RESET   "\033[0m"
#define ANSI_RED     "\033[31m"
#define ANSI_GREEN   "\033[32m"
#define ANSI_YELLOW  "\033[33m"
#define ANSI_CYAN    "\033[36m"

typedef enum {
    CONQUISTAR_3,
    DESTRUIR_VERDE
} Missao;

typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_NOME];
    int tropas;
    int dono; // 0 = jogador 1, 1 = jogador 2
} Territorio;

typedef struct {
    char nome[MAX_NOME];
    Missao missao;
    int conquistas;
} Jogador;

void inicializarMapa(Territorio *mapa) {
    const char *nomes[] = {"América", "Europa", "Ásia", "África", "Oceania"};
    const char *cores[] = {"Verde", "Vermelho", "Azul", "Amarelo", "Preto"};

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        strcpy(mapa[i].nome, nomes[i]);
        strcpy(mapa[i].cor, cores[i % 5]);
        mapa[i].tropas = 3 + rand() % 3; // 3 a 5 tropas
        mapa[i].dono = i % 2; // alterna donos entre jogadores
    }
}

void mostrarMapa(const Territorio *mapa) {
    printf(ANSI_CYAN "\n🌍 Mapa Atual:\n" ANSI_RESET);
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d | Dono: Jogador %d\n",
               i + 1, mapa[i].nome, mapa[i].cor, mapa[i].tropas, mapa[i].dono + 1);
    }
}

void exibirMissao(const Jogador *j) {
    printf(ANSI_YELLOW "\n🎯 Missão de %s: ", j->nome);
    if (j->missao == CONQUISTAR_3) {
        printf("Conquistar 3 territórios\n" ANSI_RESET);
    } else {
        printf("Destruir o exército Verde\n" ANSI_RESET);
    }
}

void sortearMissoes(Jogador *jogadores) {
    jogadores[0].missao = rand() % 2;
    jogadores[1].missao = rand() % 2;
}

void simularBatalha(Territorio *mapa, int at, int def, Jogador *jogadores) {
    // Apenas jogador 1 ataca, e defensor deve ser do jogador 2
    if (mapa[at].dono != 0) {
        printf(ANSI_RED "⚠️ Território atacante não pertence ao Jogador 1.\n" ANSI_RESET);
        return;
    }
    if (mapa[def].dono == 0) {
        printf(ANSI_RED "⚠️ Território defensor não pertence ao Jogador 2.\n" ANSI_RESET);
        return;
    }
    if (at == def) {
        printf(ANSI_RED "⚠️ Atacante e defensor não podem ser o mesmo território.\n" ANSI_RESET);
        return;
    }
    if (mapa[at].tropas <= 1) {
        printf(ANSI_RED "⚠️ Território atacante precisa ter mais de 1 tropa para atacar.\n" ANSI_RESET);
        return;
    }

    int dado_at = rand() % 6 + 1;
    int dado_def = rand() % 6 + 1;

    printf(ANSI_CYAN "\n🎲 Ataque: %s vs %s\n" ANSI_RESET, mapa[at].nome, mapa[def].nome);
    printf("Atacante rolou: %d | Defensor rolou: %d\n", dado_at, dado_def);

    if (dado_at >= dado_def) {
        mapa[def].tropas--;
        printf(ANSI_GREEN "✅ Defesa perdeu 1 tropa!\n" ANSI_RESET);
        if (mapa[def].tropas <= 0) {
            printf(ANSI_GREEN "🏳️ %s foi conquistado!\n" ANSI_RESET, mapa[def].nome);
            mapa[def].dono = 0;
            mapa[def].tropas = 1;
            mapa[at].tropas--;
            jogadores[0].conquistas++;
        }
    } else {
        printf(ANSI_RED "❌ Ataque falhou.\n" ANSI_RESET);
        mapa[at].tropas--;
    }
}

int verificarMissao(Jogador *j, const Territorio *mapa) {
    if (j->missao == CONQUISTAR_3) {
        return j->conquistas >= 3;
    } else { // DESTRUIR_VERDE
        for (int i = 0; i < MAX_TERRITORIOS; i++) {
            if (strcmp(mapa[i].cor, "Verde") == 0 && mapa[i].dono != 0) {
                return 0;
            }
        }
        return 1;
    }
}

void menu(Territorio *mapa, Jogador *jogadores) {
    int opcao;
    do {
        mostrarMapa(mapa);
        printf(ANSI_YELLOW "\n🎮 Menu:\n1 - Atacar\n2 - Verificar Missão\n0 - Sair\nEscolha: " ANSI_RESET);
        if (scanf("%d", &opcao) != 1) {
            while(getchar() != '\n'); // limpa buffer
            opcao = -1;
        }
        getchar(); // limpa buffer

        if (opcao == 1) {
            int at, def;
            printf("Escolha território ATACANTE (1-%d): ", MAX_TERRITORIOS);
            scanf("%d", &at);
            printf("Escolha território DEFENSOR (1-%d): ", MAX_TERRITORIOS);
            scanf("%d", &def);
            getchar();
            if (at < 1 || at > MAX_TERRITORIOS || def < 1 || def > MAX_TERRITORIOS) {
                printf(ANSI_RED "Entrada inválida. Tente novamente.\n" ANSI_RESET);
                continue;
            }
            simularBatalha(mapa, at - 1, def - 1, jogadores);
        } else if (opcao == 2) {
            exibirMissao(&jogadores[0]);
            if (verificarMissao(&jogadores[0], mapa)) {
                printf(ANSI_GREEN "🎉 Você já cumpriu sua missão!\n" ANSI_RESET);
            } else {
                printf(ANSI_YELLOW "🚧 Missão ainda não cumprida.\n" ANSI_RESET);
            }
        } else if (opcao == 0) {
            printf("Saindo do jogo...\n");
        } else {
            printf(ANSI_RED "Opção inválida. Tente novamente.\n" ANSI_RESET);
        }

        if (verificarMissao(&jogadores[0], mapa)) {
            printf(ANSI_GREEN "\n🎉 Missão cumprida! %s venceu!\n" ANSI_RESET, jogadores[0].nome);
            break;
        }

    } while (opcao != 0);
}

int main() {
    srand(time(NULL));
    Territorio mapa[MAX_TERRITORIOS];
    Jogador jogadores[2] = { {"Jogador 1", 0, 0}, {"Jogador 2", 0, 0} };

    inicializarMapa(mapa);
    sortearMissoes(jogadores);
    exibirMissao(&jogadores[0]);
    menu(mapa, jogadores);

    return 0;
}
