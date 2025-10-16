#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Territorio {
    char nome[50];
    char cor[20];
    int tropas;
};

// Função para remover o '\n' do final do fgets
void remove_newline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

// Função que verifica se a string tem só letras e espaços
int validar_string(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i]) && str[i] != ' ') {
            return 0; // inválido
        }
    }
    return 1; // válido
}

int main() {
    struct Territorio mapa[5];

    // Limpa a tela
    printf("\033[2J\033[H");

    printf("\033[1;34m=== Cadastro de Territórios - WAR Estruturado ===\033[0m\n\n");

    for (int i = 0; i < 5; i++) {
        // Leitura e validação do nome
        do {
            printf("\033[1;32mDigite o nome do território %d: \033[0m", i + 1);
            fgets(mapa[i].nome, 50, stdin);
            remove_newline(mapa[i].nome);
            if (!validar_string(mapa[i].nome)) {
                printf("\033[1;31mNome inválido! Use apenas letras e espaços.\033[0m\n");
            }
        } while (!validar_string(mapa[i].nome));

        // Leitura e validação da cor
        do {
            printf("\033[1;32mDigite a cor do exército: \033[0m");
            fgets(mapa[i].cor, 20, stdin);
            remove_newline(mapa[i].cor);
            if (!validar_string(mapa[i].cor)) {
                printf("\033[1;31mCor inválida! Use apenas letras e espaços.\033[0m\n");
            }
        } while (!validar_string(mapa[i].cor));

        // Leitura e validação do número de tropas
        int result;
        do {
            printf("\033[1;32mDigite o número de tropas: \033[0m");
            result = scanf("%d", &mapa[i].tropas);
            while (getchar() != '\n'); // limpa buffer
            if (result != 1) {
                printf("\033[1;31mNúmero inválido! Digite um número inteiro.\033[0m\n");
            }
        } while (result != 1);
    }

    // Exibição dos dados
    printf("\n\033[1;34m=== Estado Atual do Mapa ===\033[0m\n");
    for (int i = 0; i < 5; i++) {
        printf("\n\033[1;36mTerritório %d:\033[0m\n", i + 1);
        printf("  Nome: \033[1;33m%s\033[0m\n", mapa[i].nome);
        printf("  Cor do exército: \033[1;33m%s\033[0m\n", mapa[i].cor);
        printf("  Número de tropas: \033[1;33m%d\033[0m\n", mapa[i].tropas);
    }

    return 0;
}
