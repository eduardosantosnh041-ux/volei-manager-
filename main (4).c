/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby,
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/

#include <stdio.h>

#define TIMES 6
#define PARTIDAS 15

typedef struct {
	char nome[30];
	char escola[40];
	char treinador[30];
} Time;

typedef struct {
	int time1;
	int time2;
	int rodada;
	int sets1;
	int sets2;
	int realizado;
} Partida;

Time times[TIMES] = {
	{"IFSUL Noia", "IFSUL NH", "Yuri malvadao"},
	{"Liberato", "Instituto Liberato", "Pedrin"},
	{"IACS", "IACS", "Marcos"},
	{"Sinodal SL", "Instituto Sinodal", "Vitor"},
	{"Dohms", "Dom Pastor", "Kleber"},
	{"Rio Branco", "Instituto Rio Branco", "Trator"}
};


Partida partidas[PARTIDAS] = {
	{0, 5, 1, 0, 0, 0},
	{1, 4, 1, 0, 0, 0},
	{2, 3, 1, 0, 0, 0},

	{0, 4, 2, 0, 0, 0},
	{5, 3, 2, 0, 0, 0},
	{1, 2, 2, 0, 0, 0},

	{0, 3, 3, 0, 0, 0},
	{4, 2, 3, 0, 0, 0},
	{5, 1, 3, 0, 0, 0},

	{0, 2, 4, 0, 0, 0},
	{3, 1, 4, 0, 0, 0},
	{4, 5, 4, 0, 0, 0},

	{0, 1, 5, 0, 0, 0},
	{2, 5, 5, 0, 0, 0},
	{3, 4, 5, 0, 0, 0}
};
