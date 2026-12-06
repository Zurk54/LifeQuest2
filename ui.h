#ifndef UI_H
#define UI_H
#include "quest.h"
typedef struct { int misiones, completas, habitos, habilidades, adquiridas; long long veces; } Totales;
extern int finEntrada;
int leer(const char *pregunta, char *out, size_t cap, int aceptaVacio);
int numero(const char *pregunta, int min, int max);
int si(const char *pregunta);
void titulo(const Juego *j, const char *nombre);
void progreso(const Mundo *m);
Totales totales(const Mundo *m);
int logrado(int id, Totales t, long long xp);
void catalogo(Juego *j);
void plan(Juego *j);
void habitos(Juego *j);
void habilidades(Juego *j);
void logros(Juego *j);
void estadisticas(Juego *j);
#endif
