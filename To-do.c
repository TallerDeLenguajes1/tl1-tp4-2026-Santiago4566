#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarea{
int TareaID;
char *Descripcion;
int Duracion;
} Tarea;
typedef struct Nodo{
Tarea T;
struct Nodo *Siguiente;
} Nodo;

Nodo *crearListaVacia()
{
    return NULL;
}
Nodo *crearNodo(int duracion,int ID,char *descripcion)
{
    Nodo *nuevoNodo = (Nodo*)malloc(sizeof(Nodo));
    nuevoNodo->T.Duracion = duracion;
    nuevoNodo->T.TareaID = ID;
    nuevoNodo->T.Descripcion = malloc(strlen(descripcion) + 1);
    strcpy(nuevoNodo->T.Descripcion, descripcion);
    nuevoNodo->Siguiente = NULL;
    return nuevoNodo;
}
void limpiarBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void insertarInicio(Nodo **lista,Nodo *nodoAinstertar)
{
    nodoAinstertar->Siguiente=*lista;
    *lista =nodoAinstertar;
}
void insertarFinal(Nodo*lista,Nodo*nodoAinsertar)
{
    Nodo *Aux=lista;
    while (Aux->Siguiente)
    {
        Aux=Aux->Siguiente;
    }
    Aux->Siguiente=nodoAinsertar;
}
Nodo * quitarNodo(Nodo **lista,int id)
{
    Nodo *Aux=(*lista);
    Nodo *Ant=NULL;
    while (Aux!=NULL&&Aux->T.TareaID!=id)
    {
        Ant=Aux;
        Aux=Aux->Siguiente;
    }
    if (Aux!=NULL)
    {
        if (Aux==(*lista))
        {
            (*lista)=Aux->Siguiente;
        }else
        {
            Ant->Siguiente=Aux->Siguiente;
        }
        Aux->Siguiente=NULL;
    }
    return (Aux);
}
void listarTareas(Nodo *lista)
{
    Nodo *aux = lista;
    while (aux != NULL)
    {
        printf("\nID: %d", aux->T.TareaID);
        printf("\nDescripcion: %s", aux->T.Descripcion);
        printf("\nDuracion: %d", aux->T.Duracion);
        printf("\n----------------------");
        aux = aux->Siguiente;
    }
}
Nodo * BuscarId(Nodo *lista, int IdBuscado)
{
    Nodo* aux = lista;
    while (aux != NULL)
    {
        if (aux->T.TareaID == IdBuscado)
            return aux;
        aux = aux->Siguiente;
    }
    return NULL;
}
void mostrar(Nodo *lista,int tipo)
{
    if (lista!=NULL)
    {
        printf("\n---------------Resultados Encontrados-------------");
        if (tipo==1)
            printf("\n Tipo: Tareas Pendientes");
        else
            printf("\n Tipo: Tareas Realizadas");
        printf("\n Id: %d",lista->T.TareaID);
        printf("\n Duracion: %d",lista->T.Duracion);
        printf("\n Descripcion: %s",lista->T.Descripcion);
        printf("\n---------------------------------------------------");
    }
}
void BuscarFrase(Nodo *lista, char *frase, int tipo)
{
    Nodo *aux = lista;
    int encontrado = 0;
    while (aux != NULL)
    {
        if (strstr(aux->T.Descripcion, frase) != NULL)
        {
            mostrar(aux, tipo);
            encontrado = 1;
        }
        aux = aux->Siguiente;
    }

}
int main()
{
    Nodo* tareasPendientes  = crearListaVacia();
    Nodo* tareasRealizadas  = crearListaVacia();
    int ingresarOtro;
    int id=999;
    do
    {
        char descripcion[100];
        Nodo* Tarea=crearListaVacia();
        int duracion;
        id++;
        printf("\nIngrese la duracion: ");
        scanf("%d",&duracion);
        limpiarBuffer();
        printf("Ingrese Descripcion: ");
        fgets(descripcion,sizeof(descripcion),stdin);
        descripcion[strcspn(descripcion, "\n")] = '\0';
        Tarea=crearNodo(duracion,id,descripcion);
        if (id==1000)
            insertarInicio(&tareasPendientes,Tarea);
        else
            insertarFinal(tareasPendientes,Tarea);
        printf("\nDesea Ingresar otro dato: 1)si 2)no: ");
        scanf("%d",&ingresarOtro);
        limpiarBuffer();
    } while (ingresarOtro==1);
    do
    {
        int seleccionado;
        printf("\nIngrese La id de la tarea que desea mover a Tareas Realizadas: ");
        scanf("%d",&seleccionado);
        limpiarBuffer();
        Nodo* mover = quitarNodo(&tareasPendientes,seleccionado);
        if (mover!=NULL)
        {
            if (tareasRealizadas==NULL)
                insertarInicio(&tareasRealizadas,mover);
            else
                insertarFinal(tareasRealizadas,mover);
        }else
        {
            printf("Id no encontrado");
        }
        printf("\nDesea mover otra tarea? 1)si 2)no: ");
        scanf("%d",&ingresarOtro);
        limpiarBuffer();
    } while (ingresarOtro==1);
    printf("\n--------Tareas Pendientes--------");
    listarTareas(tareasPendientes);
    printf("\n--------Tareas Realizadas--------");
    listarTareas(tareasRealizadas);
    do
    {
        int busqueda;
        printf("\nSeleccione: 1)Buscar Por Id, 2)Buscar Por descripcion: ");
        scanf("%d",&busqueda);
        limpiarBuffer();
        if (busqueda==1)
        {
            printf("Ingrese un ID: ");
            scanf("%d",&busqueda);
            limpiarBuffer();
            int tipo=1;
            mostrar(BuscarId(tareasPendientes,busqueda),tipo);
            tipo=2;
            mostrar(BuscarId(tareasRealizadas,busqueda),tipo);
        }else{
            printf("Ingrese Una Frase para buscar: ");
            fflush(stdout);
            int tipo=1;
            char buff[100];
            fgets(buff,100,stdin);
            buff[strcspn(buff, "\n")] = '\0';
            BuscarFrase(tareasPendientes,buff,tipo);
            tipo=2;
            BuscarFrase(tareasRealizadas,buff,tipo);
        }
        printf("\nDesea ingresar otro? 1)si 2)no: ");
        scanf("%d",&ingresarOtro);
        limpiarBuffer();
    } while (ingresarOtro==1);
}