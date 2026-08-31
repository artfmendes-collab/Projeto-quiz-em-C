#include <stdio.h>
#include <conio.h>

#include "quiz.h"
/*
    =========================================================
               TEMA 1 - PROGRAMACAO EM C
    =========================================================
*/
/*Pergunta 1
Tema: funcao principal da linguagem C.*/
int perguntaC1(void)
{
    return fazerPergunta(
        1,
        "Qual e a funcao principal de um programa em C?",
        "[A] printf()",
        "[B] scanf()",
        "[C] main()",
        "[D] return()",
        'C'
    );
}


/*Pergunta 2
Tema: modularizacao.*/
int perguntaC2(void)
{
    return fazerPergunta(
        2,
        "Qual e uma das principais vantagens da modularizacao?",
        "[A] Aumentar a repeticao de codigo",
        "[B] Dividir um problema em partes menores",
        "[C] Eliminar todas as variaveis",
        "[D] Fazer o programa funcionar sem main()",
        'B'
    );
}


/*Pergunta 3
Tema: prototipo de funcao.*/
int perguntaC3(void)
{
    return fazerPergunta(
        3,
        "O que representa: int soma(int a, int b);",
        "[A] Um prototipo de funcao",
        "[B] Uma variavel global",
        "[C] Uma estrutura",
        "[D] Um comando de repeticao",
        'A'
    );
}


/*Pergunta 4
Tema: funcao do tipo void.*/
int perguntaC4(void)
{
    return fazerPergunta(
        4,
        "O que significa declarar uma funcao com tipo void?",
        "[A] Ela retorna obrigatoriamente um inteiro",
        "[B] Ela recebe somente caracteres",
        "[C] Ela nao pode executar comandos",
        "[D] Ela nao devolve valor para quem a chamou",
        'D'
    );
}


/*Pergunta 5
Tema: escopo de variaveis.*/
int perguntaC5(void)
{
    return fazerPergunta(
        5,
        "Uma variavel declarada dentro de uma funcao e chamada de:",
        "[A] Variavel global",
        "[B] Variavel local",
        "[C] Estrutura",
        "[D] Ponteiro global",
        'B'
    );
}


/*Pergunta 6
Tema: passagem de parametro por valor.*/
int perguntaC6(void)
{
    return fazerPergunta(
        6,
        "x = 5 e passado por valor. A funcao soma 1. Quanto vale x depois?",
        "[A] 4",
        "[B] 6",
        "[C] 5",
        "[D] 10",
        'C'
    );
}


/*Pergunta 7
Tema: passagem por referencia.*/
int perguntaC7(void)
{
    return fazerPergunta(
        7,
        "Qual operador e usado em uma chamada como soma_mais_um(&x)?",
        "[A] &",
        "[B] %",
        "[C] #",
        "[D] @",
        'A'
    );
}


/*Pergunta 8
Tema: arrays como parametros.*/
int perguntaC8(void)
{
    return fazerPergunta(
        8,
        "Ao passar um array para uma funcao, o que e passado?",
        "[A] Apenas o ultimo elemento",
        "[B] Uma copia de todos os elementos",
        "[C] Apenas o tamanho do array",
        "[D] O endereco do primeiro elemento do array",
        'D'
    );
}


/*Pergunta 9
Tema: estruturas em C.*/
int perguntaC9(void)
{
    return fazerPergunta(
        9,
        "Para que uma struct e utilizada em C?",
        "[A] Para armazenar somente numeros inteiros",
        "[B] Para substituir todas as funcoes",
        "[C] Para agrupar dados relacionados de tipos diferentes",
        "[D] Para criar somente vetores de caracteres",
        'C'
    );
}


/*Pergunta 10 
Tema: acesso aos campos de uma struct.*/
int perguntaC10(void)
{
    return fazerPergunta(
        10,
        "Como acessar corretamente o campo idade da variavel pessoa?",
        "[A] pessoa->idade",
        "[B] pessoa.idade",
        "[C] pessoa:idade",
        "[D] pessoa[idade]",
        'B'
    );
}


/*Executa as dez perguntas de Programacao em C e controla a quantidade de acertos e erros.*/
void iniciarQuizC(void)
{
    int acertos;
    int erros;
    acertos = 0;
    acertos += perguntaC1();
    acertos += perguntaC2();
    acertos += perguntaC3();
    acertos += perguntaC4();
    acertos += perguntaC5();
    acertos += perguntaC6();
    acertos += perguntaC7();
    acertos += perguntaC8();
    acertos += perguntaC9();
    acertos += perguntaC10();
    erros = 10 - acertos;

    mostrarResultado(
        acertos,
        erros,
        "Programacao em C"
    );
}


/*Tema Bleach sera desenvolvido depois.*/
void iniciarQuizBleach(void)
{
    clrscr();

    textbackground(BLACK);
    textcolor(LIGHTMAGENTA);

    gotoxy(33, 9);
    printf("QUIZ BLEACH");

    textcolor(WHITE);

    gotoxy(22, 13);
    printf("As perguntas deste tema serao adicionadas depois.");

    gotoxy(22, 17);
    printf("Pressione qualquer tecla para voltar ao menu.");

    getch();
}