#include "jogo.h"
#include "raylib.h"

int esperarTecla(Jogo *j, int telaFinal, int resultado)
{
    int tecla;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        if (telaFinal)
        {
            mostrarFimDeJogo(j, resultado);
        }
        else
        {
            desenharJogo(j);
        }
        EndDrawing();
        tecla = GetKeyPressed();
        if (tecla != 0)
        {
            return tecla;
        }
    }
    return KEY_Q;
}

void moverJogador(int *linha, int *coluna, int comando)
{
    switch (comando)
    {
    case KEY_UP:
    case KEY_W:
        (*linha)--;
        break;
    case KEY_DOWN:
    case KEY_S:
        (*linha)++;
        break;
    case KEY_LEFT:
    case KEY_A:
        (*coluna)--;
        break;
    case KEY_RIGHT:
    case KEY_D:
        (*coluna)++;
        break;
    default:
        break;
    }
}
