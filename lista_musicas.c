#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"

void inserir_musica_ordenada(Musica **inicio, const char *titulo, int minutos) {
    Musica *nova = (Musica*)malloc(sizeof(Musica));
    strncpy(nova->titulo, titulo, sizeof(nova->titulo)-1);
    nova->titulo[sizeof(nova->titulo)-1] = '\0';
    nova->minutos = minutos;
    nova->prox = NULL;

    if (*inicio == NULL || strcmp(titulo, (*inicio)->titulo) < 0) {
        nova->prox = *inicio;
        *inicio = nova;
        return;
    }

    Musica *atual = *inicio;
    while (atual->prox != NULL && strcmp(atual->prox->titulo, titulo) < 0) {
        atual = atual->prox;
    }
    nova->prox = atual->prox;
    atual->prox = nova;
}

bool remover_musica(Musica **inicio, const char *titulo) {
    if (*inicio == NULL) return false;
    Musica *atual = *inicio, *anterior = NULL;
    while (atual != NULL && strcmp(atual->titulo, titulo) != 0) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) return false;
    if (anterior == NULL) *inicio = atual->prox;
    else anterior->prox = atual->prox;
    free(atual);
    return true;
}

Musica *buscar_musica(Musica *inicio, const char *titulo) {
    Musica *atual = inicio;
    while (atual) {
        if (strcmp(atual->titulo, titulo) == 0) return atual;
        atual = atual->prox;
    }
    return NULL;
}

void imprimir_musicas(Musica *inicio) {
    Musica *atual = inicio;
    while (atual) {
        printf("    - %s (%d min)\\n", atual->titulo, atual->minutos);
        atual = atual->prox;
    }
}

void liberar_musicas(Musica *inicio) {
    Musica *atual = inicio;
    while (atual) {
        Musica *tmp = atual;
        atual = atual->prox;
        free(tmp);
    }
}
