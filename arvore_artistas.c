#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "arvore_albuns.c" 


void rotacao_esquerda_artista(NoArtista **raiz, NoArtista *x) {
    NoArtista *y = x->dir;
    x->dir = y->esq;
    if (y->esq) y->esq->pai = x;
    y->pai = x->pai;
    if (!x->pai) *raiz = y;
    else if (x == x->pai->esq) x->pai->esq = y;
    else x->pai->dir = y;
    y->esq = x;
    x->pai = y;
}

void rotacao_direita_artista(NoArtista **raiz, NoArtista *y) {
    NoArtista *x = y->esq;
    y->esq = x->dir;
    if (x->dir) x->dir->pai = y;
    x->pai = y->pai;
    if (!y->pai) *raiz = x;
    else if (y == y->pai->esq) y->pai->esq = x;
    else y->pai->dir = x;
    x->dir = y;
    y->pai = x;
}

void corrigir_insercao_artista(NoArtista **raiz, NoArtista *z) {
    while (z->pai && z->pai->cor == VERMELHO) {
        NoArtista *avo = z->pai->pai;
        if (!avo) break;
        if (z->pai == avo->esq) {
            NoArtista *tio = avo->dir;
            if (tio && tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                z = avo;
            } else {
                if (z == z->pai->dir) {
                    z = z->pai;
                    rotacao_esquerda_artista(raiz, z);
                }
                z->pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_direita_artista(raiz, avo);
            }
        } else {
            NoArtista *tio = avo->esq;
            if (tio && tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                z = avo;
            } else {
                if (z == z->pai->esq) {
                    z = z->pai;
                    rotacao_direita_artista(raiz, z);
                }
                z->pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_esquerda_artista(raiz, avo);
            }
        }
    }
    (*raiz)->cor = PRETO;
}

NoArtista *criar_artista(const char *nome, const char *estilo) {
    NoArtista *novo = (NoArtista*)malloc(sizeof(NoArtista));
    strncpy(novo->nome, nome, sizeof(novo->nome)-1);
    novo->nome[sizeof(novo->nome)-1] = '\0';
    strncpy(novo->estilo, estilo, sizeof(novo->estilo)-1);
    novo->estilo[sizeof(novo->estilo)-1] = '\0';
    novo->qtd_albuns = 0;
    novo->albuns = NULL; // cada artista começa sem álbuns
    novo->esq = novo->dir = novo->pai = NULL;
    novo->cor = VERMELHO;
    return novo;
}

void inserir_artista(NoArtista **raiz, NoArtista *z) {
    NoArtista *y = NULL;
    NoArtista *x = *raiz;
    while (x) {
        y = x;
        if (strcmp(z->nome, x->nome) < 0) x = x->esq;
        else x = x->dir;
    }
    z->pai = y;
    if (!y) *raiz = z;
    else if (strcmp(z->nome, y->nome) < 0) y->esq = z;
    else y->dir = z;
    corrigir_insercao_artista(raiz, z);
}

NoArtista *buscar_artista(NoArtista *raiz, const char *nome) {
    NoArtista *atual = raiz;
    while (atual) {
        int cmp = strcmp(nome, atual->nome);
        if (cmp == 0) return atual;
        if (cmp < 0) atual = atual->esq;
        else atual = atual->dir;
    }
    return NULL;
}

void imprimir_artistas(NoArtista *raiz, int nivel) {
    if (!raiz) return;
    imprimir_artistas(raiz->esq, nivel + 1);
    for (int i = 0; i < nivel; i++) printf("   ");
    printf("Artista: %s - Estilo: %s - %s\\n", 
           raiz->nome, raiz->estilo,
           raiz->cor == VERMELHO ? "Vermelho" : "Preto");
    imprimir_albuns(raiz->albuns, nivel + 1);
    imprimir_artistas(raiz->dir, nivel + 1);
}

void liberar_artistas(NoArtista *raiz) {
    if (!raiz) return;
    liberar_artistas(raiz->esq);
    liberar_artistas(raiz->dir);
    liberar_albuns(raiz->albuns);
    free(raiz);
}
