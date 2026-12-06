#include "ui.h"
#include <ctype.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

int finEntrada;
static int color;
static const char *temas[] = {"Verde", "Azul", "Violeta"};

int leer(const char *pregunta, char *out, size_t cap, int aceptaVacio){
    char linea[512];
    while(!finEntrada){
        printf("%s ", pregunta);
        fflush(stdout);
        if(!fgets(linea, sizeof(linea), stdin)){ finEntrada = 1; break; }
        if(!strchr(linea, '\n') && !feof(stdin)){
            int c;
            while((c = getchar()) != '\n' && c != EOF) {}
            puts("Entrada demasiado larga.");
            continue;
        }
        char *p = linea;
        while(isspace((unsigned char)*p)) p++;
        size_t n = strlen(p);
        while(n && isspace((unsigned char)p[n-1])) n--;
        if(n >= cap || (!n && !aceptaVacio)){
            printf("Escribe entre %d y %zu bytes.\n", !aceptaVacio, cap-1);
            continue;
        }
        size_t i = 0;
        while(i < n && !iscntrl((unsigned char)p[i])) i++;
        if(i != n){ puts("Caracter de control invalido."); continue; }
        memcpy(out, p, n);
        out[n] = '\0';
        return 1;
    }
    return 0;
}
int numero(const char *pregunta, int min, int max){
    char linea[48], *fin;
    while(leer(pregunta, linea, sizeof(linea), 0)){
        errno = 0;
        long n = strtol(linea, &fin, 10);
        if(!errno && !*fin && n >= min && n <= max) return (int)n;
        printf("Opcion invalida. Rango: %d a %d.\n", min, max);
    }
    return 0;
}
int si(const char *pregunta){
    char linea[8];
    while(leer(pregunta, linea, sizeof(linea), 0)){
        if(!strcmp(linea,"s") || !strcmp(linea,"S")) return 1;
        if(!strcmp(linea,"n") || !strcmp(linea,"N")) return 0;
        puts("Responde S o N.");
    }
    return 0;
}
void titulo(const Juego *j, const char *nombre){
    const char *colores[] = {"\033[92m","\033[94m","\033[95m"};
    printf("\n%s=== LIFEQUEST | %s ===%s\n",color ? colores[j->perfil.tema] : "",nombre,color ? "\033[0m" : "");
}
void progreso(const Mundo *m){
    int puntos = (int)(m->xp % 100);
    printf("Nivel %lld   XP %lld   [", 1 + m->xp / 100, m->xp);
    for(int i = 0; i < 20; i++) putchar(i < puntos/5 ? '#' : '-');
    printf("] %d/100 (%d%%)\n", puntos, puntos);
}
static void perfil(Juego *j){
    for(;;){
        titulo(j,"03 Perfil");
        printf("%s | Tema %s\n",j->perfil.alias,temas[j->perfil.tema]);
        progreso(&j->mundo);
        int op = numero("1 Alias  2 Tema  3 Cambios recientes  4 Deshacer perfil  0 Volver",0,4);
        if(!op) return;
        if(op == 1){
            char nuevo[NAME];
            if(leer("Nuevo alias:",nuevo,sizeof(nuevo),0) && strcmp(nuevo,j->perfil.alias)){
                guardarPerfil(j);
                strcpy(j->perfil.alias,nuevo);
            }
        }else if(op == 2){
            Simple *t = j->temas;
            do{
                printf("%d %s  ",t->value+1,temas[t->value]);
                t = t->next;
            }while(t != j->temas);
            int tema = numero("0 Cancelar",0,3);
            if(tema && tema-1 != j->perfil.tema){
                guardarPerfil(j);
                j->perfil.tema = tema-1;
            }
        }else if(isEmpty(j->cambios)) puts("Sin cambios recientes.");
        else if(op == 3){
            Perfil despues = j->perfil;
            for(int i = j->cambios.size-1; i >= 0; i--){
                Perfil antes = j->copias[j->cambios.arr[i]];
                printf("%s / %s -> %s / %s\n", antes.alias, temas[antes.tema], despues.alias, temas[despues.tema]);
                despues = antes;
            }
        }else if(peek(j->cambios) != INT_MAX){
            j->perfil = j->copias[pop(&j->cambios)];
            puts("Perfil restaurado.");
        }
    }
}
static void historial(Juego *j){
    titulo(j,"14 Historial");
    for(Evento *e = j->historial; e; e = e->next)
        printf("%s  %s\n",e->fecha,e->accion);
    if(!j->historial){ puts("Historial vacio."); return; }
    printf("Ultima accion compatible: %s\n",j->historial->accion);
    if(numero("1 Deshacer  0 Volver",0,1) && si("Confirmar [S/N]?")) deshacer(j);
}
void menu(Juego *j){
    while(!finEntrada){
        titulo(j,"02 Menu principal");
        printf("Jugador: %s\n",j->perfil.alias);
        progreso(&j->mundo);
        Totales t = totales(&j->mundo);
        printf("Pendientes: %d | Completadas: %d\n",t.misiones-t.completas,t.completas);
        puts("1 Misiones    2 Plan         3 Habitos\n4 Habilidades 5 Logros       6 Estadisticas\n7 Historial   8 Perfil       9 Salida");
        switch(numero("Opcion (0 para salir):",0,9)){
            case 1: catalogo(j); break;
            case 2: plan(j); break;
            case 3: habitos(j); break;
            case 4: habilidades(j); break;
            case 5: logros(j); break;
            case 6: estadisticas(j); break;
            case 7: historial(j); break;
            case 8: perfil(j); break;
            default:
                titulo(j,"15 Salida");
                if(numero("1 Confirmar salida  0 Cancelar",0,1)) return;
        }
    }
}
int main(void){
    Juego j = {0};
#ifdef _WIN32
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo;
    color = GetConsoleMode(consola,&modo) && SetConsoleMode(consola,modo | 4);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#else
    color = isatty(STDOUT_FILENO);
#endif
    if(!iniciar(&j)){ terminar(&j); return EXIT_FAILURE; }
    while(!finEntrada){
        titulo(&j,"01 Inicio");
        if(numero("1 Crear perfil  0 Salir",0,1)){
            if(leer("Alias:",j.perfil.alias,NAME,0)) menu(&j);
            break;
        }
        if(numero("1 Confirmar salida  0 Cancelar",0,1)) break;
    }
    terminar(&j);
    puts("Hasta la proxima aventura.");
    return 0;
}
