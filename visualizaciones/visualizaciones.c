#include "visualizaciones.h"

#include <windows.h>
int buscarIDEnArregloDinamico(int* arreglo, int validos, int idBuscado);
int contarVisualizacionesFiltradas(char archivo[], int idUsuario, int idContenido, int dia, int mes, int anio, int activo);


int contadorVisualizacion()
{
    FILE *archi= fopen("visualizaciones/visualizaciones.bin", "rb");
    stVisualizacion v;
    int ultimoId = 0;
    if(archi != NULL)
    {
        fseek(archi, 0, SEEK_END);
        long bytes = ftell(archi);
        if(bytes > 0)
        {
            fseek(archi, -(long)sizeof(stVisualizacion), SEEK_END);
            fread(&v, sizeof(stVisualizacion), 1, archi);
            ultimoId = v.idVisualizacion;
        }
        fclose(archi);
    }
    return ultimoId + 1;
}

stVisualizacion crearVisualizacion(int idUsuario, int idContenido, int calificacion, int dia, int mes, int anio)
{
    stVisualizacion v;

    v.idVisualizacion=contadorVisualizacion();
    v.idUsuario = idUsuario;
    v.idContenido = idContenido;
    v.calificacion = calificacion;
    v.activo = 1;

    v.fechaAnio = anio;
    v.fechaMes = mes;
    v.fechaDia = dia;

    return v;
}

void cargarFechaAut(int *dia, int *mes, int *anio)
{
    time_t ahora;
    struct tm *infoTiempo; //puntero a la estructura tm dentro de la libreria.

    time(&ahora);  //guarda fechas y horas actuales del sistema
    infoTiempo = localtime(&ahora); //convierte a formato legible(dia, mes, anio, etc)

    *dia = infoTiempo->tm_mday; //dia del mes(1-31)
    *mes = infoTiempo->tm_mon+1; //mes + 1 porque arranca en 0
    *anio = infoTiempo->tm_year+1900; //anio + 1900 porque cuenta desde esa fecha;
}

///PROBLEMA: Cuando un usuario decide registrar que vio una película o serie,
///el sistema ->guarda cuándo la vio<- (fecha exacta) y qué calificación le dio en escala 1-10.
///TIENE QUE GUARDARSE LA FECHA AUTOMATICAMENTE. CREAR ESTRUCTURA DE FECHA PARA ASIGNAR?
///PERO TAMBIEN DICE: "Elige 'Registrar visualización' e ->ingresa fecha actual<- y calificación 9/10".
///ambas opciones estan bien entonces?

void cargarFechaManual(int *dia, int *mes, int *anio)
{
    int diaHoy, mesHoy, anioHoy;
    cargarFechaAut(&diaHoy, &mesHoy, &anioHoy);
    int flagTodoCorrecto = 0;

    printf("Escriba la fecha de visualizacion:\n");
    do{
        system("cls");
        printf("Dia: ");
        fflush(stdin);
        scanf("%i", dia);
        printf("\nMes: ");
        fflush(stdin);
        scanf("%i", mes);
        printf("\nAnio: ");
        fflush(stdin);
        scanf("%i", anio);
        if ((*anio>anioHoy) || (*anio < 2020)){
            printf("\nEl anio ingresado no es valido. Volviendo atras...");
        } else if (((*anio==anioHoy) && (*mes>mesHoy)) || ((*mes < 1) || (*mes > 12))){
            printf("\nEl mes ingresado no es valido. Volviendo atras...");
        } else if (((*anio==anioHoy) && (*mes==mesHoy) && (*dia>diaHoy)) || ((*dia > 31) || (*dia < 1))){
            printf("\nEl dia ingresado no es valido. Volviendo atras...");
        } else { flagTodoCorrecto=1; }
        Sleep(2000);
    }while (flagTodoCorrecto==0);
}

int cargarCalificacion()
{
    int calificacion;

    do
    {
        printf("\nIngrese una calificacion: (1-10)");
        fflush(stdin);
        scanf("%d", &calificacion);

        if(calificacion < 1 || calificacion > 10)
        {
            printf("\nCalificacion invalida");
        }
    }
    while(calificacion < 1 || calificacion > 10);

    return calificacion;
}

int modificarCalificacion(char archivo[], int idUsuario, int idContenido, int dia, int mes, int anio)
{
    FILE *archi = fopen(archivo, "rb+");
    stVisualizacion v;
    int encontrado = 0;
    if(archi!=NULL)
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idUsuario == idUsuario && v.idContenido == idContenido && v.activo == 1 && v.fechaDia == dia && v.fechaMes == mes && v.fechaAnio == anio)
            {
                printf("\nCalificacion actual: %d", v.calificacion);
                v.calificacion = cargarCalificacion();
                fseek(archi, -(long)sizeof(stVisualizacion), SEEK_CUR);
                fwrite(&v, sizeof(stVisualizacion), 1, archi);
                printf("\nCalificacion modificada correctamente");
                encontrado = 1;
                break;
            }
        }
        fclose(archi);
        if(!encontrado)
        {
            printf("\nNo se encontro una visualizacion con ese usuario y contenido");
        }
    }
    else
    {
        printf("\nNo se pudo abrir el archivo");
    }
}

int existeVisualizacion(char archivo[], int idUsuario, int idContenido, int dia, int mes, int anio)
{
    FILE *archi = fopen(archivo, "rb");
    stVisualizacion v;
    int encontrado = 0;
    if(archi!=NULL)
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi))
        {
            if(v.activo == 1 && v.idUsuario == idUsuario && v.idContenido == idContenido && v.fechaDia == dia && v.fechaMes == mes && v.fechaAnio == anio)
            {
                encontrado = 1;
                break;
            }
        }
        fclose(archi);
    }
    return encontrado;
}

void eliminarVisualizacion(char archivoVis[], char archivoCont[], int idVisualizacion)
{
    FILE *archi = fopen(archivoVis, "rb+");
    stVisualizacion v;
    stContenido c;
    int encontrado = 0;

    if(archi != NULL)
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idVisualizacion == idVisualizacion && v.activo == 1)
            {
                printf("\nVisualizacion encontrada.");
                c = encontrarContenidoId(v, archivoCont);

                mostrarVisualizacion(v, c);

                v.activo = 0; //marco como eliminada

                fseek(archi, -(long)sizeof(stVisualizacion), SEEK_CUR);
                fwrite(&v, sizeof(stVisualizacion), 1, archi);

                printf("\nVisualizacion eliminada correctamente.");
                encontrado = 1;
                break;
            }
        }
        if(!encontrado)
        {
            printf("\nNo se encontro una visualizacion activa con ese ID.");
        }
        fclose(archi);
    }
    else
    {
        printf("\nError al abrir el archivo.");
        Sleep(1000);
    }
}

///FUNCIONES DE ARRIBA SON TODAS ^^^ SON TODAS LAS QUE UTILIZO


///FUNCION DE "registrarVisualizacion", LA DE ABAJO. ES LA FUNCION CONTROLADORA, UTILIZA LA MAYORIA.

void registrarVisualizacion(char archivo[], int idUsuario, int idContenido)
{
    char opcion = 's';
    int dia, mes, anio, calificacion;
    int queHacerConLaFecha = elegirFechaVisualizacion();
    if (queHacerConLaFecha == 1){
        cargarFechaAut(&dia, &mes, &anio);
    } else {
        cargarFechaManual(&dia, &mes, &anio);
    }

    if(existeVisualizacion(archivo, idUsuario, idContenido, dia, mes, anio))
    {
        printf("\nYa existe una visualizacion activa del mismo dia para ese usuario y contenido.");
        printf("\nDesea actualizar la calificacion? (S/N):");
        fflush(stdin);
        scanf(" %c", &opcion);
        opcion = tolower(opcion);
        if(opcion == 's'){
            modificarCalificacion(archivo, idUsuario, idContenido, dia, mes, anio);
        } else {
            printf("\nNo se realizo ninguna modificacion.\n");
        }
    } else {
        calificacion = cargarCalificacion();
        stVisualizacion nueva = crearVisualizacion(idUsuario, idContenido, calificacion, dia, mes, anio);
        FILE *archi = fopen(archivo, "ab");
        if(archi!=NULL){
            fwrite(&nueva, sizeof(stVisualizacion), 1, archi);
            fclose(archi);
            printf("\nNueva visualizacion registrada correctamente.\n");
        }
        else
        {
            printf("\nError al abrir el archivo.\n");
        }
    }
}

///funcion auxiliar elegir fecha
int elegirFechaVisualizacion ()
{
    char continuar = 'c';
    while (continuar!='s' && continuar!='n'){
        printf("\nDesea usar la fecha de hoy para esta visualizacion? S o N: ");
        fflush(stdin);
        scanf(" %c", &continuar);
        continuar = tolower(continuar);
        if (continuar=='s'){
            system("cls");
            return 1;
        } else if (continuar=='n'){
            system("cls");
            return 2;
        } else {
            printf("\nOpcion incorrecta. Vuelva a intentarlo...");
            Sleep(2000);
            system("cls");
        }
    }
    return 1;
}

///ESTO CON EL ARREGLO DINAMICO
void registrarVisualizacionesPlural(stUsuario usuarioLogueado, char archivoVisualizacion[], char archivoContenido[], int** arregloDinamicoContVistosHoy, int* validos, int* total)
{
    int continueishon, pos;
    do {
        system("cls");
        chequearCuantosHayDeCadaUnoPlusImprimir(archivoContenido, *arregloDinamicoContVistosHoy, *validos);
        printf("Usted ha visto hoy %i contenidos de esta plataforma sin registrar. \nIngrese el ID del que desea registrar ahora, o presione 0:\n", *validos);
        fflush(stdin);
        scanf("%i", &continueishon);
        if (continueishon!=0){
            pos = buscarIDEnArregloDinamico(*arregloDinamicoContVistosHoy, *validos, continueishon);
            if (pos == -1){
                printf("\nNo se ha encontrado el ID en el arreglo de contenidos vistos hoy. Volviendo atras...\n");
                Sleep(2000);
            } else {
                registrarVisualizacion(archivoVisualizacion, usuarioLogueado.idUsuario, (*arregloDinamicoContVistosHoy)[pos]);
                eliminarElementoArregloDinamicoYaCargadoVisualizaciones(pos, arregloDinamicoContVistosHoy, validos);
                printf("\nCargado correctamente.\n");
                Sleep(2000);
            }
        }
        if (*validos == 0){
            printf("Ya no tiene mas contenidos por registrar. Volviendo atras...");
            Sleep(2000);
            continueishon=0;
        }
    }while(continueishon!=0);
    system("cls");
}

void eliminarElementoArregloDinamicoYaCargadoVisualizaciones(int posicionElementoCargado, int** arregloDinamicoContenidosVistos, int* validos)
{
    if (posicionElementoCargado != (*validos) -1){
        int auxInt = (*arregloDinamicoContenidosVistos)[posicionElementoCargado];
        (*arregloDinamicoContenidosVistos)[posicionElementoCargado] = (*arregloDinamicoContenidosVistos)[*validos-1];
    }
    (*validos)--;
    *arregloDinamicoContenidosVistos = (int*)realloc(*arregloDinamicoContenidosVistos, (*validos)*sizeof(int));
}

int buscarIDEnArregloDinamico(int* arreglo, int validos, int idBuscado)
{
    for (int i = 0; i < validos; i++) {
        if (arreglo[i] == idBuscado) {
            return i;
        }
    }
    return -1;
}


///FUNCIONES DE ABAJO SON PARA MOSTRAR SEGUN EL CASO QUE DESEE.

void mostrarVisualizacion(stVisualizacion v, stContenido c)
{
    printf("\n------------------------------------------------");
    printf("\nID visualizacion: %d", v.idVisualizacion);
    printf("\nUsuario ID: %d", v.idUsuario);
    printf("\nNombre Pelicula: %s", c.titulo);
    printf("\nContenidoID: %d", v.idContenido);
    printf("\nFecha: %.2d/%.2d/%.2d", v.fechaDia, v.fechaMes, v.fechaAnio);
    printf("\nCalificacion: %d", v.calificacion);
    printf("\nEstado: %s", v.activo ? "Activa" : "Eliminada");
    printf("\n------------------------------------------------");
}

stContenido encontrarContenidoId (stVisualizacion v, char nombreArchivoContenido[])
{
    FILE *archiCont=fopen(nombreArchivoContenido, "rb");
    stContenido auxContenido = {0};
    if(archiCont==NULL){
        printf("\nError leyendo archivo de contenido");
        auxContenido.idContenido=-1;
        return auxContenido;
    }
    while (fread(&auxContenido, sizeof(stContenido),1, archiCont)>0){
        if (v.idContenido==auxContenido.idContenido){
            fclose(archiCont);
            return auxContenido;
        }
    }
    fclose(archiCont);
    auxContenido.idContenido=-1;
    return auxContenido;
}

void mostrarArchivoVisualizaciones(char archivoVis[], char archivoCont[])
{
    FILE *archi = fopen(archivoVis, "rb");
    stVisualizacion v;
    stContenido c;

    if(archi == NULL)
    {
        printf("error al abrir el archivo");
        return;
    }
    else
    {
        while(fread(&v, sizeof (stVisualizacion), 1, archi) > 0)
        {
            c = encontrarContenidoId(v, archivoCont);
            mostrarVisualizacion(v, c);
        }
        fclose(archi);
    }
    printf("\n");
    system("pause");
}

int mostrarVisualizacionesActivas(char archivo[], stVisualizacion arr[])
{
    FILE *archi = fopen(archivo, "rb");
    stVisualizacion v;
    int i = 0;
    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        return 0;
    }
    else
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.activo == 1)
            {
                arr[i++] = v;
            }
        }
        fclose(archi);
        return i;
    }
}


void mostrarVisualizacionesEliminadas(char archivoVis[], char archivoCont[])
{
    FILE *archi = fopen(archivoVis, "rb");
    stVisualizacion v;
    stContenido c;
    int encontrado = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        return;
    }
    else
    {
        printf("\n=== VISUALIZACIONES ELIMINADAS ===\n");

        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.activo == 0)
            {
                c = encontrarContenidoId(v, archivoCont);
                mostrarVisualizacion(v, c);
                encontrado = 1;
            }
        }
        if(!encontrado)
        {
            printf("\nNo hay visualizaciones eliminadas.\n");
        }
        fclose(archi);
    }
    printf("\n");
    system("pause");
}

void ordenarYMostrarPorFecha(stVisualizacion arr[], char archivoCont[], int validos)
{
    stContenido c;
    for(int i = 0; i< validos - 1; i++)
    {
        for(int j = i + 1; j < validos; j++)
        {
            if((arr[i].fechaAnio < arr[j].fechaAnio) || (arr[i].fechaAnio == arr[j].fechaAnio && arr[i].fechaMes < arr[j].fechaMes) ||
                    (arr[i].fechaAnio == arr[j].fechaAnio && arr[i].fechaMes == arr[j].fechaMes && arr[i].fechaDia < arr[j].fechaDia))
            {

                stVisualizacion aux = arr[i];
                arr[i] = arr[j];
                arr[j] = aux;
            }
        }
    }
    system("cls");
    printf("\n=== VISUALIZACIONES ACTIVAS ORDENADAS POR FECHA ===\n");
    for(int i = 0; i < validos; i++)
    {
        c = encontrarContenidoId(arr[i], archivoCont);
        if (c.idContenido!=-1){
            mostrarVisualizacion(arr[i], c);
        }
    }
    puts("\n\n////////////////////////////////////////////////\n");
}

void mostrarVisualizacionesActivasOrdenadas(char archivoVis[], char archivoCont[])
{
    stVisualizacion arr[200];
    int validos = mostrarVisualizacionesActivas(archivoVis, arr);

    if(validos > 0)
    {
        ordenarYMostrarPorFecha(arr, archivoCont, validos);
    }
    else
    {
        printf("\nNo hay visualizaciones activas.\n");
    }
    system("pause");
}

int mostrarTodasLosUsuariosSegunContenido(char archivo[], int idContenido, stVisualizacion arr[])
{
    FILE *archi = fopen(archivo, "rb");
    stVisualizacion v;
    int encontrado = 0, i = 0;

    if(archi!=NULL)
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idContenido == idContenido && v.activo == 1)
            {
                arr[i++] = v;
                encontrado = 1;
            }
        }
        fclose(archi);
    }
    else
    {
        printf("\nError al abrir el archivo.");
    }

    if(!encontrado)
    {
        printf("\nNo se encontro ese ID contenido.");
    }

    return i;
}

void mostrarTodosLosUsuariosSegunContenidoOrdenado(char archivoVis[], char archivoCont[], int idContenido)
{
    stVisualizacion arr[200];
    int validos = mostrarTodasLosUsuariosSegunContenido(archivoVis, idContenido, arr);

    if(validos > 0)
    {
        ordenarYMostrarPorFecha(arr, archivoCont, validos);
    }
    else
    {
        printf("\nNo hay visualizaciones con ese ID contenido");
    }


}

int mostrarTodasLosContenidosSegunUsuario(char archivo[], int idUsuario, stVisualizacion arr[])
{
    FILE *archi = fopen(archivo, "rb");
    stVisualizacion v;
    int encontrado = 0, i = 0;

    if(archi!=NULL)
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idUsuario == idUsuario && v.activo == 1)
            {
                arr[i++] = v;
                encontrado = 1;
            }
        }
        fclose(archi);
    }
    else
    {
        printf("\nError al abrir el archivo.");
    }

    if(!encontrado)
    {
        printf("\nNo se encontro ese ID usuario.");
    }

    return i;
}

void mostrarTodosLosContenidosSegunUsuarioOrdenado(char archivoVis[], char archivoCont[], int idUsuario)
{
    stVisualizacion arr[200];
    int validos = mostrarTodasLosContenidosSegunUsuario(archivoVis, idUsuario, arr);

    if(validos > 0)
    {
        ordenarYMostrarPorFecha(arr, archivoCont, validos);
        system("pause");
    }
    else
    {
        printf("\nNo hay visualizaciones con ese ID usuario\n");
        system("pause");
    }
}

void registrarVisualizacionAdmin(char archivoVis[])
{
    int idUser, idCont;
    printf("\nIngrese un ID de usuario:");
    fflush(stdin);
    scanf("%d", &idUser);

    printf("\nIngrese ID contenido:");
    fflush(stdin);
    scanf("%d", &idCont);

    registrarVisualizacion(archivoVis, idUser, idCont);
}

void visualizacionFiltradaSuperEspecifico (char archivoVis[], char archivoCont[])
{
    int dia = -1, mes = -1, anio = -1, activo = 1;
    stVisualizacion *arr = NULL;
    int validos, idUsuario, idContenido, totalesCoincidencias;

    printf("\nIngrese ID usuario (-1 si no desea filtrar): ");
    scanf("%d", &idUsuario);
    printf("Ingrese ID contenido (-1 si no desea filtrar): ");
    scanf("%d", &idContenido);
    printf("Ingrese dia (-1 si no desea filtrar): ");
    scanf("%d", &dia);
    printf("Ingrese mes (-1 si no desea filtrar): ");
    scanf("%d", &mes);
    printf("Ingrese anio (-1 si no desea filtrar): ");
    scanf("%d", &anio);

    totalesCoincidencias = contarVisualizacionesFiltradas(archivoVis, idUsuario, idContenido, dia, mes, anio, activo);
    if(totalesCoincidencias > 0)
    {
        arr = (stVisualizacion*) malloc(totalesCoincidencias * sizeof(stVisualizacion));
        if(arr == NULL)
        {
            printf("\nError al reservar memoria.\n");
            system("pause");
            system("cls");
            return;
        }
    }else
    {
        printf("\nNo se encontraron visualizaciones con esos filtros.\n");
        system("pause");
        system("cls");
        return;
    }

    validos = mostrarVisualizacionesFiltradas(archivoVis, arr, idUsuario, idContenido, dia, mes, anio, activo);
    ordenarYMostrarPorFecha(arr, archivoCont, validos);
    free(arr);
    printf("\n");
    system("pause");
}

int contarVisualizacionesFiltradas(char archivo[], int idUsuario, int idContenido, int dia, int mes, int anio, int activo)
{
    FILE *archi = fopen(archivo, "rb");
    stVisualizacion v;
    int contador=0;
    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        return 0;
    }
    else
    {
        printf("\n=== RESULTADOS DE BUSQUEDA ===\n");
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if((v.idUsuario == idUsuario || idUsuario == -1) &&
                (v.idContenido == idContenido || idContenido == -1) &&
                (v.fechaDia == dia || dia == -1) &&
                (v.fechaMes == mes || mes == -1) &&
                (v.fechaAnio == anio || anio == -1) &&
                (v.activo == activo || activo == -1))
            {
                contador++;
            }
        }
        fclose(archi);
        return contador; //cantidad de visalizaciones encontradas
    }
}

int mostrarVisualizacionesFiltradas(char archivo[], stVisualizacion arr[], int idUsuario, int idContenido, int dia, int mes, int anio, int activo)
{
    FILE *archi = fopen(archivo, "rb");
    stVisualizacion v;
    int i = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        return 0;
    }
    else
    {
        printf("\n=== RESULTADOS DE BUSQUEDA ===\n");
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if((v.idUsuario == idUsuario || idUsuario == -1) &&
                (v.idContenido == idContenido || idContenido == -1) &&
                (v.fechaDia == dia || dia == -1) &&
                (v.fechaMes == mes || mes == -1) &&
                (v.fechaAnio == anio || anio == -1) &&
                (v.activo == activo || activo == -1))
            {
                arr[i++]=v;
            }
        }
        fclose(archi);
        return i; //cantidad de visalizaciones encontradas

    }
}

void visualizacionEliminarElegir (char archivoVisualizacion[], char archivoCont[])
{
    int idVis;
    printf("\nIngrese el ID de la visualizacion a eliminar");
    fflush(stdin);
    scanf("%d", &idVis);

    eliminarVisualizacion(archivoVisualizacion, archivoCont, idVis);
    printf("\n");
    system("pause");
}

void visualizacionVerPorIdContenidoElegirId (char archivoVisualizacion[], char archivoCont[])
{
    int idContenido;
    printf("\nCargue el ID contenido para ver los usuarios.");
    fflush(stdin);
    scanf("%d", &idContenido);

    mostrarTodosLosUsuariosSegunContenidoOrdenado(archivoVisualizacion, archivoCont, idContenido);
    system("pause");
}

void visualizacionVerPorIdUsuarioElegirId(char archivoVisualizacion[], char archivoCont[])
{
    int idUsuario;
    printf("\nCargue el ID usuario para ver los usuarios.");
    fflush(stdin);
    scanf("%d", &idUsuario);

    mostrarTodosLosContenidosSegunUsuarioOrdenado(archivoVisualizacion, archivoCont, idUsuario);
    system("pause");
}
