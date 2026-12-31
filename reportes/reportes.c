#include "reportes.h"

///FUNCIONES GENERAL
void reportePeliculasPorAnio(char archivoContenido[], char archivoVis[], int anio)
{
    FILE *archi = fopen(archivoContenido, "rb");
    stContenido c;
    int encontrado = 0;
    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    else
    {
        printf("\n====== Peliculas por anio ======");
        while(fread(&c, sizeof(stContenido), 1, archi) == 1)
        {
            if(c.activo == 1 && strcmpi(c.tipo, "pelicula") == 0 && c.anio == anio)
            {
                encontrado = 1;
                printf("\nTitulo: %s", c.titulo);
                printf("\nDuracion: %d minutos", c.duracion);
                float prom = promedioCalificacion(archivoVis, c.idContenido);
                if(prom > 0)
                {
                    printf("\nPromedio de calificacion: %.2f", prom);
                }
                else
                {
                    printf("\nSin visualizaciones");
                }
            }
        }
        if(!encontrado)
        {
            printf("\nNo hay peliculas activas de este anio.");
        }
        fclose(archi);
    }
}

void seriesActivasConEstadoYPromedio(char archivoContenido[], char archivoVis[], int estado)
{
    FILE *archi = fopen(archivoContenido, "rb");
    stContenido c;
    int encontrado = 0;
    if(archi == NULL){
        printf("\nError al abrir el archivo.");
        return;
    }else{
        printf("\n====== Series por estado ======");
        while(fread(&c, sizeof(stContenido), 1, archi) == 1){
            if(c.activo == 1 && strcmpi(c.tipo, "serie") == 0 && c.estado == estado){
                encontrado = 1;
                printf("\nTitulo: %s", c.titulo);
                printf("\nEstado: %d", c.estado);
                float prom = promedioCalificacion(archivoVis, c.idContenido);
                if(prom > 0){
                    printf("\nPromedio de calificacion: %.2f", prom);
                }else{
                    printf("\nSin visualizaciones");
                }
                printf("\n");
            }
        }
        if(!encontrado){
            printf("\nNo hay series activas de ese estado.");
        }
        fclose(archi);
    }
}

void reporteUsuariosConCantidadVisualizaciones(char archivoUsuarios[], char archivoVis[])
{
    system("cls");
    FILE *archi = fopen(archivoUsuarios, "rb");
    stUsuario u;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    else
    {
        printf("\n======= VISUALIZACIONES POR USUARIO =======\n");

        while(fread(&u, sizeof(stUsuario), 1, archi) == 1)
        {
            if(u.activo == 1)
            {
                int cant = contarVisualizacionesDeUsuario(archivoVis, u.idUsuario);

                printf("\nUsuario: %s (%s)", u.nombre, u.email);
                printf("\nVisualizaciones: %d", cant);
                printf("\n------------------------------------");
            }
        }
        fclose(archi);
    }
    system("pause");
    system("cls");
}




void mostrarContenidoConVisualizacion(stContenido c, stVisualizacion v)
{
    printf("\n-----------------------------------");
    printf("\nTitulo: %s", c.titulo);
    printf("\nTipo: %s", c.tipo);
    printf("\nAnio: %d", c.anio);
    printf("\nDuracion: %d min", c.duracion);

    printf("\nCalificacion: %d", v.calificacion);
    printf("\nFecha vista: %02d/%02d/%04d", v.fechaDia, v.fechaMes, v.fechaAnio);

    printf("\n-----------------------------------\n");
}

//verificar si item es admin o usuario
void chequeoRolUsuarioLogueado (stUsuario usuarioLogueado, int *v, char archivoVis[], stContenido c, stContenido cont[], float prom[])
{
    float p;
    if (strcmpi(usuarioLogueado.rol, "admin")==0){
        p = promedioCalificacion(archivoVis, c.idContenido);
        if(p > 0){
            cont[*v] = c;
            prom[*v] = p;
            (*v)++;
        }
    } else {
        p = promedioCalificacionUsuario(archivoVis, c.idContenido, usuarioLogueado.idUsuario);
        if(p > 0){
            cont[*v] = c;
            prom[*v] = p;
            (*v)++;
        }
    }
}

void ordenarPromedio(stContenido cont[], float prom[], int v)
{
    for(int i = 0; i < v-1; i++)
    {
        for(int j = i + 1; j<v; j++)
        {
            if(prom[j]>prom[i])
            {
                float auxP = prom[i];
                prom[i] = prom[j];
                prom[j] = auxP;

                stContenido auxC = cont[i];
                cont[i] = cont[j];
                cont[j] = auxC;
            }
            else if(prom[j] == prom[i] && cont[j].idContenido < cont[i].idContenido)
            {
                float auxP = prom[i];
                prom[i] = prom[j];
                prom[j] = auxP;

                stContenido auxC = cont[i];
                cont[i] = cont[j];
                cont[j] = auxC;
            }
        }
    }
}



int contarCantidadContenidoConCalificaciones(char archivoContenido[], char archivoVis[])
{
    int contador=0;
    stContenido auxContenido;
    stVisualizacion auxVisualiz;
    FILE *archiContenido=fopen(archivoContenido, "rb");
    FILE *archiVis=fopen(archivoVis, "rb");

    if (archiContenido==NULL || archiVis == NULL){
        printf("Ocurrio un error abriendo el archivo. Volviendo atras...");
        Sleep(2);
        return 0;
    }
    while (fread(&auxContenido, sizeof(stContenido), 1, archiContenido)>0){
        if ((auxContenido.activo==1) && (tieneVisualizaciones(archiVis, auxContenido.idContenido)==1)){
            contador++;
        }
    }
    fclose(archiContenido);
    fclose(archiVis);
    return contador;
}

int tieneVisualizaciones(FILE* archiVis, int idContenido)
{
    stVisualizacion v;
    fseek(archiVis, 0, SEEK_SET);
    while(fread(&v, sizeof(stVisualizacion), 1, archiVis) == 1)
    {
        if(v.idContenido == idContenido && v.activo == 1)
        {
            return 1;
        }
    }
    return 0;
}

void ordenarPorTituloAscendente(stContenido cont[], int v)
{
    for(int i = 0; i <v - 1; i++)
    {
        for(int j = i + 1; j < v; j++)
        {
            if(strcmpi(cont[j].titulo, cont[i].titulo) < 0)
            {
                stContenido aux = cont[i];
                cont[i] = cont[j];
                cont[j] = aux;
            }
        }
    }
}

void mostrarReporteContenidoSinVis(stContenido contenido)
{
    printf("\n-------------------------------------");
    printf("\nTitulo: %s", contenido.titulo);
    printf("\nTipo: %s", contenido.tipo);
    printf("\nAnio: %d", contenido.anio);
    printf("\nDuracion: %d", contenido.duracion);
    printf("\n-------------------------------------\n");
}

void reporteContenidoSinVisualizaciones(char archivoContenido[], char archivoVis[])
{
    system("cls");
    stContenido auxContenido;
    stVisualizacion auxVisualiz;
    FILE *archiContenido=fopen(archivoContenido, "rb");
    FILE *archiVis=fopen(archivoVis, "rb");

    if (archiContenido==NULL || archiVis == NULL){
        printf("Ocurrio un error abriendo el archivo. Volviendo atras...");
        Sleep(2);
        return;
    }
    printf("\n======== CONTENIDOS SIN VISUALIZACIONES ========\n");
    while (fread(&auxContenido, sizeof(stContenido), 1, archiContenido)>0){
        if ((auxContenido.activo==1) && (tieneVisualizaciones(archiVis, auxContenido.idContenido)==0)){
            mostrarReporteContenidoSinVis(auxContenido);
        }
    }
    fclose(archiContenido);
    fclose(archiVis);
    system("pause");
    system("cls");
}

void contarPorTipo(char archivoContenido[], int *pelis, int *series)
{
    FILE *archi = fopen(archivoContenido, "rb");
    stContenido c;

    *pelis = 0;
    *series = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    else
    {

        while(fread(&c, sizeof(stContenido), 1, archi) == 1)
        {
            if(c.activo == 1)
            {
                if(strcmpi(c.tipo, "pelicula") == 0)
                {
                    (*pelis)++;
                }
                else if(strcmpi(c.tipo, "serie") == 0)
                {
                    (*series)++;
                }
            }
        }
        fclose(archi);
    }
}


float promedioPorTipo(char archivoContenido[], char archivoVis[], char tipo[])
{
    system("cls");
    FILE *archi = fopen(archivoContenido, "rb");
    stContenido c;
    int cant = 0;
    float suma = 0;

    if(archi == NULL){
        printf("\nError al abrir archivo.");
        return 0;
    }else{
        while(fread(&c, sizeof(stContenido), 1, archi) == 1){
            if(c.activo == 1 && strcmpi(c.tipo, tipo) == 0){
                float p = promedioCalificacion(archivoVis, c.idContenido);
                if(p > 0){
                    suma += p;
                    cant++;
                }
            }
        }
        fclose(archi);
    }
    if(cant > 0){
        return suma / cant;
    }else{
        return 0;
    }
}

void reporteEstadisticasPorTipo(char archivoContenido[], char archivoVis[])
{
    int peliculas = 0, series = 0;

    contarPorTipo(archivoContenido, &peliculas, &series);

    float promP = promedioPorTipo(archivoContenido, archivoVis, "pelicula");
    float promS = promedioPorTipo(archivoContenido, archivoVis, "serie");

    printf("\n======= ESTADiSTICAS POR TIPO =======");

    printf("\nCantidad de peliculas: %d", peliculas);
    printf("\nCantidad de series: %d", series);

    printf("\nPromedio calificaciones de peliculas: %.2f", promP);
    printf("\nPromedio calificaciones de series: %.2f", promS);

    printf("\n=====================================\n");

    system("pause");
    system("cls");
}





///FUNCIONES ADMIN

float promedioCalificacion(char archivoVis[], int idContenido)
{
    FILE *archi = fopen(archivoVis, "rb");
    stVisualizacion v;
    int suma = 0, cant = 0;
    float promedio;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return 0;
    }
    else
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idContenido == idContenido && v.activo == 1)
            {
                suma += v.calificacion;
                cant++;
            }
        }
        fclose(archi);
    }
    if(cant == 0)
    {
        return 0;
    }
    promedio = (float)suma/cant;
    return promedio;
}

int cargarContenidosConPromedioAdmin(char archivoContenido[], char archivoVis[], stContenido cont[], float prom[], int validos)
{
    FILE *archi=fopen(archivoContenido,"rb");
    stContenido c;
    int v = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return 0;
    }
    else
    {
        while(v < validos && fread(&c, sizeof(stContenido), 1, archi) == 1)
        {
            if(c.activo==1)
            {
                float p = promedioCalificacion(archivoVis, c.idContenido);
                if(p > 0)
                {
                    cont[v] = c;
                    prom[v] = p;
                    v++;
                }
            }
        }
        fclose(archi);
        return v;
    }
}

void mostrarReportePromedio(stContenido cont[], float prom[], int v)
{
    printf("\n=== PROMEDIO DE CALIFICACIONES POR CONTENIDO ===");

    for(int i = 0; i < v; i++)
    {

        printf("\n-------------------------------");
        printf("\nTitulo: %s", cont[i].titulo);
        printf("\nTipo: %s", cont[i].tipo);
        printf("\nPromedio: %.2f", prom[i]);

    }
    printf("\n-------------------------------\n");
}

void reporteTop5MasCalificados(char archivoContenido[], char archivoVis[])
{
    system("cls");
    int cantidadVis=contarCantidadContenidoConCalificaciones(archivoContenido, archivoVis);
    stContenido* contenidos = (stContenido*)malloc(sizeof(stContenido)*cantidadVis);
    float* promedios = (float*)malloc(sizeof(float)*cantidadVis);
    int v = cargarContenidosConPromedioAdmin(archivoContenido, archivoVis, contenidos, promedios, cantidadVis);
    if(v == 0){
        printf("\nNo hay contenidos con visualizaciones");
        return;
    }else{
        ordenarPromedio(contenidos, promedios, v);
        int limite = (v < 5) ? v : 5;
        printf("\n=========== TOP %d CONTENIDOS MÁS CALIFICADOS ===========\n", limite);
        for(int i = 0; i<limite; i++)
        {
            printf("\n-----------------------------------");
            printf("\nTitulo: %s", contenidos[i].titulo);
            printf("\nTipo: %s", contenidos[i].tipo);
            printf("\nPromedio: %.2f", promedios[i]);
        }
        printf("\n-----------------------------------\n");
    }
    system("pause");
    system("cls");
    free(contenidos);
    free(promedios);
}

void reportePromedioCalificaciones(char archivoContenido[], char archivoVis[])
{
    system("cls");
    int cantidadVis=contarCantidadContenidoConCalificaciones(archivoContenido, archivoVis);

    stContenido* contenidos = (stContenido*)malloc(sizeof(stContenido)*cantidadVis);
    float* promedios = (float*)malloc(sizeof(float)*cantidadVis);


    int v = cargarContenidosConPromedioAdmin(archivoContenido, archivoVis, contenidos, promedios, cantidadVis);

    ordenarPromedio(contenidos, promedios, v);
    mostrarReportePromedio(contenidos, promedios, v);
    system("pause");
    system("cls");
    free(contenidos);
    free(promedios);
}





///FUNCIONES USUARIO

float promedioCalificacionUsuario(char archivoVis[], int idContenido, int idUser)
{
    FILE *archi = fopen(archivoVis, "rb");
    stVisualizacion v;
    int suma = 0, cant = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return 0;
    }
    else
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idContenido == idContenido && v.activo == 1 && v.idUsuario == idUser)
            {
                suma += v.calificacion;
                cant++;
            }
        }
        fclose(archi);
    }
    if(cant == 0)
    {
        return 0;
    }

    return (float)suma / cant;
}

void contenidoQueVioElUsuario(char archivoContenido[], char archivoVis[], int idUsuario)
{
    FILE *archiC = fopen(archivoContenido, "rb");
    FILE *archiV = fopen(archivoVis, "rb");
    stVisualizacion v;
    stContenido c;
    int encontrado = 0;

    if(archiC == NULL || archiV == NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    else
    {

        printf("\n=========== CONTENIDO QUE HA VISTO EL USUARIO ===========\n");
        while(fread(&v, sizeof(stVisualizacion), 1, archiV) == 1)
        {
            if(v.idUsuario == idUsuario && v.activo == 1)
            {
                encontrado = 1;
                fseek(archiC, 0, SEEK_SET);
                while(fread(&c, sizeof(stContenido), 1, archiC) == 1)
                {
                    if(c.idContenido == v.idContenido && c.activo == 1)
                    {
                        mostrarContenidoConVisualizacion(c, v);
                        break;
                    }
                }
            }
        }
        if(!encontrado)
        {
            printf("\nEl usuario no tiene visualizaciones activas.");
        }
        fclose(archiC);
        fclose(archiV);
    }
    printf("\n");
    system("pause");
}

int cargarContenidosConPromedioUsuario(char archivoContenido[], char archivoVis[], stContenido cont[], float prom[], int validos, stUsuario usuarioLog)
{
    FILE *archi=fopen(archivoContenido,"rb");
    stContenido c;
    int v = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return 0;
    }
    else
    {
        while(v < validos && fread(&c, sizeof(stContenido), 1, archi) == 1)
        {
            if(c.activo==1)
            {
                chequeoRolUsuarioLogueado(usuarioLog, &v, archivoVis, c, cont, prom);
                }
        }
        fclose(archi);
        return v;
    }
}

void reportePromedioCalificacionesUsuario(char archivoContenido[], char archivoVis[], stUsuario usuarioLogueado)
{
    system("cls");
    int cantidadVis=contarCantidadContenidoConCalificaciones(archivoContenido, archivoVis);

    stContenido* contenidos = (stContenido*)malloc(sizeof(stContenido)*cantidadVis);
    float* promedios = (float*)malloc(sizeof(float)*cantidadVis);


    int v = cargarContenidosConPromedioUsuario(archivoContenido, archivoVis, contenidos, promedios, cantidadVis, usuarioLogueado);

    ordenarPromedio(contenidos, promedios, v);
    mostrarReportePromedio(contenidos, promedios, v);
    free(contenidos);
    free(promedios);
    system("pause");
    system("cls");
}

void reporteTop5MasCalificadosDeUsuario(char archivoContenido[], char archivoVis[], stUsuario usuarioLogueado)
{
    system("cls");
    int cantidadVis=contarCantidadContenidoConCalificaciones(archivoContenido, archivoVis);
    stContenido* contenidos = (stContenido*)malloc(sizeof(stContenido)*cantidadVis);
    float* promedios = (float*)malloc(sizeof(float)*cantidadVis);
    int v = cargarContenidosConPromedioUsuario(archivoContenido, archivoVis, contenidos, promedios, cantidadVis, usuarioLogueado);
    if(v == 0){
        printf("\nNo hay contenidos con visualizaciones");
        Sleep(2);
        return;
    }else{
        ordenarPromedio(contenidos, promedios, v);
        int limite = (v < 5) ? v : 5; //operdor ternario que explico el profe
        printf("\n=========== TOP %d CONTENIDOS MÁS CALIFICADOS ===========\n", limite);
        for(int i = 0; i<limite; i++){
            printf("\n-----------------------------------");
            printf("\nTitulo: %s", contenidos[i].titulo);
            printf("\nTipo: %s", contenidos[i].tipo);
            printf("\nPromedio: %.2f", promedios[i]);
        }
        printf("\n-----------------------------------\n");
    }
    free(contenidos);
    free(promedios);
    system("pause");
    system("cls");
}

int contarVisualizacionesDeUsuario(char archivoVis[], int idUsuario)
{
    FILE *archi = fopen(archivoVis, "rb");
    stVisualizacion v;
    int cant = 0;

    if(archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return 0;
    }
    else
    {
        while(fread(&v, sizeof(stVisualizacion), 1, archi) == 1)
        {
            if(v.idUsuario == idUsuario && v.activo == 1)
            {
                cant++;
            }
        }
        fclose(archi);
    }
    return cant;
}

///auxiliares

void rprtIngreseAnio(char archivoContenido[], char archivoVis[])
{
    int anio;
    printf("\nIngrese anio: ");
    scanf("%d", &anio);
    system("cls");
    reportePeliculasPorAnio(archivoContenido, archivoVis, anio);
    fflush(stdin);
    printf("\n\n");
    system("pause");
}

void rprtIngreseEstado (char archivoContenido[], char archivoVis[])
{
    int estado;
    printf("\nEstado (0 = finalizada, 1 = en curso): ");
    scanf("%d", &estado);
    system("cls");
    seriesActivasConEstadoYPromedio(archivoContenido, archivoVis, estado);
    fflush(stdin);
    printf("\n\n");
    system("pause");
}

void rptrContenidoVioUsuarioId (char archivoContenido[], char archivoVis[])
{
    int idUsuario;
    printf("\nIngrese ID de usuario: ");
    scanf("%d", &idUsuario);
    system("cls");
    contenidoQueVioElUsuario(archivoContenido, archivoVis, idUsuario);
}
