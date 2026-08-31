#ifndef QUIZ_H
#define QUIZ_H

/* Telas principais */
void telaInicial(void);
int menuTemas(void);

/* Funcao generica para executar uma pergunta */
int fazerPergunta(
    int numero,
    char pergunta[],
    char alternativaA[],
    char alternativaB[],
    char alternativaC[],
    char alternativaD[],
    char respostaCorreta
);

/* Resultado */
void mostrarResultado(int acertos, int erros, char tema[]);

/* Temas */
void iniciarQuizC(void);
void iniciarQuizBleach(void);

/* Perguntas de Programacao em C */
int perguntaC1(void);
int perguntaC2(void);
int perguntaC3(void);
int perguntaC4(void);
int perguntaC5(void);
int perguntaC6(void);
int perguntaC7(void);
int perguntaC8(void);
int perguntaC9(void);
int perguntaC10(void);

#endif