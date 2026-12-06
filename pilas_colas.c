#include "quest.h"

/* ED18112026. MAX se ajusta a los cinco cambios del anexo. */
void init(Pila *p){ p->size = 0; }
int isEmpty(Pila p){
    if(p.size == 0) return 1;
    return 0;
}
int isFull(Pila p){
    if(p.size == MAX) return 1;
    return 0;
}
int push(Pila *p, int value){
    if(isFull(*p)) return 0;
    p->arr[p->size] = value;
    p->size++;
    return 1;
}
int pop(Pila *p){
    if(isEmpty(*p)) return INT_MAX;
    int elem = p->arr[p->size - 1];
    p->size--;
    return elem;
}
int peek(Pila p){
    if(isEmpty(p)) return INT_MAX;
    return p.arr[p.size-1];
}

void guardarPerfil(Juego *j){
    Pila *p = &j->cambios;
    int slot = p->size;
    if(isFull(*p)){
        slot = p->arr[0];
        for(int i = 0; i < MAX-1; i++) p->arr[i] = p->arr[i+1];
        p->size--;
    }else{
        /* Tras deshacer, los índices vivos pueden estar en cualquier orden. */
        int usados[MAX] = {0};
        for(int i = 0; i < p->size; i++) usados[p->arr[i]] = 1;
        for(slot = 0; usados[slot]; slot++) {}
    }
    j->copias[slot] = j->perfil;
    push(p, slot);
}

int enqueue(Cola *q, int value){
    Simple *nuevo = NULL;
    if(!insertSimple(&nuevo, value)) return 0;
    if(q->last) q->last->next = nuevo;
    else q->first = nuevo;
    q->last = nuevo;
    return 1;
}
int dequeue(Cola *q){
    if(!q->first) return 0;
    Simple *primero = q->first;
    int id = primero->value;
    q->first = primero->next;
    if(!q->first) q->last = NULL;
    free(primero);
    return id;
}
int agregarAgenda(Agenda *a, int id){
    if(a->size == MAX) return 0;
    a->arr[(a->front + a->size) % MAX] = id;
    a->size++;
    return 1;
}
int atenderAgenda(Agenda *a){
    if(!a->size) return 0;
    int id = a->arr[a->front];
    a->front = (a->front+1) % MAX;
    a->size--;
    return id;
}

void retirarID(Mundo *m, int id){
    Simple *prev = NULL, *current = m->plan.first;
    while(current){
        Simple *next = current->next;
        if(current->value == id){
            if(prev) prev->next = next;
            else m->plan.first = next;
            if(current == m->plan.last) m->plan.last = prev;
            free(current);
        }else prev = current;
        current = next;
    }
    int n = m->agenda.size;
    for(int i = 0; i < n; i++){
        int actual = atenderAgenda(&m->agenda);
        if(actual != id) agregarAgenda(&m->agenda, actual);
    }
}
