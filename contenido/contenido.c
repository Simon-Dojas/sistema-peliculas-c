#ifndef CONTENIDO_C_INCLUDED
#define CONTENIDO_C_INCLUDED
#include "contenido.h"
#include "../visualizaciones/visualizaciones.h"

void cargarEstadoEditado(stContenido *conte);
int verificar(stContenido *conte);
int chequeoPcionContenidoVisto(int idElegido, int opcionElegida, FILE *archi);
void listarContenidoUsuarioPrint(int *opcionMenuUsuario);
void accionVolviendoAtras(void);
void errorOpcionInvalida(void);



int contadorContenido(FILE *archivoContenido)
{
    stContenido conte;
    int ultimoId=0;
    fseek(archivoContenido,0,SEEK_END);
    int bytes=ftell(archivoContenido);
    if (bytes > 0)
    {
        ultimoId = bytes / sizeof(stContenido);
        return ultimoId + 1;
    }
    return ultimoId;
}

void agregarContenido(char archivo[])
{
    FILE * archi=fopen(archivo,"ab");
    char respuesta='s';
    stContenido conte;
    if(archi==NULL)
    {
        printf("\n error al abrir archivo");
        return;
    }
    else
    {
        while(respuesta=='s' || respuesta=='S')
        {
            conte.idContenido = contadorContenido(archi);
            conte.activo = 1;
            cargarTitulo(&conte,archivo);
            cargarTipo(&conte);
            cargarAnio(&conte);
            cargarSinopsis(&conte);

            fwrite(&conte, sizeof(stContenido), 1, archi);
            printf("\nContenido agregado correctamente.\n");
            printf("\nDesea agregar otro? (s/n): ");
            fflush(stdin);
            scanf(" %c", &respuesta);
            system("cls");
        }
        fclose(archi);
    }
}

void cargarTitulo(stContenido *conte,char archivo[])
{
    char aux[100];
    int valido=0,i=0;
    do
    {
        printf("\ningrese titulo: ");
        fflush(stdin);
        gets(aux);
        aux[strcspn(aux, "\n")] = '\0';
        while (aux[i] == ' ')i++;
        if (strlen(aux + i) == 0)
    {
        printf("\nEl titulo no puede estar vacio.\n");
    }
    else{
        for (int i=0; i < strlen (aux); i++)
        {
            aux [i] = tolower (aux [i]);
        }
        int existe=existeTitulo(archivo,aux);
        if (existe==1)
        {
            printf("\n el titulo '%s' ya existe. Ingrese otro.\n", aux);
        }
        else
        {
            strcpy(conte->titulo, aux);
            valido = 1;
        }
    }}
    while(!valido);
}

int existeTitulo(char archivo[], char titulo[])
{
    FILE *archi=fopen(archivo, "rb");
    stContenido conte;
    int existe = 0;
    if(archi==NULL)
    {
        printf("\nno se pudo abrir el archivo\n");
        return 0;
    }
    else
    {
        while (fread(&conte, sizeof(stContenido), 1, archi)>0)
        {
            if (conte.activo == 1 && strcmpi(conte.titulo,titulo)== 0)
            {
                existe = 1;
                break;
            }
        }
        fclose(archi);
    }

    return existe;
}

void cargarTipo(stContenido *conte)
{
    char aux[10];
    int valido=0;
    do
    {
        printf("\ningrese tipo (pelicula/serie):  ");
        fflush(stdin);
        gets(aux);
        for (int i=0; i < strlen (aux); i++)
        {
            aux [i] = tolower (aux [i]);
        }
        if(strcmp(aux, "pelicula") == 0 || strcmp(aux, "serie") == 0)
        {
            strcpy(conte->tipo,aux);
            if(strcmp(conte->tipo,"pelicula")==0)
            {
                cargarDuracion(conte);
                conte->estado= 0;
            }
            else
            {
                conte->duracion = 0;
                conte->estado= 1;
            }
          valido = 1;
        }
        else
        {
            printf("\n el tipo debe ser entre 'pelicula' o 'serie'.\n");
        }}
    while(!valido);
}

void cargarDuracion(stContenido *conte)
{
    char aux[5];
    int duracion,valido=0,i = 0;
    do
    {
        printf("\ncargar duracion en minutos(40-300): ");
        fflush(stdin);
        gets(aux);
        aux[strcspn(aux, "\n")] = '\0';
        while (aux[i] == ' ')i++;
        if (strlen(aux + i) == 0)
        {
            printf("\nLa duracion no puede estar vacia.\n");
        }
        else
        {
        duracion=atoi(aux);
        if (duracion >= 40 && duracion <= 300)
        {
            conte->duracion = duracion;
            valido = 1;
        }
        else
        {
            printf("\nDuracion invalida, debe estar entre 40 y 300 minutos.\n");
        }
    }}
    while(!valido);
}

void cargarAnio(stContenido *conte)
{
    int anio,valido = 0,i = 0;
    char aux[5];
    do
    {
        printf("\nIngrese anio de estreno: ");
        fflush(stdin);
        gets(aux);
        aux[strcspn(aux, "\n")] = '\0';
        while (aux[i] == ' ')i++;
        if (strlen(aux + i) == 0)
        {
            printf("\nEl anio no puede estar vacio.\n");
        }
        else
        {
            anio = atoi(aux);
        if (anio < 1899 || anio > 2026)
        {
            printf("\nIngrese un anio valido (entre 1888 y 2100).\n");
        }
        else
        {
            conte->anio = anio;
            valido = 1;
        }
    }} while (!valido);
}

void cargarSinopsis(stContenido *conte)
{
    char aux[400];
    int valido=0,i = 0;
    do
    {
        printf("\ningrese sinopsis(max 300 caracteres): ");
        fflush(stdin);
        gets(aux);
        aux[strcspn(aux, "\n")] = '\0';
        while (aux[i] == ' ')i++;
        if (strlen(aux + i) == 0)
        {
            printf("\nLa sinopsis no puede estar vacia.\n");
        }
        else
        {
        if(strlen(aux)>300)
        {
            printf("\nla sinopsis es muy larga(%d caracteres).Maximo permitido son 300...\n",(int)strlen(aux));
        }
        else
        {
            strcpy(conte->sinopsis,aux);
            valido=1;
        }
    }}
    while(!valido);
}

void MostrarUnContenido(stContenido *conte)
{
    printf("\n-----------------------------------");
    printf("\nLa id: %d", conte->idContenido);
    printf("\nTitulo: %s", conte->titulo);
    printf("\nTipo: %s", conte->tipo);
    printf("\nAnio: %d", conte->anio);
    if(strcmp(conte->tipo, "pelicula") == 0)
    {
    printf("\nDuracion: %d min", conte->duracion);
    }
    printf("\nSinopsis: %s", conte->sinopsis);
    if(strcmp(conte->tipo,"serie")==0)
    {
    printf("\nEstado: %d", conte->estado);
    }
    printf("\n-----------------------------------\n");
}
void CualEditar(char archivo[])
{
    FILE *archi = fopen(archivo, "r+b");
    if (archi == NULL)
    {
        printf("\nNo se pudo abrir el archivo.\n");
        return;
    }
    char tituloBuscado[100];
    stContenido conte;
    int encontrado = 0,idElegido;
    printf("\nIngrese parte del título del contenido a editar: ");
    fflush(stdin);
    gets(tituloBuscado);
    printf("\nResultados que contienen '%s':\n", tituloBuscado);
    printf("--------------------------------------------------\n");
    while (fread(&conte, sizeof(stContenido), 1, archi) > 0)
    {
        if (conte.activo == 1 && strstr(conte.titulo, tituloBuscado) != NULL)
        {
            printf("ID: %d  |  Título: %s\n", conte.idContenido, conte.titulo);
            encontrado = 1;
        }}
    if (!encontrado)
    {
        printf("\nNo se encontro ningun contenido que contenga ese texto.\n\n");
        fclose(archi);
        system("pause");
        return;
    }

    printf("--------------------------------------------------\n");
    printf("\nIngrese el ID exacto del contenido que desea editar: ");
    fflush(stdin);
    scanf("%d", &idElegido);
    rewind(archi);
    while (fread(&conte, sizeof(stContenido), 1, archi) > 0)
    {
        if (conte.activo == 1 && conte.idContenido == idElegido)
        {
            siEsEncontrado(conte, archi);
            fclose(archi);
            return;
        }
    }
    printf("\nNo se encontr ningun contenido con ese ID.\n");
    fclose(archi);
    system("pause");
}


void siEsEncontrado(stContenido conte,FILE *archi)
{
            system("cls");
            printf("\nContenido encontrado:\n");
            MostrarUnContenido(&conte);
            editarContenido(archi,&conte);
            system("cls");
            printf("--------contenido editado-----------");
            MostrarUnContenido(&conte);
            system("pause");
}

void editarContenido(FILE *archi,stContenido *conte)
{
        cargarTituloEditado("contenido.bin",conte);
        cargarAnioEditado("contenido.bin",conte);
        cargarSinopsisEditado("contenido.bin",conte);
        if(strcmpi(conte->tipo,"pelicula")==0)
        {
            cargarDuracionEditado(conte);
        }
        else
        {
            cargarEstadoEditado(conte);
        }
        long pos = ftell(archi) - sizeof(stContenido);
        fseek(archi, pos, SEEK_SET);
        fwrite(conte, sizeof(stContenido), 1, archi);
        printf("\nContenido actualizado correctamente.\n");
}

void cargarTituloEditado(char archivo[],stContenido *conte)
{
    printf("\nDesea editar el titulo? (Enter para no, 's' para si): ");
    fflush(stdin);
    char opcion = getchar();
    if (opcion == 's' || opcion == 'S')
    {
        cargarTitulo(conte, archivo);
    }
}

void cargarAnioEditado(char archivo[],stContenido *conte)
{
    printf("\nDesea editar el anio? (Enter para no, 's' para si): ");
    fflush(stdin);
   char opcion = getchar();
    if (opcion == 's' || opcion == 'S')
    {
        cargarAnio(conte);
    }
}

void cargarSinopsisEditado(char archivo[],stContenido *conte)
{
    printf("\nDesea editar la sinopsis? (Enter para no, 's' para si): ");
    fflush(stdin);
   char opcion = getchar();
    if (opcion == 's' || opcion == 'S')
    {
        cargarSinopsis(conte);
    }
}

void cargarDuracionEditado(stContenido *conte)
{
    printf("\nDesea editar la duracion? (Enter para no, 's' para si): ");
    fflush(stdin);
    char opcion = getchar();
    if (opcion == 's' || opcion == 'S')
    {
        cargarDuracion(conte);
    }
}

void cargarEstadoEditado(stContenido *conte)
{
    printf("\nDesea editar el estado? (Enter para no, 's' para si): ");
    fflush(stdin);
    char opcion = getchar();
    if (opcion == 's' || opcion == 'S')
    {
        if(conte->estado==1)
        {
        conte->estado=0; }
        else
        {
            conte->estado=1;
        }
    }
}

int tieneVisualizacionesActivas(char archivoVisualizaciones[], int idContenido)
{
    stVisualizacion vis;
    int contador = 0;
    FILE *archi = fopen(archivoVisualizaciones, "rb");
    if (archi == NULL)
    {
        printf("\nNo se pudo abrir el archivo de visualizaciones.\n");
        return 0;
    }
    else
    {
    while (fread(&vis, sizeof(stVisualizacion), 1, archi) > 0)
    {
        if (vis.activo == 1 && vis.idContenido == idContenido)
        {
            contador++;
        }}
    fclose(archi);
    }
    return contador;
}

void eliminarContenido(char archivoContenido[])
{
    char archivoVisualizaciones[40]="visualizaciones.bin";
    FILE *archi = fopen(archivoContenido, "r+b");
    if (archi == NULL)
    {
        printf("\nNo se pudo abrir el archivo de contenidos.\n");
        return;
    }
    else{
    int opcion;
    printf("\n¿Desea eliminar por: ");
    printf("\n1. ID");
    printf("\n2. Titulo");
    printf("\ningrese su opcion: ");
    fflush(stdin);
    scanf("%d", &opcion);
    if (opcion == 1)
    {
        int id;
        printf("\nIngrese ID del contenido a eliminar: ");
        fflush(stdin);
        scanf("%d", &id);
        eliminarPorID(archi,archivoVisualizaciones,id);
    }
    else if (opcion == 2)
    {
        char titulo[100];
        printf("\nIngrese titulo del contenido a eliminar: ");
        fflush(stdin);
        gets(titulo);
        eliminarPorTitulo(archi,archivoVisualizaciones,titulo);
    }
    else
    {
        printf("\nOpcion invalida.\n");
    }
    fclose(archi);
    }
}

void eliminarPorID(FILE *archiContenido, char archivoVisualizaciones[], int id)
{
    stContenido conte;
    int activas;
    while (fread(&conte, sizeof(stContenido), 1, archiContenido) > 0)
    {
        if (conte.idContenido == id && conte.activo == 1)
        {
            activas = tieneVisualizacionesActivas(archivoVisualizaciones, id);
            if (activas > 0)
            {
                printf("\nError: No se puede eliminar. Este contenido tiene %d visualizacion(es) activa(s).", activas);
                printf("\nDebe eliminar primero las visualizaciones.\n");
                return;
            }

            conte.activo = 0;
            fseek(archiContenido, -(long)sizeof(stContenido), SEEK_CUR);
            fwrite(&conte, sizeof(stContenido), 1, archiContenido);
            printf("\nContenido eliminado logicamente.\n");
            return;
        }
    }
    printf("\nNo se encontro contenido con ese ID.\n");
}

void eliminarPorTitulo(FILE *archiContenido, char archivoVisualizaciones[], char titulo[])
{
    stContenido conte;
    int encontrado = 0,verificado=0;
    int activas;
    while (fread(&conte, sizeof(stContenido), 1, archiContenido) > 0)
    {
        if (conte.activo == 1 && strcmpi(conte.titulo, titulo) == 0)
        {
            encontrado = 1;
            activas = tieneVisualizacionesActivas(archivoVisualizaciones, conte.idContenido);
            if (activas > 0)
            {
                printf("\nError: No se puede eliminar. Este contenido tiene %d visualizacion(es) activa(s).", activas);
                printf("\nDebe eliminar primero las visualizaciones.\n");
                return;
            }
            verificado=verificar(&conte);
            if(verificado!=0){
            conte.activo = 0;
            fseek(archiContenido, -(long)sizeof(stContenido), SEEK_CUR);
            fwrite(&conte, sizeof(stContenido), 1, archiContenido);
            printf("\nContenido '%s' eliminado logicamente.\n", conte.titulo);
        }}
    }
    if (encontrado==0)
    {
        printf("\nNo se encontro contenido con ese titulo.\n");
    }
}

int verificar(stContenido *conte)
{
    int verificado=0;
    char respuesta='s';
    MostrarUnContenido(conte);
    printf("\es esta la pelicula/serie que desea eliminar?(s/n): \n");
    fflush(stdin);
    scanf("%c",&respuesta);
    if(respuesta=='s' || respuesta=='S')
    {
        verificado=1;
    }
     else
     {
         printf("volviendo al menu anterior\n");
     }

    return verificado;
}
void buscarContenido(char archivo[])
{
    system("cls");
    FILE *archi = fopen(archivo, "rb");
    if (archi == NULL)
    {
        printf("\nNo se pudo abrir el archivo.\n");
        return;
    }
    else
    {
    char textoBuscado[100];
    stContenido conte;
    int encontrado = 0;
    printf("\nIngrese parte o el titulo completo a buscar: ");
    fflush(stdin);
    gets(textoBuscado);
    textoBuscado[strcspn(textoBuscado, "\n")] = '\0';
    for (int i = 0; textoBuscado[i]; i++)
    {
    textoBuscado[i] = tolower(textoBuscado[i]);
    }
    system("cls");
    printf("\n------ RESULTADOS DE LA BUSQUEDA ------\n");
    while (fread(&conte, sizeof(stContenido), 1, archi) > 0)
    {
        if (conte.activo == 1 && strstr(conte.titulo, textoBuscado))
        {
            MostrarUnContenido(&conte);
            encontrado = 1;
        }
    }
    if (encontrado==0)
        {
        printf("\nNo se encontro ningun contenido que coincida con '%s'.\n", textoBuscado);
        }
    fclose(archi);
    }
    system("pause");
}

void mostrarPeliculas(char archivo[])
{
    system("cls");
    FILE *archi=fopen(archivo,"rb");
    stContenido conte;
    int encontrado=0;
    if(archi==NULL)
    {
        printf("\nno se pudo abrir el archivo\n");
        return;
    }
    else{
        puts("|-----------------------------------------------------------------------------------------|");
        printf("| id  |%27s%s%-27s  | anio | duracion    |\n","","titulo","");
        printf("|-----|--------------------------------------------------------------|------|-------------|\n");
    while(fread(&conte,sizeof(stContenido),1,archi)>0)
    {
    if(conte.activo==1 && strcmpi(conte.tipo,"pelicula")==0)
    {
        encontrado=1;
        mostrarLista(conte);
    }
    }
    puts("|-----------------------------------------------------------------------------------------|");
    if(encontrado==0)
    {
        printf("\nno hay peliculas activas\n");
    }
    fclose(archi);
    }
}

void mostrarLista(stContenido conte)
{
    if(strcmp(conte.tipo,"pelicula")==0)
    {
    printf("| %.3d | %-60s | %.4d | %.3dmins %-4s|\n",conte.idContenido,conte.titulo,conte.anio,conte.duracion,"");
    }
    else
     {
         char estado[11];
         if(conte.estado==0)
         {
             strcpy(estado,"finalizado");
         }
         else
         {
             strcpy(estado,"en emision");
         }
        printf("| %.3d | %-60s | %.4d | %-11s | \n",conte.idContenido,conte.titulo,conte.anio,estado);
     }
}

void mostrarSeries(char archivo[])
{
    system("cls");
    FILE * archi=fopen(archivo,"rb");
    stContenido conte;
    int encontrado=0;
    if(archi==NULL)
    {
        printf("\nno se pudo abrir el archivo\n");
        return;
    }
    else{
        puts("|-----------------------------------------------------------------------------------------|");
        printf("| id  |%27s%s%-27s  | anio | estado      |\n","","titulo","");
        printf("|-----|--------------------------------------------------------------|------|-------------|\n");
    while(fread(&conte,sizeof(stContenido),1,archi)>0)
    {
    if(conte.activo==1 && strcmpi(conte.tipo,"serie")==0)
    {
        encontrado=1;
        mostrarLista(conte);
    }
    }
    puts("|-----------------------------------------------------------------------------------------|");
    if(encontrado==0)
    {
        printf("\nno hay series activas\n");
    }
    fclose(archi);
    }
}

int cargarContenidosActivos(char archivo[], stContenido **lista)
{
    FILE *archi = fopen(archivo, "rb");
    stContenido conte;
    int cant = 0,i = 0;
    if (archi == NULL)
    {
        printf("\nNo se pudo abrir el archivo.\n");
        return 0;
    }
    else{
    while (fread(&conte, sizeof(stContenido), 1, archi) > 0)
    {
        if (conte.activo == 1)
            cant++;
    }
    if (cant == 0)
    {
        printf("\nNo hay contenidos activos.\n");
        fclose(archi);
        system("pause");
        return 0;
    }
    rewind(archi);
    *lista = (stContenido *)malloc(sizeof(stContenido) * cant);
    while (fread(&conte, sizeof(stContenido), 1, archi) > 0)
    {
        if (conte.activo == 1)
        {
            (*lista)[i] = conte;
            i++;
        }}
    fclose(archi);}
    return cant;
}

void mostrarTodoContenido(char archivo[])
{
    system("cls");
    stContenido *lista = NULL;
    int cant = cargarContenidosActivos(archivo, &lista);
    if (cant == 0)
       {
        return;
       }
    stContenido aux;
    for (int x = 0; x < cant - 1; x++)
    {
        for (int y = x + 1; y < cant; y++)
        {
            if (strcmp(lista[x].titulo, lista[y].titulo) > 0)
            {
                aux = lista[x];
                lista[x] = lista[y];
                lista[y] = aux;
    }}}
    puts("|-----------------------------------------------------------------------------------------|");
    printf("| id  |%27s%s%-27s  | anio | detalle     |\n", "", "titulo", "");
    printf("|-----|--------------------------------------------------------------|------|-------------|\n");

    for (int j = 0; j < cant; j++)
    {
        mostrarLista(lista[j]);
    }
    puts("|-----------------------------------------------------------------------------------------|\n");
    free(lista);
}

void mostrarContenidoVistoSeries (char archivo[], int* arregloDinamicoHistorialVistos, int validos)
{
    FILE * archi = fopen(archivo, "rb");
    stContenido conte;
    if (archi == NULL) {
        printf("\nNo se pudo abrir el archivo\n");
        return;
    }

    printf("SERIES VISTAS HOY:\n");
    puts("|-----------------------------------------------------------------------------------------|");
    printf("| id  |%27s%s%-27s  | anio | estado      |\n", "", "titulo", "");
    printf("|-----|--------------------------------------------------------------|------|-------------|\n");

    while (fread(&conte, sizeof(stContenido), 1, archi) > 0) {
        for (int i = 0; i < validos; i++) {
            if (conte.idContenido == arregloDinamicoHistorialVistos[i] &&
                strcmpi(conte.tipo, "serie") == 0)
            {
                mostrarLista(conte);
                break;
            }
        }
    }
    puts("|-----------------------------------------------------------------------------------------|");
    fclose(archi);
}

void mostrarContenidoVistoPeliculas (char archivo[], int* arregloDinamicoHistorialVistos, int validos)
{
    FILE * archi = fopen(archivo, "rb");
    stContenido conte;
    if (archi == NULL) {
        printf("\nNo se pudo abrir el archivo\n");
        return;
    }

    printf("PELICULAS VISTAS HOY:\n");
    puts("|-----------------------------------------------------------------------------------------|");
    printf("| id  |%27s%s%-27s  | anio | duracion    |\n","","titulo","");
    printf("|-----|--------------------------------------------------------------|------|-------------|\n");

    while (fread(&conte, sizeof(stContenido), 1, archi) > 0) {
        for (int i = 0; i < validos; i++) {
            if (conte.idContenido == arregloDinamicoHistorialVistos[i] &&
                strcmpi(conte.tipo, "pelicula") == 0)
            {
                mostrarLista(conte);
                break;
            }
        }
    }
    puts("|-----------------------------------------------------------------------------------------|");
    fclose(archi);
}

void chequearCuantosHayDeCadaUnoPlusImprimir (char archivo[], int* arregloDinamicoContenidoVistoHoy, int validos)
{
    FILE* archi=fopen(archivo, "rb");
    if (archi==NULL){
        printf("No se pudo abrir el archivo\n");
        return;
    }
    int series = 0;
    int peliculas = 0;
    stContenido auxConte;

    while (fread(&auxConte, sizeof(stContenido), 1, archi)>0){
        for (int i=0; i<validos; i++){
            if (auxConte.idContenido == arregloDinamicoContenidoVistoHoy[i]){
                if (strcmpi(auxConte.tipo, "serie")==0){
                    series++;
                }
                if (strcmpi(auxConte.tipo, "pelicula")==0){
                    peliculas++;
                }
                break;
            }
        }
    }
    fclose(archi);
    if (series > 0){
        mostrarContenidoVistoSeries(archivo, arregloDinamicoContenidoVistoHoy, validos);
    }
    if (peliculas > 0){
        mostrarContenidoVistoPeliculas(archivo, arregloDinamicoContenidoVistoHoy, validos);
    }
}

void cargarContenidoVisto(char archivo[], int opcionElegida, int* arregloDinUsuario, int *validos, int* total)
{
    FILE *archi=fopen(archivo, "rb");
    if (archi==NULL){
            printf("\nNo se abrio el archivo correctamente\n");
            return;
    }
    int idElegido, flag=0, resultado, cargarAhoraONo;
    char continuarViendo;
    do {
        previewContenidoElegido(opcionElegida, archivo);

        printf("\nIngrese ID del contenido a ver o '0' para volver atras:  ");
        fflush(stdin);
        scanf("%i", &idElegido);
        if (idElegido!=0){
            resultado = chequeoPcionContenidoVisto(idElegido, opcionElegida, archi);
            if (resultado == 1 || resultado==2 || resultado==3){
                ///quiere cargar visualizaciones ahora?
                manejoResultadoElegido (&arregloDinUsuario, idElegido, validos, total);

                flag=1;
            } else {
                printf("\nEl ID ingresado no existe. Volviendo atras...");
                Sleep(2);
            }
            do {
                printf("\nQuiere ver otro contenido? S o N: ");
                fflush(stdin);
                scanf(" %c", &continuarViendo);
                continuarViendo = tolower(continuarViendo);
                if (continuarViendo=='n'){
                    flag=1;
                }else if (continuarViendo != 's'){
                    printf("Opcion incorrecta, ingrese de nuevo... ");
                    Sleep(2);
                    system("cls");
                }
            }while(continuarViendo!='s' && continuarViendo!='n');

        } else {
            flag=1;
        }
    }while(flag==0);
    fclose(archi);
}

void previewContenidoElegido(int opcion, char archivo[])
{
    if (opcion==1){
        mostrarPeliculas(archivo);
    } else if (opcion == 2){
        mostrarSeries(archivo);
    } else {
        mostrarTodoContenido(archivo);
    }
}


void manejoResultadoElegido (int** arregloDinUsuario, int idElegido, int *validos, int *total)
{
    if (*validos<*total){
        printf("\nHa sido cargado correctamente\n");
        (*arregloDinUsuario)[(*validos)]=idElegido;
    }else {
        *arregloDinUsuario = (int*)realloc(*arregloDinUsuario, (*total*2)*sizeof(int));
        if(*arregloDinUsuario==NULL){
                printf("Error relocalizando memoria dinamica"); ///HACER CHEQUEO POST FUNCION
                return;
                }
        printf("\nHa sido cargado correctamente. Recuerde registrar su visualizacion si quiere dejar una calificacion!\n");
        (*arregloDinUsuario)[(*validos)]=idElegido;
        (*total)*=2;
        }
    (*validos)++;
}



int chequeoPcionContenidoVisto(int idElegido, int opcionElegida, FILE *archi)
{
    stContenido aux;
    fseek(archi, 0, SEEK_SET);
    while (fread(&aux, sizeof(stContenido), 1, archi) > 0)
    {
        if (aux.idContenido == idElegido)
        {
            if (opcionElegida == 1 && strcmpi(aux.tipo, "pelicula") == 0){
                return 1;
            }
            if (opcionElegida == 2 && strcmpi(aux.tipo, "serie") == 0){
                return 2;
            }
            if (opcionElegida == 3){
                return 3;
            }
            return 0;
        }
    }

    return 0;
}

///CONTENIDO (usuario logueado)
void mostrarListarContenidoUsuario(char archivo[], int* arregloDinUsuario, int *validos, int *total)
{
    int opcion, flag=0;
    do{
        listarContenidoUsuarioPrint(&opcion);
        switch(opcion)
        {
            case 1:
                cargarContenidoVisto(archivo, 1, arregloDinUsuario,validos, total);
                break;
            case 2:
                cargarContenidoVisto(archivo, 2, arregloDinUsuario,validos, total);
                break;
            case 3:
                cargarContenidoVisto(archivo, 3, arregloDinUsuario,validos, total);
                break;
            case 4:
                accionVolviendoAtras();
                flag=1;
                break;

            default:
                errorOpcionInvalida();
                break;
        }
    }while(flag==0);
}


#endif // CONTENIDO_C_INCLUDED
