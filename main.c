#include "raylib.h"
#include "jogo.h"

int main(void)
{
    Jogo jogo;
if (!carregarMapaArquivo(&jogo, "mapa1.txt")) {
    return 1;
}
 
    const int larguraTela = 639;
    const int alturaTela = 351;

    InitWindow(larguraTela, alturaTela, "Expedicao na Ilha dos Algoritmos");
    SetTargetFPS(60);

    char sobJogador = '.'; /* o que existe embaixo do jogador (mantem a saida no mapa) */
    int resultado = EM_ANDAMENTO;

    while (!WindowShouldClose())
    {
        int tecla = GetKeyPressed();
        if (tecla != 0 && movimentoValido(&jogo, tecla))
        {
            jogo.mapa[jogo.linhaJ][jogo.colunaJ] = sobJogador;
            moverJogador(&jogo.linhaJ, &jogo.colunaJ, tecla);
            processarCasa(&jogo);

            int naSaida = chegouNaSaida(&jogo);
            sobJogador = naSaida ? 'S' : '.';

            jogo.mapa[jogo.linhaJ][jogo.colunaJ] = 'P';
            jogo.energia--;
            jogo.movimentos++;

            if (naSaida && jogo.cristais >= jogo.minimoCristais)
                resultado = VITORIA;
            else if (jogo.energia <= 0)
                resultado = DERROTA;
        }

        if (resultado != EM_ANDAMENTO)
        {
            int resposta = esperarTecla(&jogo, 1, resultado);
            if (resposta == KEY_R)
            {
                carregarMapaArquivo(&jogo, "mapa1.txt");
                sobJogador = '.';
                resultado = EM_ANDAMENTO;
                continue;
            }
            break;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        desenharJogo(&jogo);

        DrawText(TextFormat("Energia: %d", jogo.energia), 10, 320, 20, BLACK);
        DrawText(TextFormat("Cristais: %d", jogo.cristais), 180, 320, 20, BLACK);
        DrawText(jogo.mensagem, 340, 320, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
