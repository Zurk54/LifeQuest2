#include "quest.h"

Habilidad *buscarHabilidad(Habilidad *root, const char *nombre){
    if(!root) return NULL;
    if(strcmp(root->nombre, nombre) == 0) return root;
    Habilidad *elem = buscarHabilidad(root->left, nombre);
    if(elem) return elem;
    return buscarHabilidad(root->right, nombre);
}
static void liberarArbol(Habilidad *root){
    if(!root) return;
    liberarArbol(root->left);
    liberarArbol(root->right);
    free(root);
}
void liberarMundo(Mundo *m){
    m->misiones = clear(m->misiones);
    m->habitos = clearHabitos(m->habitos);
    liberarArbol(m->raiz);
    m->raiz = NULL;
    while(m->plan.first) dequeue(&m->plan);
}

static int copiarArbol(Habilidad **dest, const Habilidad *src){
    if(!src) return 1;
    Habilidad *nuevo = (Habilidad *) malloc(sizeof(Habilidad));
    if(!nuevo) return 0;
    *nuevo = *src;
    nuevo->left = nuevo->right = NULL;
    *dest = nuevo;
    return copiarArbol(&nuevo->left, src->left) && copiarArbol(&nuevo->right, src->right);
}
static int copiarMundo(Mundo *dest, const Mundo *src){
    dest->xp = src->xp;
    dest->agenda = src->agenda;
    dest->siguiente = src->siguiente;
    Node *temp = src->misiones;
    while(temp && temp->next) temp = temp->next;
    while(temp){
        if(!insertFirst(&dest->misiones, temp->value)) return 0;
        dest->misiones->datos = temp->datos;
        temp = temp->prev;
    }
    Habito *h = src->habitos;
    if(h) do{
        Habito *copia = agregarHabito(&dest->habitos);
        if(!copia) return 0;
        strcpy(copia->nombre, h->nombre);
        strcpy(copia->frecuencia, h->frecuencia);
        copia->veces = h->veces;
        h = h->next;
    }while(h != src->habitos);
    for(Simple *p = src->plan.first; p; p = p->next)
        if(!enqueue(&dest->plan, p->value)) return 0;
    return copiarArbol(&dest->raiz, src->raiz);
}
Evento *preparar(Juego *j, const char *accion, const char *nombre){
    Evento *e = (Evento *) calloc(1, sizeof(Evento));
    if(!e || !copiarMundo(&e->antes, &j->mundo)){
        cancelar(e);
        puts("Memoria insuficiente. Operacion cancelada.");
        return NULL;
    }
    snprintf(e->accion, sizeof(e->accion), "%s | %s", accion, nombre);
    time_t ahora = time(NULL);
    struct tm *fecha = localtime(&ahora);
    if(fecha) strftime(e->fecha, sizeof(e->fecha), "%Y-%m-%d %H:%M", fecha);
    return e;
}
void confirmar(Juego *j, Evento *e){
    e->next = j->historial;
    j->historial = e;
}
void cancelar(Evento *e){
    if(!e) return;
    liberarMundo(&e->antes);
    free(e);
}
void deshacer(Juego *j){
    Evento *e = j->historial;
    if(!e) return;
    liberarMundo(&j->mundo);
    j->mundo = e->antes;
    j->historial = e->next;
    printf("Restaurado: %s. XP: %lld\n", e->accion, j->mundo.xp);
    free(e);
}
int iniciar(Juego *j){
    j->mundo.siguiente = 1;
    init(&j->cambios);
    for(int id = 4; id >= 0; id--)
        if(!insertSimple(&j->logros, id)) return 0;
    for(int tema = 2; tema >= 0; tema--)
        if(Insert_First(&j->temas, tema)) return 0;
    return 1;
}
void terminar(Juego *j){
    while(j->historial){
        Evento *e = j->historial;
        j->historial = e->next;
        cancelar(e);
    }
    liberarMundo(&j->mundo);
    clearSimple(&j->logros);
    clearCircle(&j->temas);
}
