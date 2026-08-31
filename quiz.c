#include <stdio.h>
#include <string.h>
#include <windows.h>

#include <conio.c>

#include "quiz.h"


/*Centraliza um texto considerando uma tela de 80 caracteres.*/
void centralizarTexto(char texto[], int linha)
{
    int tamanho;
    int coluna;

    tamanho = strlen(texto);

    coluna = (80 - tamanho) / 2;

    if (coluna < 1)
    {
        coluna = 1;
    }

    gotoxy(coluna, linha);

    printf("%s", texto);
}


/*Exibe a animacao de carregamento.*/
void loading(void)
{
    int i;
    int j;

    textcolor(WHITE);

    centralizarTexto("Carregando...", 14);

    for (i = 0; i <= 20; i++)
    {
        gotoxy(27, 16);

        printf("[");

        for (j = 0; j < 20; j++)
        {
            if (j < i)
            {
                printf("#");
            }
            else
            {
                printf(" ");
            }
        }

        printf("] %3d%%", i * 5);

        Sleep(80);
    }
}


/*Tela inicial do programa.*/
void telaInicial(void)
{
    textbackground(BLACK);
    textcolor(WHITE);

    clrscr();

    textcolor(LIGHTCYAN);

    centralizarTexto("========================================", 7);
    centralizarTexto("                QUIZ PLP                ", 8);
    centralizarTexto("========================================", 9);
    textcolor(WHITE);
    centralizarTexto("Teste seus conhecimentos!", 11);
    loading();
    textcolor(LIGHTGREEN);
    centralizarTexto("Carregamento concluido!", 19);
    textcolor(WHITE);
    centralizarTexto(
        "Pressione qualquer tecla para continuar...",
        22
    );

    getch();
}


/*Menu de escolha dos temas.*/
int menuTemas(void)
{
    char opcao;
    do
    {
        textbackground(BLACK);
        textcolor(WHITE);
        clrscr();
        textcolor(LIGHTCYAN);
        centralizarTexto("========================================", 6);
        centralizarTexto("             ESCOLHA UM TEMA            ", 7);
        centralizarTexto("========================================", 8);
        textcolor(WHITE);
        centralizarTexto("[1] Programacao em C", 11);
        centralizarTexto("[2] Bleach", 13);
        textcolor(LIGHTRED);
        centralizarTexto("[0] Sair", 15);
        textcolor(WHITE);
        centralizarTexto("Escolha uma opcao:", 18);
        opcao = getch();
        if (opcao == '1')
        {
            return 1;
        }
        if (opcao == '2')
        {
            return 2;
        }
        if (opcao == '0')
        {
            return 0;
        }
    } while (1);
}
/*Faz a tela piscar tres vezes quando o usuario acerta ou erra.*/
void efeitoResposta(int acertou, int tempoEsgotado)
{
    int i;
    for (i = 0; i < 3; i++)
    {
        if (acertou == 1)
        {
            textbackground(GREEN);
        }
        else
        {
            textbackground(RED);
        }
        textcolor(WHITE);
        clrscr();
        if (acertou == 1)
        {
            centralizarTexto("RESPOSTA CORRETA!", 12);
        }
        else
        {
            if (tempoEsgotado == 1)
            {
                centralizarTexto("TEMPO ESGOTADO!", 11);
                centralizarTexto("RESPOSTA INCORRETA!", 13);
            }
            else
            {
                centralizarTexto("RESPOSTA INCORRETA!", 12);
            }
        }
        Sleep(300);
        textbackground(BLACK);
        textcolor(WHITE);
        clrscr();
        Sleep(180);
    }
    textbackground(BLACK);
    textcolor(WHITE);
    clrscr();
}


/*
    Funcao responsavel por mostrar qualquer pergunta.
    Ela recebe: numero da pergunta, texto da pergunta, quatro alternativas, letra da resposta correta
    Retorna:
    1 = acertou
    0 = errou
*/
int fazerPergunta(
    int numero,
    char pergunta[],
    char alternativaA[],
    char alternativaB[],
    char alternativaC[],
    char alternativaD[],
    char respostaCorreta
)
{
    char resposta;
    char titulo[30];

    DWORD inicio;
    DWORD agora;

    int segundosPassados;
    int tempoRestante;
    int ultimoTempo;
    int tempoEsgotado;

    resposta = '\0';
    tempoEsgotado = 0;
    ultimoTempo = -1;

/*Remove teclas que possam ter sido pressionadas antes da pergunta aparecer.*/
    while (kbhit())
    {
        getch();
    }
    textbackground(BLACK);
    textcolor(WHITE);
    clrscr();
    sprintf(titulo, "PERGUNTA %d/10", numero);
    textcolor(LIGHTCYAN);
    centralizarTexto("========================================", 3);
    centralizarTexto(titulo, 4);
    centralizarTexto("========================================", 5);
    textcolor(WHITE);
    centralizarTexto(pergunta, 8);
    textcolor(YELLOW);
    centralizarTexto(alternativaA, 11);
    centralizarTexto(alternativaB, 13);
    centralizarTexto(alternativaC, 15);
    centralizarTexto(alternativaD, 17);
    textcolor(WHITE);
    centralizarTexto("Pressione A, B, C ou D", 21);
    inicio = GetTickCount();
    while (1)
    {
        agora = GetTickCount();
        segundosPassados = (agora - inicio) / 1000;
        tempoRestante = 30 - segundosPassados;
        if (tempoRestante < 0)
        {
            tempoRestante = 0;
        }
/*Atualiza o relogio somente quando o numero de segundos mudar.*/
        if (tempoRestante != ultimoTempo) 
        {
            gotoxy(34, 23);

            textcolor(LIGHTCYAN);

            printf("Tempo: %02d segundos   ", tempoRestante);

            textcolor(WHITE);

            ultimoTempo = tempoRestante;
        }

        /*Verifica se o usuario pressionou alguma tecla.*/
        if (kbhit())
        {
            resposta = getch();

/*Converte letras minusculas para maiusculas.*/
            if (resposta >= 'a' && resposta <= 'd')
            {
                resposta = resposta - 32;
            }

            /*
                Somente A, B, C ou D encerram
                a pergunta.
            */
            if (
                resposta == 'A' ||
                resposta == 'B' ||
                resposta == 'C' ||
                resposta == 'D'
            )
            {
                break;
            }
        }

/*Se chegar em zero, a pergunta e considerada incorreta.*/
        if (tempoRestante <= 0)
        {
            tempoEsgotado = 1;

            break;
        }

        Sleep(20);
    }

    /*
        Verifica a resposta.
    */
    if (
        tempoEsgotado == 0 &&
        resposta == respostaCorreta
    )
    {
        efeitoResposta(1, 0);

        return 1;
    }

    efeitoResposta(0, tempoEsgotado);

    return 0;
}


/*Exibe o resultado depois das 10 perguntas.*/
void mostrarResultado(int acertos, int erros, char tema[])
{
    char texto[50];

    textbackground(BLACK);
    textcolor(WHITE);

    clrscr();

    textcolor(LIGHTCYAN);

    centralizarTexto("========================================", 5);
    centralizarTexto("            RESULTADO FINAL             ", 6);
    centralizarTexto("========================================", 7);

    textcolor(WHITE);

    sprintf(texto, "Tema: %s", tema);
    centralizarTexto(texto, 10);

    textcolor(LIGHTGREEN);

    sprintf(texto, "Acertos: %d", acertos);
    centralizarTexto(texto, 13);

    textcolor(LIGHTRED);

    sprintf(texto, "Erros: %d", erros);
    centralizarTexto(texto, 15);

    textcolor(WHITE);

    sprintf(texto, "Pontuacao: %d/10", acertos);
    centralizarTexto(texto, 18);

    centralizarTexto(
        "Pressione qualquer tecla para voltar ao menu...",
        22
    );

    getch();
}