#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarea{
int TareaID;//Numérico autoincremental comenzando en 1000
char *Descripcion; //
int Duracion; // entre 10 – 100
} Tarea;
typedef struct Nodo{
Tarea T;
struct Nodo *Siguiente;
} Nodo;

Nodo *crearListaVacia()
{
    return NULL;
}
int main()
{
    Nodo* tareasPendientes;
    Nodo* tareasRealizadas;
    Nodo*  inicio;
    char algo[4]={"a"};
    inicio = crearListaVacia();
}
