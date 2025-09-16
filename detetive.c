#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING 100
#define HASH_SIZE 10

// Estruturas de dados

// 1. Árvore Binária para o mapa da mansão
typedef struct Comodo {
    char nome[MAX_STRING];
    char descricao[MAX_STRING];
    struct Comodo *esquerda;
    struct Comodo *direita;
} Comodo;

// 2. Árvore de Busca Binária para as pistas
typedef struct Pista {
    char categoria[MAX_STRING];
    char descricao[MAX_STRING];
    struct Pista *esq;
    struct Pista *dir;
} Pista;

// 3. Tabela Hash para suspeitos e pistas
typedef struct Suspeito {
    char nome[MAX_STRING];
    char pistas_associadas[10][MAX_STRING];
    int num_pistas;
    struct Suspeito *proximo;
} Suspeito;

// Funções para a Árvore Binária (Mapa da Mansão)
Comodo* criar_comodo(const char *nome, const char *descricao) {
    Comodo *novo = (Comodo*)malloc(sizeof(Comodo));
    strcpy(novo->nome, nome);
    strcpy(novo->descricao, descricao);
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

void inserir_comodo(Comodo **raiz, Comodo *novo) {
    if (*raiz == NULL) {
        *raiz = novo;
    } else {
        // Para simplificar, vamos inserir baseado na ordem alfabética
        if (strcmp(novo->nome, (*raiz)->nome) < 0) {
            inserir_comodo(&(*raiz)->esquerda, novo);
        } else {
            inserir_comodo(&(*raiz)->direita, novo);
        }
    }
}

void explorar_mapa(Comodo *raiz) {
    if (raiz != NULL) {
        explorar_mapa(raiz->esquerda);
        printf("Comodo: %s\n", raiz->nome);
        printf("Descricao: %s\n\n", raiz->descricao);
        explorar_mapa(raiz->direita);
    }
}

// Funções para a Árvore de Busca Binária (Pistas)
Pista* criar_pista(const char *categoria, const char *descricao) {
    Pista *nova = (Pista*)malloc(sizeof(Pista));
    strcpy(nova->categoria, categoria);
    strcpy(nova->descricao, descricao);
    nova->esq = NULL;
    nova->dir = NULL;
    return nova;
}

Pista* inserir_pista(Pista *raiz, Pista *nova) {
    if (raiz == NULL) {
        return nova;
    }
    
    int comparacao = strcmp(nova->categoria, raiz->categoria);
    
    if (comparacao < 0) {
        raiz->esq = inserir_pista(raiz->esq, nova);
    } else if (comparacao > 0) {
        raiz->dir = inserir_pista(raiz->dir, nova);
    } else {
        // Mesma categoria, ordenar por descrição
        if (strcmp(nova->descricao, raiz->descricao) < 0) {
            raiz->esq = inserir_pista(raiz->esq, nova);
        } else {
            raiz->dir = inserir_pista(raiz->dir, nova);
        }
    }
    
    return raiz;
}

void exibir_pistas_ordenadas(Pista *raiz) {
    if (raiz != NULL) {
        exibir_pistas_ordenadas(raiz->esq);
        printf("Categoria: %s\n", raiz->categoria);
        printf("Pista: %s\n\n", raiz->descricao);
        exibir_pistas_ordenadas(raiz->dir);
    }
}

// Funções para a Tabela Hash (Suspeitos)
int hash_function(const char *nome) {
    int soma = 0;
    for (int i = 0; nome[i] != '\0'; i++) {
        soma += tolower(nome[i]);
    }
    return soma % HASH_SIZE;
}

Suspeito* criar_suspeito(const char *nome) {
    Suspeito *novo = (Suspeito*)malloc(sizeof(Suspeito));
    strcpy(novo->nome, nome);
    novo->num_pistas = 0;
    novo->proximo = NULL;
    return novo;
}

void associar_pista_suspeito(Suspeito *tabela_hash[], const char *nome_suspeito, const char *pista) {
    int indice = hash_function(nome_suspeito);
    Suspeito *atual = tabela_hash[indice];
    
    while (atual != NULL) {
        if (strcmp(atual->nome, nome_suspeito) == 0) {
            if (atual->num_pistas < 10) {
                strcpy(atual->pistas_associadas[atual->num_pistas], pista);
                atual->num_pistas++;
            }
            return;
        }
        atual = atual->proximo;
    }
    
    // Suspeito não encontrado, criar novo
    Suspeito *novo = criar_suspeito(nome_suspeito);
    strcpy(novo->pistas_associadas[0], pista);
    novo->num_pistas = 1;
    novo->proximo = tabela_hash[indice];
    tabela_hash[indice] = novo;
}

void exibir_suspeitos_pistas(Suspeito *tabela_hash[]) {
    printf("=== SUSPEITOS E PISTAS ASSOCIADAS ===\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        Suspeito *atual = tabela_hash[i];
        while (atual != NULL) {
            printf("Suspeito: %s\n", atual->nome);
            printf("Pistas associadas:\n");
            for (int j = 0; j < atual->num_pistas; j++) {
                printf("  - %s\n", atual->pistas_associadas[j]);
            }
            printf("\n");
            atual = atual->proximo;
        }
    }
}

// Função principal
int main() {
    printf("=== DETECTIVE QUEST - INICIANDO JOGO ===\n\n");
    
    // Inicializar estruturas
    Comodo *mapa_mansao = NULL;
    Pista *arvore_pistas = NULL;
    Suspeito *tabela_hash[HASH_SIZE] = {NULL};
    
    // Criar cômodos da mansão
    Comodo *sala = criar_comodo("Sala", "Uma sala espacosa com uma lareira e poltronas confortaveis");
    Comodo *biblioteca = criar_comodo("Biblioteca", "Estantes repletas de livros antigos e uma escrivaninha");
    Comodo *cozinha = criar_comodo("Cozinha", "Utensilios brilhantes e um aroma de comida recente");
    Comodo *quarto = criar_comodo("Quarto", "Cama grande e um armario semi-aberto");
    
    // Construir mapa da mansão
    inserir_comodo(&mapa_mansao, sala);
    inserir_comodo(&mapa_mansao, biblioteca);
    inserir_comodo(&mapa_mansao, cozinha);
    inserir_comodo(&mapa_mansao, quarto);
    
    // Adicionar pistas
    Pista *pista1 = criar_pista("Arma", "Castical de prata com manchas suspeitas");
    Pista *pista2 = criar_pista("Documento", "Testamento rasgado na biblioteca");
    Pista *pista3 = criar_pista("Objeto Pessoal", "Relogio de bolso quebrado");
    
    arvore_pistas = inserir_pista(arvore_pistas, pista1);
    arvore_pistas = inserir_pista(arvore_pistas, pista2);
    arvore_pistas = inserir_pista(arvore_pistas, pista3);
    
    // Associar pistas a suspeitos
    associar_pista_suspeito(tabela_hash, "Sr. Mostarda", "Castical de prata com manchas suspeitas");
    associar_pista_suspeito(tabela_hash, "Sra. Scarlet", "Testamento rasgado na biblioteca");
    associar_pista_suspeito(tabela_hash, "Coronel Mustard", "Relogio de bolso quebrado");
    
    // Menu do jogo
    int opcao;
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Explorar mansao\n");
        printf("2. Ver pistas coletadas\n");
        printf("3. Ver suspeitos e pistas associadas\n");
        printf("4. Fazer acusacao final\n");
        printf("0. Sair do jogo\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpar buffer
        
        switch (opcao) {
            case 1:
                printf("\n=== EXPLORANDO MANSAO ===\n");
                explorar_mapa(mapa_mansao);
                break;
                
            case 2:
                printf("\n=== PISTAS COLETADAS ===\n");
                exibir_pistas_ordenadas(arvore_pistas);
                break;
                
            case 3:
                exibir_suspeitos_pistas(tabela_hash);
                break;
                
            case 4:
                printf("\n=== ACUSACAO FINAL ===\n");
                printf("Funcionalidade de acusacao final sera implementada aqui!\n");
                break;
                
            case 0:
                printf("Saindo do jogo...\n");
                break;
                
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    
    // Liberar memória (implementar funções de liberação completa)
    
    return 0;
}