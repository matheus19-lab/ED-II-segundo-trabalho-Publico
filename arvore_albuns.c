#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "lista_musicas.c" 


void rotacao_esquerda(NoAlbum **raiz, NoAlbum *x) {
    NoAlbum *y = x->dir;
    x->dir = y->esq;
    if (y->esq) y->esq->pai = x;
    y->pai = x->pai;
    if (!x->pai) *raiz = y;
    else if (x == x->pai->esq) x->pai->esq = y;
    else x->pai->dir = y;
    y->esq = x;
    x->pai = y;
}

void rotacao_direita(NoAlbum **raiz, NoAlbum *y) {
    NoAlbum *x = y->esq;
    y->esq = x->dir;
    if (x->dir) x->dir->pai = y;
    x->pai = y->pai;
    if (!y->pai) *raiz = x;
    else if (y == y->pai->esq) y->pai->esq = x;
    else y->pai->dir = x;
    x->dir = y;
    y->pai = x;
}

void corrigir_insercao(NoAlbum **raiz, NoAlbum *z) {
    while (z->pai && z->pai->cor == VERMELHO) {
        NoAlbum *avo = z->pai->pai;
        if (!avo) break;
        if (z->pai == avo->esq) {
            NoAlbum *tio = avo->dir;
            if (tio && tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                z = avo;
            } else {
                if (z == z->pai->dir) {
                    z = z->pai;
                    rotacao_esquerda(raiz, z);
                }
                z->pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_direita(raiz, avo);
            }
        } else {
            NoAlbum *tio = avo->esq;
            if (tio && tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                z = avo;
            } else {
                if (z == z->pai->esq) {
                    z = z->pai;
                    rotacao_direita(raiz, z);
                }
                z->pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_esquerda(raiz, avo);
            }
        }
    }
    (*raiz)->cor = PRETO;
}

NoAlbum *criar_album(const char *titulo, int ano) {
    NoAlbum *novo = (NoAlbum*)malloc(sizeof(NoAlbum));
    strncpy(novo->titulo, titulo, sizeof(novo->titulo)-1);
    novo->titulo[sizeof(novo->titulo)-1] = '\0';
    novo->ano = ano;
    novo->qtd_musicas = 0;
    novo->musicas = NULL;
    novo->esq = novo->dir = novo->pai = NULL;
    novo->cor = VERMELHO;
    return novo;
}

void inserir_album(NoAlbum **raiz, NoAlbum *z) {
    NoAlbum *y = NULL;
    NoAlbum *x = *raiz;
    while (x) {
        y = x;
        if (strcmp(z->titulo, x->titulo) < 0) x = x->esq;
        else x = x->dir;
    }
    z->pai = y;
    if (!y) *raiz = z;
    else if (strcmp(z->titulo, y->titulo) < 0) y->esq = z;
    else y->dir = z;
    corrigir_insercao(raiz, z);
}

NoAlbum *buscar_album(NoAlbum *raiz, const char *titulo) {
    NoAlbum *atual = raiz;
    while (atual) {
        int cmp = strcmp(titulo, atual->titulo);
        if (cmp == 0) return atual;
        if (cmp < 0) atual = atual->esq;
        else atual = atual->dir;
    }
    return NULL;
}

void imprimir_albuns(NoAlbum *raiz, int nivel) {
    if (!raiz) return;
    imprimir_albuns(raiz->esq, nivel + 1);
    for (int i = 0; i < nivel; i++) printf("   ");
    printf("Album: %s (%d) - %s\\n", raiz->titulo, raiz->ano,
           raiz->cor == VERMELHO ? "Vermelho" : "Preto");
    imprimir_musicas(raiz->musicas);
    imprimir_albuns(raiz->dir, nivel + 1);
}

void liberar_albuns(NoAlbum *raiz) {
    if (!raiz) return;
    liberar_albuns(raiz->esq);
    liberar_albuns(raiz->dir);
    liberar_musicas(raiz->musicas);
    free(raiz);
}
