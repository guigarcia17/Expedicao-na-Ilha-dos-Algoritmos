#include<stdio.h>
#include "raylib.h"
#include "jogo.h"
#include <string.h>

int carregarMapaArquivo(Jogo *j, const char *nome) {
    FILE *f = fopen("mapa1.txt", "r");
    if (f == NULL) {
        printf("Nao abriu o arquivo: %s\n", nome);
        return 0;
    }

    /* Primeira linha: linhas, colunas, energia, minimoCristais */
    if (fscanf(f, "%d %d %d %d", &j->linhas, &j->colunas,
               &j->energia, &j->minimoCristais) != 4) {
        printf("Cabecalho invalido\n");
        fclose(f);
        return 0;
    }

    if (j->linhas > MAX_LINHAS || j->colunas > MAX_COLUNAS) {
        printf("Mapa maior que o permitido\n");
        fclose(f);
        return 0;
    }

    j->cristais = 0;
    j->turnos = 0;
    j->mensagem[0] = '\0';

    char linha[MAX_COLUNAS + 1];
    int achouP = 0;

    for (int i = 0; i < j->linhas; i++) {
        if (fscanf(f, "%40s", linha) != 1 || (int)strlen(linha) != j->colunas) {
            printf("Linha %d do mapa invalida\n", i);
            fclose(f);
            return 0;
        }
        for (int k = 0; k < j->colunas; k++) {
            j->mapa[i][k] = linha[k];
            if (linha[k] == 'P') {
                j->linhaJ = i;
                j->colunaJ = k;
                achouP = 1;
            }
        }
    }

    fclose(f);

    if (!achouP) {
        printf("Mapa sem posicao inicial 'P'\n");
        return 0;
    }
    return 1;
}

void desenharJogo(Jogo *j){
    for (int i = 0; i < j->linhas; i++)
    {
        for (int k = 0; k < j->colunas; k++)
        {
            int posX = k * TAM_TAMANHO_BLOCO;
            int posY = i * TAM_TAMANHO_BLOCO;

            DrawRectangle(posX, posY, TAM_TAMANHO_BLOCO - 1, TAM_TAMANHO_BLOCO - 1, LIGHTGRAY);
            char elemento = j->mapa[i][k];

            switch (elemento)
            {
            case 'P': // Jogador
                DrawCircle(posX + 20, posY + 20, 10, YELLOW);
                break;
            case '#': // Parede
                DrawRectangle(posX, posY, TAM_TAMANHO_BLOCO, TAM_TAMANHO_BLOCO, BLACK);
                break;
            case 'C': // Cristal
                DrawTriangle((Vector2){posX + 20, posY + 5},
                             (Vector2){posX + 5, posY + 35},
                             (Vector2){posX + 35, posY + 35}, GOLD);
                break;
            case 'A': // Armadilha (-Energia)
                DrawCircle(posX + 20, posY + 20, 15, BLACK);
                break;
            case 'E': // Eventos (Definir com o Arthur)
                DrawRectangle(posX + 5, posY + 5, TAM_TAMANHO_BLOCO - 10, TAM_TAMANHO_BLOCO - 10, BLUE);
                break;
            case 'S': // Saída
                DrawRectangle(posX + 5, posY + 5, TAM_TAMANHO_BLOCO - 10, TAM_TAMANHO_BLOCO - 10, BLACK);
                break;
            case 'R': // recuperação (+energia)
                DrawRectangle(posX + 5, posY + 5, TAM_TAMANHO_BLOCO - 10, TAM_TAMANHO_BLOCO - 10, BLUE);
                break;
            default:
                break;
            }
        }
    }
}

int movimentoValido(Jogo *j, int comando){
    int novaLinha = j->linhaJ;
    int novaColuna = j->colunaJ;

    moverJogador(&novaLinha, &novaColuna, comando);

    if (novaLinha == j->linhaJ && novaColuna == j->colunaJ)
        return 0; /* tecla que nao e de movimento */
    if (novaLinha < 0 || novaLinha >= j->linhas ||
        novaColuna < 0 || novaColuna >= j->colunas)
        return 0; /* fora do mapa */
    if (j->mapa[novaLinha][novaColuna] == '#')
        return 0; /* parede */

    return 1;
   
}