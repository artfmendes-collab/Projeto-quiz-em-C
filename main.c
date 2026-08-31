/*
    ==========================================================
                    PROJETO QUIZ - PLP
    ==========================================================

    Aluno: Arthur Ferreira Mendes
    Professor: Sergio Roberto Costa Vieira

    Temas:
    1 - Programacao em C
    2 - Bleach
    ==========================================================
*/

#include <stdio.h>
#include "quiz.h"

int main(void)
{
    int opcao;
    /* Mostra a tela inicial e o loading */
    telaInicial();
    do
    {
        /* Recebe a escolha do usuario */
        opcao = menuTemas();
        switch (opcao)
        {
            case 1:
                iniciarQuizC();
                break;

            case 2:
                iniciarQuizBleach();
                break;

            case 0:
                break;

            default:
                break;
        }

    } while (opcao != 0);

    return 0;
}