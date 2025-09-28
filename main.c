#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "arvore_artistas.c"

void menu() {
    printf("\n======= BIBLIOTECA DE MUSICAS =======\n");
    printf("1 - Adicionar artista\n");
    printf("2 - Adicionar album a um artista\n");
    printf("3 - Adicionar musica a um album\n");
    printf("4 - Listar todos os artistas\n");
    printf("5 - Buscar artista\n");
    printf("6 - Buscar album de um artista\n");
    printf("0 - Sair\n");
    printf("Escolha: ");
}

int main() {
    NoArtista *artistas = NULL;
    int opcao;

    do {
        menu();
        scanf("%d", &opcao);
        getchar(); 

        if (opcao == 1) {
            char nome[128], estilo[64];
            printf("Nome do artista: ");
            fgets(nome, sizeof(nome), stdin);
            nome[strcspn(nome, "\n")] = '\0';
            printf("Estilo musical: ");
            fgets(estilo, sizeof(estilo), stdin);
            estilo[strcspn(estilo, "\n")] = '\0';

            NoArtista *novo = criar_artista(nome, estilo);
            inserir_artista(&artistas, novo);
            printf("Artista '%s' adicionado!\n", nome);

        } else if (opcao == 2) {
            char nome_artista[128], titulo_album[128];
            int ano;
            printf("Nome do artista: ");
            fgets(nome_artista, sizeof(nome_artista), stdin);
            nome_artista[strcspn(nome_artista, "\n")] = '\0';

            NoArtista *art = buscar_artista(artistas, nome_artista);
            if (!art) {
                printf("Artista não encontrado.\n");
                continue;
            }

            printf("Titulo do album: ");
            fgets(titulo_album, sizeof(titulo_album), stdin);
            titulo_album[strcspn(titulo_album, "\n")] = '\0';
            printf("Ano: ");
            scanf("%d", &ano);
            getchar();

            NoAlbum *novo = criar_album(titulo_album, ano);
            inserir_album(&(art->albuns), novo);
            art->qtd_albuns++;
            printf("Album '%s' adicionado ao artista '%s'!\n", titulo_album, nome_artista);

        } else if (opcao == 3) {
            char nome_artista[128], titulo_album[128], titulo_musica[128];
            int minutos;
            printf("Nome do artista: ");
            fgets(nome_artista, sizeof(nome_artista), stdin);
            nome_artista[strcspn(nome_artista, "\n")] = '\0';

            NoArtista *art = buscar_artista(artistas, nome_artista);
            if (!art) {
                printf("Artista não encontrado.\n");
                continue;
            }

            printf("Titulo do album: ");
            fgets(titulo_album, sizeof(titulo_album), stdin);
            titulo_album[strcspn(titulo_album, "\n")] = '\0';

            NoAlbum *alb = buscar_album(art->albuns, titulo_album);
            if (!alb) {
                printf("Album nao encontrado.\n");
                continue;
            }

            printf("Titulo da música: ");
            fgets(titulo_musica, sizeof(titulo_musica), stdin);
            titulo_musica[strcspn(titulo_musica, "\n")] = '\0';
            printf("Duração (minutos): ");
            scanf("%d", &minutos);
            getchar();

            inserir_musica_ordenada(&(alb->musicas), titulo_musica, minutos);
            alb->qtd_musicas++;
            printf("Música '%s' adicionada ao álbum '%s'!\n", titulo_musica, titulo_album);

        } else if (opcao == 4) {
            printf("\n--- Lista de artistas ---\n");
            imprimir_artistas(artistas, 0);

        } else if (opcao == 5) {
            char nome_artista[128];
            printf("Nome do artista: ");
            fgets(nome_artista, sizeof(nome_artista), stdin);
            nome_artista[strcspn(nome_artista, "\n")] = '\0';

            NoArtista *art = buscar_artista(artistas, nome_artista);
            if (art) {
                printf("Artista encontrado: %s (%s)\n", art->nome, art->estilo);
                imprimir_albuns(art->albuns, 1);
            } else {
                printf("Artista não encontrado.\n");
            }

        } else if (opcao == 6) {
            char nome_artista[128], titulo_album[128];
            printf("Nome do artista: ");
            fgets(nome_artista, sizeof(nome_artista), stdin);
            nome_artista[strcspn(nome_artista, "\n")] = '\0';

            NoArtista *art = buscar_artista(artistas, nome_artista);
            if (!art) {
                printf("Artista não encontrado.\n");
                continue;
            }

            printf("Titulo do album: ");
            fgets(titulo_album, sizeof(titulo_album), stdin);
            titulo_album[strcspn(titulo_album, "\n")] = '\0';

            NoAlbum *alb = buscar_album(art->albuns, titulo_album);
            if (alb) {
                printf("Álbum encontrado: %s (%d)\n", alb->titulo, alb->ano);
                imprimir_musicas(alb->musicas);
            } else {
                printf("Album nao encontrado.\n");
            }
        }

    } while (opcao != 0);

    liberar_artistas(artistas);
    printf("Encerrando programa...\n");
    return 0;
}