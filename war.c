#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Códigos ANSI para cores
#define ANSI_RESET   "\033[0m"
#define ANSI_RED     "\033[31m"
#define ANSI_GREEN   "\033[32m"
#define ANSI_YELLOW  "\033[33m"
#define ANSI_CYAN    "\033[36m"

struct Territorio {
    char nome[50];
    char cor[20];
    int tropas;
};

void remove_newline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

int validar_string(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i]) && str[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

void simular_batalha(struct Territorio *mapa, int atacante, int defensor) {
    if (atacante == defensor) {
        printf(ANSI_RED "Um território não pode atacar a si mesmo.\n" ANSI_RESET);
        return;
    }

    if (mapa[atacante].tropas <= 1) {
        printf(ANSI_RED "O território %s não tem tropas suficientes para atacar.\n" ANSI_RESET, mapa[atacante].nome);
        return;
    }

    if (mapa[defensor].tropas <= 0) {
        printf(ANSI_YELLOW "O território %s já foi conquistado.\n" ANSI_RESET, mapa[defensor].nome);
        return;
    }

    int dado_ataque = rand() % 6 + 1;
    int dado_defesa = rand() % 6 + 1;

    printf(ANSI_CYAN "\n🎲 Batalha entre %s (atacante) e %s (defensor)\n" ANSI_RESET,
           mapa[atacante].nome, mapa[defensor].nome);
    printf("Dado do atacante: %d\n", dado_ataque);
    printf("Dado do defensor: %d\n", dado_defesa);

    if (dado_ataque >= dado_defesa) {
        mapa[defensor].tropas--;
        printf(ANSI_GREEN "✅ O defensor perdeu 1 tropa!\n" ANSI_RESET);

        if (mapa[defensor].tropas <= 0) {
            printf(ANSI_GREEN "🏳️ O território %s foi conquistado por %s!\n" ANSI_RESET,
                   mapa[defensor].nome, mapa[atacante].nome);
            strcpy(mapa[defensor].cor, mapa[atacante].cor);
            mapa[defensor].tropas = 1;
            mapa[atacante].tropas--;
        }
    } else {
        printf(ANSI_YELLOW "🛡️ O defensor resistiu ao ataque!\n" ANSI_RESET);
    }

    printf("Status após a batalha:\n");
    printf("%s: %d tropas\n", mapa[atacante].nome, mapa[atacante].tropas);
    printf("%s: %d tropas\n\n", mapa[defensor].nome, mapa[defensor].tropas);
}

void mostrar_mapa(struct Territorio *mapa, int n) {
    printf(ANSI_CYAN "\n📍 Estado Atual do Mapa:\n" ANSI_RESET);
    for (int i = 0; i < n; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n", i + 1,
               mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("\n");
}

int main() {
    int n = 5;
    struct Territorio *mapa = calloc(n, sizeof(struct Territorio));
    if (mapa == NULL) {
        printf(ANSI_RED "Erro ao alocar memória.\n" ANSI_RESET);
        return 1;
    }

    srand(time(NULL)); // Inicializa rand()

    // Cadastro
    printf(ANSI_CYAN "=== Cadastro dos Territórios ===\n" ANSI_RESET);
    for (int i = 0; i < n; i++) {
        do {
            printf(ANSI_YELLOW "Nome do território %d: " ANSI_RESET, i + 1);
            fgets(mapa[i].nome, 50, stdin);
            remove_newline(mapa[i].nome);
        } while (!validar_string(mapa[i].nome));

        do {
            printf(ANSI_YELLOW "Cor do exército: " ANSI_RESET);
            fgets(mapa[i].cor, 20, stdin);
            remove_newline(mapa[i].cor);
        } while (!validar_string(mapa[i].cor));

        int resultado;
        do {
            printf(ANSI_YELLOW "Número de tropas: " ANSI_RESET);
            resultado = scanf("%d", &mapa[i].tropas);
            while (getchar() != '\n');
        } while (resultado != 1 || mapa[i].tropas < 1);
    }

    // Loop de batalhas
    int continuar;
    do {
        mostrar_mapa(mapa, n);

        int at, def;
        printf(ANSI_YELLOW "Escolha o território ATACANTE (1 a %d): " ANSI_RESET, n);
        scanf("%d", &at);
        printf(ANSI_YELLOW "Escolha o território DEFENSOR (1 a %d): " ANSI_RESET, n);
        scanf("%d", &def);
        while (getchar() != '\n');

        if (at < 1 || at > n || def < 1 || def > n) {
            printf(ANSI_RED "Índices inválidos. Tente novamente.\n" ANSI_RESET);
        } else {
            simular_batalha(mapa, at - 1, def - 1);
        }

        printf(ANSI_YELLOW "Deseja realizar outra batalha? (1 = Sim, 0 = Não): " ANSI_RESET);
        scanf("%d", &continuar);
        while (getchar() != '\n');
    } while (continuar == 1);

    free(mapa);
    return 0;
}
