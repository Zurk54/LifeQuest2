#ifndef QUEST_H
#define QUEST_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#define MAX 5
#define NAME 72
#define DESC 200

typedef struct {
    char nombre[NAME], descripcion[DESC], categoria[NAME], dificultad[NAME];
    int prioridad, xp, completada;
} Mision;

typedef struct node {
    int value;
    struct node *next, *prev;
    Mision datos;
} Node;

typedef struct simple {
    int value;
    struct simple *next;
} Simple;

typedef struct habito {
    char nombre[NAME], frecuencia[NAME];
    int veces;
    struct habito *next, *prev;
} Habito;

typedef struct habilidad {
    char nombre[NAME];
    int progreso, bloqueada;
    struct habilidad *left, *right;
} Habilidad;

typedef struct { Simple *first, *last; } Cola;
typedef struct { int arr[MAX], front, size; } Agenda;
typedef struct { int arr[MAX], size; } Pila;

typedef struct {
    Node *misiones;
    Habito *habitos;
    Habilidad *raiz;
    Cola plan;
    Agenda agenda;
    int siguiente;
    long long xp;
} Mundo;

typedef struct Evento {
    Mundo antes;
    char accion[128], fecha[32];
    struct Evento *next;
} Evento;
typedef struct { char alias[NAME]; int tema; } Perfil;
typedef struct {
    Mundo mundo;
    Evento *historial;
    Simple *temas, *logros;
    Perfil perfil, copias[MAX];
    Pila cambios;
} Juego;

Node *createNode(int value);
int insertFirst(Node **head, int value);
Node *find(Node *temp, int value);
Node *deleteNode(Node *head, int value);
Node *clear(Node *list);
int insertSimple(Simple **head, int value);
void clearSimple(Simple **head);
int Insert_First(Simple **head, int value);
void clearCircle(Simple **head);
void init(Pila *p);
int isEmpty(Pila p);
int isFull(Pila p);
int push(Pila *p, int value);
int pop(Pila *p);
int peek(Pila p);
int enqueue(Cola *q, int value);
int dequeue(Cola *q);
int agregarAgenda(Agenda *a, int id);
int atenderAgenda(Agenda *a);
void retirarID(Mundo *m, int id);
Habito *agregarHabito(Habito **head);
void borrarHabito(Habito **head, Habito *elem);
Habito *clearHabitos(Habito *head);
Habilidad *buscarHabilidad(Habilidad *root, const char *nombre);
void liberarMundo(Mundo *m);
Evento *preparar(Juego *j, const char *accion, const char *nombre);
void confirmar(Juego *j, Evento *e);
void cancelar(Evento *e);
void deshacer(Juego *j);
void terminar(Juego *j);
int iniciar(Juego *j);
void guardarPerfil(Juego *j);
void menu(Juego *j);
#endif
