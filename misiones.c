#include "ui.h"

static const char *estado(const Node *m){
    return m->datos.completada ? "Completada" : "Pendiente";
}
static void fila(const Node *m){
    printf("#%d  %s | %s | prioridad %d | %d XP | %s\n",m->value,
           m->datos.nombre,m->datos.categoria,m->datos.prioridad,m->datos.xp,estado(m));
}
static Node *seleccionar(Mundo *m){
    int id = numero("ID (0 cancelar):",0,INT_MAX);
    Node *n = find(m->misiones,id);
    if(id && !n) puts("ID inexistente.");
    return n;
}
static void editar(Juego *j, Node *n){
    titulo(j,"05 Crear o editar mision");
    if(n){ fila(n); puts(n->datos.descripcion); }
    else if(j->mundo.siguiente == INT_MAX){ puts("IDs agotados."); return; }
    Mision d = {0};
    if(!leer("Nombre:",d.nombre,NAME,0) || !leer("Descripcion:",d.descripcion,DESC,0)
       || !leer("Categoria:",d.categoria,NAME,0) || !leer("Dificultad:",d.dificultad,NAME,0)) return;
    d.prioridad = numero("Prioridad (1 alta, 2 media, 3 baja):",1,3);
    d.completada = n && n->datos.completada;
    if(d.completada) d.xp = n->datos.xp;
    else d.xp = numero("Recompensa XP:",1,1000000);
    if(!numero("1 Guardar  0 Cancelar",0,1)) return;
    Evento *e = preparar(j,n ? "Editar mision" : "Crear mision",d.nombre);
    if(!e) return;
    if(!n){
        if(!insertFirst(&j->mundo.misiones,j->mundo.siguiente)){ cancelar(e); puts("Sin memoria."); return; }
        j->mundo.siguiente++;
        n = j->mundo.misiones;
    }
    n->datos = d;
    confirmar(j,e);
    fila(n);
}

static int coincide(Node *n, const char *busca, int filtro){
    char id[24];
    snprintf(id,sizeof(id),"%d",n->value);
    return (!filtro || n->datos.completada == filtro-1)
        && (!*busca || !strcmp(id,busca) || strstr(n->datos.nombre,busca));
}
static void consultar(Juego *j){
    titulo(j,"06 Consultar, filtrar y navegar");
    char busca[NAME];
    if(!leer("ID o parte del nombre (Enter para todos):",busca,NAME,1)) return;
    int filtro = numero("0 Todas  1 Pendientes  2 Completadas",0,2);
    Node *actual = NULL;
    int cantidad = 0;
    for(Node *n = j->mundo.misiones; n; n = n->next){
        if(coincide(n,busca,filtro)){
            if(!actual) actual = n;
            cantidad++;
        }
    }
    printf("Coincidencias: %d\n",cantidad);
    while(actual){
        fila(actual);
        printf("%s | Dificultad: %s\n",actual->datos.descripcion, actual->datos.dificultad);
        int op = numero("1 Anterior  2 Siguiente  0 Volver",0,2);
        if(!op) return;
        Node *n = actual;
        do{ n = op == 1 ? n->prev : n->next; }while(n && !coincide(n,busca,filtro));
        if(n) actual = n;
        else puts("Extremo del recorrido.");
    }
}

static void resolver(Juego *j, Node *n, int eliminar){
    if(!n) return;
    titulo(j,"07 Completar o eliminar");
    fila(n);
    if(!eliminar && n->datos.completada){ puts("Ya completada. XP obtenido: 0."); return; }
    if(!si(eliminar ? "Eliminar [S/N]?" : "Completar [S/N]?")) return;
    Evento *e = preparar(j,eliminar ? "Eliminar mision" : "Completar mision",n->datos.nombre);
    if(!e) return;
    Totales antes = totales(&j->mundo);
    retirarID(&j->mundo,n->value);
    if(eliminar){
        j->mundo.misiones = deleteNode(j->mundo.misiones,n->value);
        puts("Mision eliminada.");
    }else{
        n->datos.completada = 1;
        j->mundo.xp += n->datos.xp;
        printf("Completada. XP obtenido: %d\n",n->datos.xp);
        progreso(&j->mundo);
        Totales despues = totales(&j->mundo);
        for(Simple *l = j->logros; l; l = l->next)
            if(!logrado(l->value,antes,e->antes.xp) && logrado(l->value,despues,j->mundo.xp))
                printf("Nuevo logro #%d. Consulta Logros para el detalle.\n",l->value+1);
    }
    confirmar(j,e);
}
void catalogo(Juego *j){
    for(;;){
        titulo(j,"04 Catalogo de misiones");
        Totales t = totales(&j->mundo);
        for(Node *n = j->mundo.misiones; n; n = n->next) fila(n);
        printf("Total %d | Pendientes %d | Completadas %d\n",t.misiones,t.misiones-t.completas,t.completas);
        int op = numero("1 Crear  2 Editar  3 Eliminar  4 Completar  5 Consultar  0 Volver",0,5);
        if(!op) return;
        if(op == 1) editar(j,NULL);
        else if(op == 5) consultar(j);
        else{
            Node *n = seleccionar(&j->mundo);
            if(n && op == 2) editar(j,n);
            else if(n) resolver(j,n,op == 3);
        }
    }
}
void plan(Juego *j){
    Mundo *m = &j->mundo;
    for(;;){
        titulo(j,"08 Plan de actividades");
        printf("Plan (primera a ultima):");
        for(Simple *p = m->plan.first; p; p = p->next)
            printf(" #%d %s",p->value,find(m->misiones,p->value)->datos.nombre);
        printf("\nAgenda (%d/5):",m->agenda.size);
        for(int i = 0; i < m->agenda.size; i++) printf(" #%d",m->agenda.arr[(m->agenda.front+i)%MAX]);
        puts("");
        int op = numero("1 Agregar al plan  2 Consultar primera  3 Completar primera\n4 Agregar a agenda  5 Atender primera de agenda  0 Volver",0,5);
        if(!op) return;
        if(op == 2 || op == 3 || op == 5){
            int id = op == 5 ? (m->agenda.size ? m->agenda.arr[m->agenda.front] : 0)
                              : (m->plan.first ? m->plan.first->value : 0);
            Node *n = find(m->misiones,id);
            if(!n) puts("Cola vacia.");
            else if(op == 2) fila(n);
            else resolver(j,n,0);
            continue;
        }
        if(op == 4 && m->agenda.size == MAX){ puts("Agenda llena."); continue; }
        Node *n = seleccionar(m);
        if(!n) continue;
        if(n->datos.completada){ puts("La mision ya se completo."); continue; }
        int repetida = 0;
        if(op == 1){
            for(Simple *p = m->plan.first; p; p = p->next)
                if(p->value == n->value) repetida = 1;
        }else{
            for(int i = 0; i < m->agenda.size; i++)
                if(m->agenda.arr[(m->agenda.front+i)%MAX] == n->value) repetida = 1;
        }
        if(repetida){ puts("Ya esta en esta cola."); continue; }
        Evento *e = preparar(j,op == 1 ? "Agregar al plan" : "Agregar a agenda",n->datos.nombre);
        if(!e) continue;
        int ok = op == 1 ? enqueue(&m->plan,n->value) : agregarAgenda(&m->agenda,n->value);
        if(ok){ confirmar(j,e); puts("Agregada al final."); }
        else{ cancelar(e); puts("No se pudo agregar."); }
    }
}
