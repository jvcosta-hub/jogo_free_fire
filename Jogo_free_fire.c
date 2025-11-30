#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 10

// Definição da struct Item
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// Protótipos das funções
void inserirItem(Item inventario[], int *numItens);
void removerItem(Item inventario[], int *numItens);
void listarItens(Item inventario[], int numItens); // Protótipo mantido
void buscarItem(Item inventario[], int numItens);

int main() {
    Item inventario[MAX_ITEMS];
    int numItens = 0;
    int opcao;

    do {
        printf("\n--- Sistema de Inventario Inicial ---\n");
        printf("1. Cadastrar Item\n");
        printf("2. Remover Item\n");
        printf("3. Listar Itens (Tabela)\n");
        printf("4. Buscar Item\n");
        printf("5. Sair\n");
        printf("Escolha uma opcao: ");
        
        // Leitura da opção, garantindo que o buffer seja limpo depois
        if (scanf("%d", &opcao) != 1) {
            opcao = 0; // Define como opção inválida se a leitura falhar
        }
        getchar(); // Limpar o buffer do stdin apos scanf de int

        switch (opcao) {
            case 1:
                inserirItem(inventario, &numItens);
                listarItens(inventario, numItens); // Listar após inserir
                break;
            case 2:
                removerItem(inventario, &numItens);
                listarItens(inventario, numItens); // Listar após remover
                break;
            case 3:
                listarItens(inventario, numItens);
                break;
            case 4:
                buscarItem(inventario, numItens);
                break;
            case 5:
                printf("Saindo do sistema de loot inicial...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 5);

    return 0;
}

// Função para inserir um item no inventário
void inserirItem(Item inventario[], int *numItens) {
    if (*numItens >= MAX_ITEMS) {
        printf("Inventario cheio! Nao e possivel adicionar mais itens.\n");
        return;
    }
    
    Item novoItem;
    printf("\n--- Cadastro de Novo Item ---\n");
    printf("Digite o nome do item: ");
    fgets(novoItem.nome, sizeof(novoItem.nome), stdin);
    novoItem.nome[strcspn(novoItem.nome, "\n")] = 0; // Remove o newline

    printf("Digite o tipo do item (arma, municao, cura): ");
    fgets(novoItem.tipo, sizeof(novoItem.tipo), stdin);
    novoItem.tipo[strcspn(novoItem.tipo, "\n")] = 0; // Remove o newline

    printf("Digite a quantidade: ");
    scanf("%d", &novoItem.quantidade);
    getchar(); // Limpar o buffer do stdin apos scanf de int

    inventario[*numItens] = novoItem;
    (*numItens)++;
    printf("Item '%s' cadastrado com sucesso!\n", novoItem.nome);
}

// Função para remover um item do inventário
void removerItem(Item inventario[], int *numItens) {
    if (*numItens == 0) {
        printf("O inventario ja esta vazio.\n");
        return;
    }
    
    char nome[30];
    printf("\n--- Remocao de Item ---\n");
    printf("Digite o nome do item a ser removido: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = 0; // Remove o newline

    for (int i = 0; i < *numItens; i++) {
        if (strcmp(inventario[i].nome, nome) == 0) {
            // Move os itens para a esquerda para preencher o espaco
            for (int j = i; j < *numItens - 1; j++) {
                inventario[j] = inventario[j + 1];
            }
            (*numItens)--;
            printf("Item '%s' removido com sucesso!\n", nome);
            return;
        }
    }
    printf("Item '%s' nao encontrado!\n", nome);
}

// Funcao LISTAR ITENS com formato de tabela
void listarItens(Item inventario[], int numItens) {
    if (numItens == 0) {
        printf("\n[LISTAGEM] O inventario esta vazio.\n");
        return;
    }

    printf("\n--- LISTAGEM DE ITENS NO INVENTARIO ---\n");
    printf("+---------------------+--------------------+------------+\n");
    printf("| Nome                | Tipo               | Quantidade |\n");
    printf("+---------------------+--------------------+------------+\n");
    for (int i = 0; i < numItens; i++) {
        // Usa alinhamento a esquerda para strings e numero para quantidade
        printf("| %-19s | %-18s | %-10d |\n", inventario[i].nome, inventario[i].tipo, inventario[i].quantidade);
    }
    printf("+---------------------+--------------------+------------+\n");
    printf("Total de itens diferentes: %d/%d\n", numItens, MAX_ITEMS);
}

// Função para buscar um item no inventário (Busca Sequencial)
void buscarItem(Item inventario[], int numItens) {
    if (numItens == 0) {
        printf("O inventario esta vazio, nada para buscar.\n");
        return;
    }
    
    char nome[30];
    printf("\n--- Busca de Item ---\n");
    printf("Digite o nome do item a ser buscado: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = 0; // Remove o newline

    for (int i = 0; i < numItens; i++) {
        if (strcmp(inventario[i].nome, nome) == 0) {
            printf("Item encontrado:\n");
            printf("  Nome: %s\n  Tipo: %s\n  Quantidade: %d\n", inventario[i].nome, inventario[i].tipo, inventario[i].quantidade);
            return;
        }
    }
    printf("Item '%s' nao encontrado na mochila.\n", nome);
}