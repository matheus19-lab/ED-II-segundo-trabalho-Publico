#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdbool.h>

typedef struct Musica {
    char titulo[128];
    int minutos;
    struct Musica *prox;
} Musica;

typedef enum { VERMELHO, PRETO } Cor;

typedef struct NoAlbum {
    char titulo[128];
    int ano;
    int qtd_musicas;
    Musica *musicas; 
    Cor cor;
    struct NoAlbum *esq, *dir, *pai;
} NoAlbum;

typedef struct NoArtista {
    char nome[128];
    char estilo[64];
    int qtd_albuns;
    NoAlbum *albuns; 
    Cor cor;
    struct NoArtista *esq, *dir, *pai;
} NoArtista;

#endif 
