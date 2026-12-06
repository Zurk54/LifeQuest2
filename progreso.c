#include "ui.h"

static void contarArbol(const Habilidad *h, Totales *t){
    if(!h) return;
    t->habilidades++;
    if(h->progreso == 100) t->adquiridas++;
    contarArbol(h->left,t);
    contarArbol(h->right,t);
}
Totales totales(const Mundo *m){
    Totales t = {0};
    for(Node *n = m->misiones; n; n = n->next){
        t.misiones++;
        t.completas += n->datos.completada;
    }
    Habito *h = m->habitos;
    if(h) do{
        t.habitos++;
        t.veces += h->veces;
        h = h->next;
    }while(h != m->habitos);
    contarArbol(m->raiz,&t);
    return t;
}
static const char *nombres[] = {"Primer paso","En marcha","Constancia","Dominio","Nivel dos"};
static const char *condiciones[] = {"Completar una mision","Completar tres misiones",
    "Registrar tres cumplimientos de habitos","Completar una habilidad","Acumular 100 XP"};
int logrado(int id, Totales t, long long xp){
    switch(id){
        case 0: return t.completas >= 1;
        case 1: return t.completas >= 3;
        case 2: return t.veces >= 3;
        case 3: return t.adquiridas >= 1;
        default: return xp >= 100;
    }
}
void logros(Juego *j){
    Totales t = totales(&j->mundo);
    titulo(j,"12 Logros");
    int cuantos = 0;
    for(Simple *l = j->logros; l; l = l->next){
        int i = l->value, ok = logrado(i,t,j->mundo.xp);
        cuantos += ok;
        printf("%d %-13s | %s | %s\n",i+1,nombres[i],condiciones[i],ok ? "Desbloqueado" : "Pendiente");
    }
    printf("Desbloqueados: %d/5\n",cuantos);
    for(;;){
        int id = numero("Detalle por numero (0 volver):",0,5);
        if(!id) return;
        printf("%s: %s. Estado: %s.\n",nombres[id-1],condiciones[id-1],
               logrado(id-1,t,j->mundo.xp) ? "Desbloqueado" : "Pendiente");
    }
}
void estadisticas(Juego *j){
    Totales t = totales(&j->mundo);
    titulo(j,"13 Estadisticas");
    progreso(&j->mundo);
    printf("Misiones: %d | Pendientes: %d | Completadas: %d (%.1f%%)\n",t.misiones,
           t.misiones-t.completas,t.completas,t.misiones ? 100.0*t.completas/t.misiones : 0.0);
    printf("Habitos: %d | Cumplimientos: %lld | Habilidades: %d | Adquiridas: %d\n",
           t.habitos,t.veces,t.habilidades,t.adquiridas);
    int n = 0;
    for(Simple *l = j->logros; l; l = l->next) n += logrado(l->value,t,j->mundo.xp);
    printf("Logros desbloqueados: %d/5\n",n);
}
void habitos(Juego *j){
    Habito **head = &j->mundo.habitos, *actual = *head;
    for(;;){
        titulo(j,"09 Habitos recurrentes");
        Habito *p = *head;
        if(p) do{
            printf("%c %s | %s | %d\n",p == actual ? '>' : ' ',p->nombre,p->frecuencia,p->veces);
            p = p->next;
        }while(p != *head);
        else puts("Aun no hay habitos.");
        int op = numero("1 Crear  2 Editar/eliminar  3 Registrar  4 Siguiente  5 Progreso  6 Anterior  0 Volver",0,6);
        if(!op) return;
        if(op != 1 && !actual){ puts("Lista vacia."); continue; }
        if(op == 4){ actual = actual->next; continue; }
        if(op == 6){ actual = actual->prev; continue; }
        if(op == 5){ printf("%s: %d cumplimientos.\n",actual->nombre,actual->veces); continue; }
        int sub = op == 2 ? numero("1 Editar  2 Eliminar  0 Cancelar",0,2) : 1;
        if(!sub) continue;
        char nombre[NAME], frecuencia[NAME];
        if(op != 3 && sub == 1){
            if(!leer("Nombre:",nombre,NAME,0) || !leer("Frecuencia:",frecuencia,NAME,0)) return;
        }else if(sub == 2 && !si("Eliminar habito [S/N]?")) continue;
        if(op == 3 && actual->veces == INT_MAX){ puts("Contador lleno."); continue; }
        const char *accion = op == 1 ? "Crear habito" : op == 3 ? "Registrar habito" :
                            sub == 2 ? "Eliminar habito" : "Editar habito";
        Evento *e = preparar(j,accion,op == 1 ? nombre : actual->nombre);
        if(!e) continue;
        if(op == 1){
            Habito *nuevo = agregarHabito(head);
            if(!nuevo){ cancelar(e); puts("Sin memoria."); continue; }
            actual = nuevo;
        }
        if(op == 3) actual->veces++;
        else if(sub == 2){ borrarHabito(head,actual); actual = *head; }
        else{ strcpy(actual->nombre,nombre); strcpy(actual->frecuencia,frecuencia); }
        confirmar(j,e);
    }
}
static char estadoH(const Habilidad *h){
    if(h->bloqueada) return 'B';
    return h->progreso == 100 ? 'C' : 'D';
}
static void mostrar(const Habilidad *h, int nivel, const char *lado){
    if(!h) return;
    printf("%*s%s %s [%c] %d%%\n",nivel*2,"",lado,h->nombre,estadoH(h),h->progreso);
    mostrar(h->left,nivel+1,"Izq");
    mostrar(h->right,nivel+1,"Der");
}
void habilidades(Juego *j){
    for(;;){
        titulo(j,"10 Arbol de habilidades");
        puts("B bloqueada | D disponible | C completada");
        if(j->mundo.raiz) mostrar(j->mundo.raiz,0,"Raiz");
        else puts("Arbol vacio.");
        int op = numero("1 Agregar  2 Consultar  3 Actualizar  0 Volver",0,3);
        if(!op) return;
        titulo(j,"11 Detalle de habilidad");
        char nombre[NAME], padre[NAME];
        if(!leer("Nombre de la habilidad:",nombre,NAME,0)) return;
        Habilidad *h = buscarHabilidad(j->mundo.raiz,nombre);
        Habilidad **slot = &j->mundo.raiz;
        if(op == 1){
            if(h){ puts("Nombre duplicado."); continue; }
            if(*slot){
                if(!leer("Nombre del padre:",padre,NAME,0)) return;
                Habilidad *p = buscarHabilidad(*slot,padre);
                if(!p){ puts("Padre inexistente."); continue; }
                int lado = numero("1 Izquierda  2 Derecha  0 Cancelar",0,2);
                if(!lado) continue;
                slot = lado == 1 ? &p->left : &p->right;
                if(*slot){ puts("Posicion ocupada."); continue; }
            }
        }else if(!h){ puts("Habilidad inexistente."); continue; }
        else if(op == 2){ printf("%s [%c] %d%%\n",nombre,estadoH(h),h->progreso); continue; }
        int est = numero("1 Bloqueada  2 Disponible  3 Completada  0 Cancelar",0,3);
        if(!est) continue;
        int valor = est == 3 ? 100 : est == 2 ? numero("Progreso (0 a 99):",0,99) : 0;
        if(!numero("1 Guardar  0 Cancelar",0,1)) continue;
        Evento *e = preparar(j,op == 1 ? "Agregar habilidad" : "Actualizar habilidad",nombre);
        if(!e) continue;
        if(op == 1){
            h = (Habilidad *) calloc(1,sizeof(Habilidad));
            if(!h){ cancelar(e); puts("Sin memoria."); continue; }
            strcpy(h->nombre,nombre);
            *slot = h;
        }
        h->bloqueada = est == 1;
        h->progreso = valor;
        confirmar(j,e);
    }
}
