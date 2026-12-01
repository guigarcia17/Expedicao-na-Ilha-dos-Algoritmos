#include "jogo.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>

int mostrarFimDeJogo(Jogo *j, int resultado)
{
    const char *titulo;
    Color cor;

    if (resultado == VITORIA)
    {
        titulo = "VITORIA!";
        cor = DARKGREEN;
    }
    else
    {
        titulo = "DERROTA - sem energia";
        cor = MAROON;
    }

    ClearBackground(RAYWHITE);
    DrawText(titulo, 40, 60, 40, cor);
    DrawText(TextFormat("Cristais: %d / %d", j->cristais, j->minimoCristais), 40, 140, 20, BLACK);
    DrawText(TextFormat("Movimentos: %d", j->movimentos), 40, 170, 20, BLACK);
    DrawText(TextFormat("Energia restante: %d", j->energia), 40, 200, 20, BLACK);
    DrawText("R = jogar de novo   |   outra tecla = sair", 40, 280, 20, DARKGRAY);
    return resultado;
}

/* deve ser chamada ANTES de marcar a nova posicao com 'P' */
int chegouNaSaida(Jogo *j)
{
    return j->mapa[j->linhaJ][j->colunaJ] == 'S';
}

void processarCasa(Jogo *j)
{
    char posicaoNova = j->mapa[j->linhaJ][j->colunaJ];

    switch (posicaoNova)
    {
    case 'C':
        j->cristais++;
        strncpy(j->mensagem, "Cristal coletado!", TAM_MSG - 1);
        break;
    case 'R':
        j->energia += BONUS_RECUPERACAO;
        strncpy(j->mensagem, "Energia recuperada!", TAM_MSG - 1);
        break;
    case 'A':
        j->energia -= DANO_ARMADILHA;
        strncpy(j->mensagem, "Jogador afetado pelo dano", TAM_MSG - 1);
        break;
    case 'E':
        strncpy(j->mensagem, "Evento da dupla", TAM_MSG - 1);
        break;
    case 'S':
        if (j->cristais < j->minimoCristais)
            snprintf(j->mensagem, TAM_MSG, "Faltam %d cristais!", j->minimoCristais - j->cristais);
        else
            j->mensagem[0] = '\0';
        break;
    default:
        j->mensagem[0] = '\0';
        break;
    }
    j->mensagem[TAM_MSG - 1] = '\0';
}