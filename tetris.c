#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Sala {
    char nome[50];
    struct Sala* esquerda;
    struct Sala* direita;
    char pista[50];
    char suspeitoLigado[50];
} Sala;

typedef struct Pista {
    char texto[50];
    struct Pista* esquerda;
    struct Pista* direita;
} Pista;

typedef struct NodoHash {
    char pista[50];
    char suspeito[50];
    int count;
    struct NodoHash* prox;
} NodoHash;

#define TAM_HASH 10

NodoHash* tabela[TAM_HASH];

int hash(char* texto) {
    int soma = 0;
    for(int i = 0; texto[i] != '\0'; i++) soma += texto[i];
    return soma % TAM_HASH;
}

void inserirHash(char* pista, char* suspeito) {
    int idx = hash(suspeito);
    NodoHash* atual = tabela[idx];
    while(atual != NULL) {
        if(strcmp(atual->suspeito, suspeito) == 0) {
            atual->count++;
            return;
        }
        atual = atual->prox;
    }
    NodoHash* novo = malloc(sizeof(NodoHash));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->count = 1;
    novo->prox = tabela[idx];
    tabela[idx] = novo;
}

void listarAssociacoes() {
    for(int i=0;i<TAM_HASH;i++) {
        NodoHash* n = tabela[i];
        while(n != NULL) {
            printf("Pista: %s -> Suspeito: %s (%d)\n", n->pista, n->suspeito, n->count);
            n = n->prox;
        }
    }
}

void suspeitoMaisProvavel() {
    char melhor[50] = "";
    int maior = 0;

    for(int i=0;i<TAM_HASH;i++) {
        NodoHash* n = tabela[i];
        while(n != NULL) {
            if(n->count > maior) {
                maior = n->count;
                strcpy(melhor, n->suspeito);
            }
            n = n->prox;
        }
    }

    if(maior > 0) {
        printf("\nSuspeito mais provável: %s (%d pistas)\n", melhor, maior);
    }
}

Pista* inserirBST(Pista* raiz, char* texto) {
    if(raiz == NULL) {
        Pista* novo = malloc(sizeof(Pista));
        strcpy(novo->texto, texto);
        novo->esquerda = novo->direita = NULL;
        return novo;
    }
    if(strcmp(texto, raiz->texto) < 0)
        raiz->esquerda = inserirBST(raiz->esquerda, texto);
    else if(strcmp(texto, raiz->texto) > 0)
        raiz->direita = inserirBST(raiz->direita, texto);
    return raiz;
}

void emOrdem(Pista* raiz) {
    if(raiz == NULL) return;
    emOrdem(raiz->esquerda);
    printf("%s\n", raiz->texto);
    emOrdem(raiz->direita);
}

Sala* criarSala(char* nome, char* pista, char* suspeito) {
    Sala* s = malloc(sizeof(Sala));
    strcpy(s->nome, nome);
    if(pista) strcpy(s->pista, pista); else strcpy(s->pista, "");
    if(suspeito) strcpy(s->suspeitoLigado, suspeito); else strcpy(s->suspeitoLigado, "");
    s->esquerda = s->direita = NULL;
    return s;
}

void explorarSalas(Sala* raiz, Pista** arvorePistas) {
    Sala* atual = raiz;
    char opc;

    while(atual != NULL) {
        printf("\nVocê está em: %s\n", atual->nome);

        if(strlen(atual->pista) > 0) {
            printf("Pista encontrada: %s\n", atual->pista);
            *arvorePistas = inserirBST(*arvorePistas, atual->pista);
            inserirHash(atual->pista, atual->suspeitoLigado);
        }

        printf("Escolha (e=esquerda, d=direita, s=sair): ");
        scanf(" %c", &opc);

        if(opc == 's') break;
        else if(opc == 'e') atual = atual->esquerda;
        else if(opc == 'd') atual = atual->direita;
        else printf("Opção inválida.\n");
    }
}

int main() {
    for(int i=0;i<TAM_HASH;i++) tabela[i] = NULL;

    Pista* arvorePistas = NULL;

    Sala* hall = criarSala("Hall de Entrada", "", "");
    Sala* biblioteca = criarSala("Biblioteca", "Livro rasgado", "Mordomo");
    Sala* cozinha = criarSala("Cozinha", "Faca suja", "Cozinheiro");
    Sala* sotao = criarSala("Sótão", "Velha fotografia", "Jardineiro");
    Sala* porao = criarSala("Porão", "Chave antiga", "Mordomo");

    hall->esquerda = biblioteca;
    hall->direita = cozinha;
    biblioteca->esquerda = sotao;
    biblioteca->direita = porao;

    explorarSalas(hall, &arvorePistas);

    printf("\n=== Pistas coletadas (ordem alfabética) ===\n");
    emOrdem(arvorePistas);

    printf("\n=== Relações Pista → Suspeito ===\n");
    listarAssociacoes();

    suspeitoMaisProvavel();

    return 0;
}
