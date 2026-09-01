# Projeto Quiz em C

Projeto desenvolvido para a disciplina **Paradigmas de Linguagens de Programação (PLP)**, utilizando a linguagem **C**.

O programa implementa um quiz com interface em modo texto, seleção de temas, perguntas com quatro alternativas, temporizador de 30 segundos, feedback visual para acertos e erros e exibição da pontuação final.

## Objetivo do projeto

O objetivo é aplicar conceitos estudados em C, principalmente:

- modularização;
- funções e sub-rotinas;
- funções com e sem parâmetros;
- retorno de funções;
- uso de arquivos `.c` e `.h`;
- estruturas condicionais e de repetição;
- manipulação de caracteres;
- controle de tempo;
- utilização da biblioteca `conio`.

O quiz possui dois temas:

1. **Programação em C**
2. **Bleach**

Atualmente, o tema de Programação em C possui as 10 perguntas implementadas. O tema de Bleach será adicionado posteriormente.

---

## Estrutura do projeto

```text
Projeto-quiz-em-C/
│
├── main.c
├── quiz.c
├── perguntas.c
├── quiz.h
└── README.md
```

### `main.c`

É o ponto de entrada do programa.

A função `main()` possui pouca lógica propositalmente, pois a maior parte do programa foi dividida em sub-rotinas.

O fluxo principal é:

```text
main()
  |
  +--> telaInicial()
  |
  +--> menuTemas()
          |
          +--> iniciarQuizC()
          |
          +--> iniciarQuizBleach()
```

O menu fica dentro de um `do...while`, permitindo que o usuário volte ao menu após finalizar um quiz. O programa termina apenas quando a opção `0` é escolhida.

---

## Arquivo `quiz.h`

O arquivo `quiz.h` contém os **protótipos das funções** utilizadas pelos diferentes arquivos do projeto.

Exemplo:

```c
void telaInicial(void);
int menuTemas(void);
void iniciarQuizC(void);
```

Isso permite que uma função implementada em um arquivo, como `quiz.c`, seja utilizada em outro arquivo, como `main.c`.

Também são declaradas separadamente as 10 sub-rotinas das perguntas:

```c
int perguntaC1(void);
int perguntaC2(void);
...
int perguntaC10(void);
```

Cada pergunta é, portanto, uma sub-rotina própria.

---

# Interface do programa

A maior parte da interface está implementada no arquivo `quiz.c`.

Ele contém as funções responsáveis por:

- centralização dos textos;
- tela inicial;
- animação de loading;
- menu dos temas;
- temporizador;
- leitura das alternativas;
- efeito de acerto e erro;
- resultado final.

---

## Centralização dos textos

Para manter perguntas e informações centralizadas, foi criada a função:

```c
void centralizarTexto(char texto[], int linha)
```

A lógica considera uma largura de terminal de aproximadamente **80 caracteres**.

Primeiro é obtido o tamanho do texto:

```c
tamanho = strlen(texto);
```

Depois é calculada a coluna inicial:

```c
coluna = (80 - tamanho) / 2;
```

Por exemplo, se um texto possui 20 caracteres:

```text
(80 - 20) / 2 = 30
```

Então ele começa aproximadamente na coluna 30.

A função `gotoxy()` da biblioteca `conio` é utilizada para posicionar o cursor:

```c
gotoxy(coluna, linha);
printf("%s", texto);
```

Dessa maneira, a mesma função pode ser reutilizada em praticamente todas as telas do programa.

---

# Animação de Loading

A animação de carregamento é criada pela função:

```c
void loading(void)
```

A barra possui **20 posições** e é preenchida gradualmente.

A lógica utiliza dois laços `for`.

O primeiro controla o progresso:

```c
for (i = 0; i <= 20; i++)
```

O segundo desenha cada uma das 20 posições da barra:

```c
for (j = 0; j < 20; j++)
```

Para cada posição é verificado:

```c
if (j < i)
{
    printf("#");
}
else
{
    printf(" ");
}
```

Ou seja, conforme `i` aumenta, mais caracteres `#` são impressos.

Exemplo da evolução:

```text
[                    ]   0%
[#####               ]  25%
[##########          ]  50%
[###############     ]  75%
[####################] 100%
```

A porcentagem é calculada com:

```c
i * 5
```

Como existem 20 etapas:

```text
20 x 5 = 100%
```

Para que o preenchimento seja visível como animação, é usado:

```c
Sleep(80);
```

`Sleep()` pertence à biblioteca `windows.h` e pausa a execução durante alguns milissegundos antes de desenhar a próxima etapa.

---

# Tela inicial

A função:

```c
void telaInicial(void)
```

prepara a primeira tela do programa.

Ela utiliza recursos da `conio`, como:

```c
textbackground(BLACK);
textcolor(LIGHTCYAN);
clrscr();
```

Depois mostra o título, chama a função `loading()` e espera uma tecla com:

```c
getch();
```

O uso de `getch()` permite continuar sem que seja necessário pressionar Enter.

---

# Menu de temas

O menu é controlado por:

```c
int menuTemas(void)
```

Ele apresenta as opções:

```text
[1] Programacao em C
[2] Bleach
[0] Sair
```

A leitura é feita por:

```c
opcao = getch();
```

A função retorna um número para a `main()`:

```c
if (opcao == '1')
    return 1;

if (opcao == '2')
    return 2;

if (opcao == '0')
    return 0;
```

Assim, a `main()` apenas utiliza um `switch` para decidir qual tema será executado.

---

# Como as perguntas foram organizadas

Cada pergunta possui sua própria função no arquivo `perguntas.c`.

Exemplo:

```c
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
```

Isso permite cumprir a ideia de cada pergunta ser uma sub-rotina separada, mas sem repetir toda a lógica da interface e do temporizador em cada uma.

Cada pergunta apenas informa:

- número da pergunta;
- enunciado;
- alternativa A;
- alternativa B;
- alternativa C;
- alternativa D;
- resposta correta.

Toda a lógica comum fica concentrada em `fazerPergunta()`.

---

# Função genérica das perguntas

A função principal usada pelas perguntas é:

```c
int fazerPergunta(
    int numero,
    char pergunta[],
    char alternativaA[],
    char alternativaB[],
    char alternativaC[],
    char alternativaD[],
    char respostaCorreta
)
```

Ela é uma sub-rotina **com parâmetros**.

Já funções como:

```c
int perguntaC1(void)
```

são sub-rotinas **sem parâmetros**.

Dessa forma, o projeto utiliza os dois tipos.

A função `fazerPergunta()` é responsável por:

1. limpar a tela;
2. exibir número e texto da pergunta;
3. mostrar as quatro alternativas;
4. iniciar o cronômetro;
5. verificar o teclado;
6. validar A, B, C ou D;
7. verificar a resposta;
8. executar o efeito visual;
9. retornar `1` para acerto ou `0` para erro.

---

# Temporizador de 30 segundos

O controle do tempo utiliza:

```c
GetTickCount();
```

Essa função de `windows.h` retorna o tempo de execução do sistema em milissegundos.

Quando a pergunta começa:

```c
inicio = GetTickCount();
```

Durante a pergunta, o programa consulta novamente:

```c
agora = GetTickCount();
```

A diferença indica quanto tempo passou:

```c
segundosPassados = (agora - inicio) / 1000;
```

O tempo restante é então calculado:

```c
tempoRestante = 30 - segundosPassados;
```

Assim o contador funciona aproximadamente como:

```text
30
29
28
27
...
01
00
```

Quando chega a zero:

```c
if (tempoRestante <= 0)
{
    tempoEsgotado = 1;
    break;
}
```

A pergunta é encerrada e contabilizada como incorreta.

---

# Leitura da resposta sem pressionar Enter

O programa utiliza duas funções importantes da `conio`:

```c
kbhit();
getch();
```

`kbhit()` verifica se existe alguma tecla esperando para ser lida.

Isso é importante porque o programa não pode simplesmente parar esperando uma entrada, pois o relógio precisa continuar contando.

A lógica é:

```c
if (kbhit())
{
    resposta = getch();
}
```

Ou seja:

```text
Enquanto nenhuma tecla for pressionada
        |
        +--> atualiza o relógio
        |
        +--> verifica novamente o teclado
```

Quando uma tecla é detectada, `getch()` lê o caractere sem exigir Enter.

Somente as letras A, B, C ou D são aceitas.

---

## Conversão de minúscula para maiúscula

O usuário também pode responder usando `a`, `b`, `c` ou `d`.

O código verifica:

```c
if (resposta >= 'a' && resposta <= 'd')
{
    resposta = resposta - 32;
}
```

Na tabela ASCII, as letras minúsculas ficam 32 posições depois das letras maiúsculas.

Por isso:

```text
'a' - 32 = 'A'
'b' - 32 = 'B'
```

Depois disso, o programa compara apenas letras maiúsculas.

---

# Lógica de acerto e erro

A função `fazerPergunta()` retorna um inteiro.

Se o usuário respondeu corretamente:

```c
return 1;
```

Caso contrário:

```c
return 0;
```

A verificação é feita por:

```c
if (tempoEsgotado == 0 && resposta == respostaCorreta)
```

Portanto, para ganhar o ponto, duas condições precisam ser verdadeiras:

```text
O tempo NAO pode ter acabado
            E
A resposta deve ser a correta
```

---

# Efeito de tela piscando

O feedback visual é controlado pela função:

```c
void efeitoResposta(int acertou, int tempoEsgotado)
```

Ela recebe dois parâmetros:

- `acertou`: indica se a resposta foi correta;
- `tempoEsgotado`: indica se o usuário deixou o tempo acabar.

O efeito precisa ocorrer três vezes, portanto foi utilizado:

```c
for (i = 0; i < 3; i++)
```

Se o usuário acertou:

```c
textbackground(GREEN);
```

Se errou:

```c
textbackground(RED);
```

A tela é limpa com a nova cor:

```c
clrscr();
```

Depois o programa espera:

```c
Sleep(300);
```

Em seguida volta para o fundo preto:

```c
textbackground(BLACK);
clrscr();
Sleep(180);
```

Esse processo se repete três vezes:

```text
ACERTO:
VERDE -> PRETO -> VERDE -> PRETO -> VERDE -> PRETO

ERRO:
VERMELHO -> PRETO -> VERMELHO -> PRETO -> VERMELHO -> PRETO
```

É essa alternância rápida entre a cor e o preto que produz visualmente o efeito de tela piscando.

Quando o tempo acaba, a mesma tela vermelha mostra:

```text
TEMPO ESGOTADO!
RESPOSTA INCORRETA!
```

---

# Contagem dos acertos

No arquivo `perguntas.c`, cada pergunta retorna `1` ou `0`.

Isso permite contar os acertos diretamente:

```c
acertos = 0;

acertos += perguntaC1();
acertos += perguntaC2();
acertos += perguntaC3();
...
acertos += perguntaC10();
```

Exemplo:

```text
Pergunta 1 -> 1
Pergunta 2 -> 0
Pergunta 3 -> 1
Pergunta 4 -> 1
```

O valor acumulado seria:

```text
1 + 0 + 1 + 1 = 3 acertos
```

Como sempre existem 10 perguntas, a quantidade de erros pode ser calculada sem outro conjunto de `if`:

```c
erros = 10 - acertos;
```

Isso reduz repetição de código.

---

# Resultado final

Depois das dez perguntas é chamada:

```c
mostrarResultado(acertos, erros, "Programacao em C");
```

A função mostra:

- tema escolhido;
- quantidade de acertos;
- quantidade de erros;
- pontuação de 0 a 10.

Após pressionar uma tecla, o usuário retorna ao menu principal.

---

# Bibliotecas utilizadas

## `stdio.h`

Utilizada principalmente para:

```c
printf();
sprintf();
```

## `string.h`

Utilizada em:

```c
strlen();
```

para descobrir o tamanho dos textos antes de centralizá-los.

## `windows.h`

Utilizada para:

```c
Sleep();
GetTickCount();
```

responsáveis pelas pausas das animações e pelo temporizador.

## `conio`

A versão da biblioteca `conio` fornecida para o projeto é utilizada para recursos de terminal como:

```c
clrscr();
gotoxy();
textcolor();
textbackground();
getch();
kbhit();
```

Ela é responsável por grande parte da interface visual e da leitura instantânea do teclado.

---

# Fluxo completo do programa

```text
                INICIO
                  |
                  v
            telaInicial()
                  |
                  v
               Loading
                  |
                  v
              Menu Temas
             /     |      \
            /      |       \
           v       v        v
          C      Bleach    Sair
          |
          v
     Pergunta 1
          |
          v
     Temporizador
          |
       +--+--+
       |     |
       v     v
    Acerto  Erro
    verde   vermelho
       |     |
       +--+--+
          |
          v
     Proxima pergunta
          |
         ...
          |
          v
     Pergunta 10
          |
          v
    Resultado final
          |
          v
        Menu
```

---

# Compilação

O projeto foi desenvolvido para Windows utilizando GCC/MinGW.

Na pasta do projeto, os arquivos podem ser compilados com:

```powershell
gcc main.c quiz.c perguntas.c -o output\quiz.exe
```

E executados com:

```powershell
.\output\quiz.exe
```

A biblioteca `conio` utilizada no projeto precisa estar corretamente configurada no ambiente MinGW.

---

# Conteúdo atual das perguntas de C

As perguntas abordam assuntos vistos em Linguagem C, entre eles:

- função `main()`;
- modularização;
- protótipos de funções;
- funções `void`;
- variáveis locais;
- passagem de parâmetros por valor;
- passagem por referência;
- arrays como parâmetros;
- `struct`;
- acesso aos campos de uma estrutura.

---

## Autor

**Arthur Ferreira Mendes**

Disciplina: **Paradigmas de Linguagens de Programação**  
Professor: **Sergio Roberto Costa Vieira**
