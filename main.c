#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <strings.h>
#include <conio.h>

#include "usuarios/usuario.h"
#include "visualizaciones/visualizaciones.h"
#include "contenido/contenido.h"
#include "reportes/reportes.h"
#include "utils/utils.h"

void prMenuInicioSesion(int *opcion);
void prMenuRaizAdmin(int *opcionMenuAdmin);
void menuUsuariosAdmin(stUsuario usuarioLogeado);
void menuAdminContenido(void);
void menuVisualizaciones(void);
int menuReportes(stUsuario usuarioLogueado);
void prMenuVisualizacionesAdmin(int *opcionVis);
void visualizacionVerPorIdContenidoElegirId (char archivoVisualizacion[], char archivoCont[]);
int menuReportesUsuario(stUsuario usuarioLogueado);
void reporteTop5MasCalificadosDeUsuario(char archivoContenido[], char archivoVis[], stUsuario usuarioLogueado);


///main
int main()
{
    menuInicio();
    return 0;
}

///MENU LOGIN ----------------------------------------------------
void menuInicio()
{
    int opcion,flag=0;
    do  {
        prMenuInicioSesion(&opcion);
        switch(opcion)
        {
        case 1:
            inicioDeSecion();
            break;
        case 2:
            system("cls");
            flag=1;
            break;
        default:
            errorOpcionInvalida();
            break;
        }
    }while(flag==0);
}


///ADMIN ----------------------------------------------------------

///MENU RAIZ
void menuRaizAdmin(stUsuario usuarioLog)
{
    int opcion, flag=0;
    do {
        prMenuRaizAdmin(&opcion);
        switch (opcion){

        case 1:
            menuUsuariosAdmin(usuarioLog);
            break;
        case 2:
            menuAdminContenido();
            break;
        case 3:
            menuVisualizaciones();
            break;
        case 4:
            menuReportes(usuarioLog);
            break;
        case 5:
            accionCerrandoSesion();
            flag=1;
            break;
        case 6:
            accionCerrandoTodo();
            exit(0);
            break;
        default:
            errorOpcionInvalida();
            break;
        }
    } while (flag==0);
}

///USUARIOS (admin)
void menuUsuariosAdmin(stUsuario usuarioLogeado)
{
    int opcion,flag=0;
    while(flag==0)
    {
        prMenuUsuariosAdmin(&opcion);
        switch(opcion)
        {
        case 1:
            cargarUnUsuario();
            break;
        case 2:
            bajaUsuario(usuarioLogeado);
            break;
        case 3:
            editarUsuario(usuarioLogeado);
            break;
        case 4:
            buscarUsuarioGmail();
            break;
        case 5:
            listado();
            break;
        case 6:
            accionVolviendoAtras();
            flag=1;
            break;

        default:
            errorOpcionInvalida();
            break;
        }
    }
}

///VISUALIZACIONES (admin)
void menuVisualizaciones()
{
    int opcion;
    char archivoVis[] = "visualizaciones/visualizaciones.bin";
    char archivoCon[] = "contenido/contenido.bin";
    do{
        prMenuVisualizacionesAdmin(&opcion);
        switch(opcion)
        {
        case 1:
            registrarVisualizacionAdmin(archivoVis);
            break;
        case 2:
            mostrarArchivoVisualizaciones(archivoVis, archivoCon);
            break;
        case 3:
            mostrarVisualizacionesActivasOrdenadas(archivoVis, archivoCon);
            break;
        case 4:
            mostrarVisualizacionesEliminadas(archivoVis, archivoCon);
            break;
        case 5:
            visualizacionFiltradaSuperEspecifico(archivoVis, archivoCon);
            break;
        case 6:
            visualizacionEliminarElegir(archivoVis, archivoCon);
            break;
        case 7:
            visualizacionVerPorIdContenidoElegirId(archivoVis, archivoCon);
            break;
        case 8:
            visualizacionVerPorIdUsuarioElegirId(archivoVis, archivoCon);
            break;
        case 0:
            accionVolviendoAtras();
            break;

        default:
            errorOpcionInvalida();
        }
    }while(opcion != 0);
}

///CONTENIDO (admin)
void menuAdminContenido()
{
    char archivo[25]="contenido/contenido.bin";
    int seleccionar;
    int flag=0;
    do
    {
        prMenuAdminContenido(&seleccionar);
        switch(seleccionar)
        {
        case 1:
            agregarContenido(archivo);
            break;
        case 2:
            CualEditar(archivo);
            break;
        case 3:
            eliminarContenido(archivo);
            break;
        case 4:
            buscarContenido(archivo);
            break;
        case 5:
            mostrarListarContenido(archivo);
            break;
        case 6:
            accionVolviendoAtras();
            flag=1;
            break;

        default:
            errorOpcionInvalida();
            break;
        }
    }
    while(flag==0);
}

///REPORTES (admin)
int menuReportes(stUsuario usuarioLogueado)
{
    int opcion, anio, estado, idUsuario;
    char archivoContenido[] = "contenido/contenido.bin";
    char archivoUsuarios[]  = "usuarios/usuario.bin";
    char archivoVis[] = "visualizaciones/visualizaciones.bin";

    do{
        prMenuReportesAdmin(&opcion);
        switch(opcion)
        {
        case 1:
            rprtIngreseAnio(archivoContenido, archivoVis);
            break;
        case 2:
            rprtIngreseEstado(archivoContenido, archivoVis);
            break;
        case 3:
            rptrContenidoVioUsuarioId(archivoContenido, archivoVis);
            break;
        case 4:
            reportePromedioCalificaciones(archivoContenido, archivoVis);
            break;
        case 5:
            reporteTop5MasCalificados(archivoContenido, archivoVis);
            break;
        case 6:
            reporteUsuariosConCantidadVisualizaciones(archivoUsuarios, archivoVis);
            break;
        case 7:
            reporteContenidoSinVisualizaciones(archivoContenido, archivoVis);
            break;
        case 8:
            reporteEstadisticasPorTipo(archivoContenido, archivoVis);
            break;
        case 0:
            accionVolviendoAtras();
            break;
        default:
            errorOpcionInvalida();
        }
    } while(opcion != 0);

    return 0;
}



///USER ----------------------------------------------------------

///MENU RAIZ
void menuRaizUsuario(stUsuario usuarioLog)
{
    int* arregloDinUsuario = (int*)malloc(sizeof(int)*5);
    int total = 5, validos=0;
    int opcion, flag=0;
    char archivoCont[25]="contenido/contenido.bin";
    char archivoVis[] = "visualizaciones/visualizaciones.bin";

    if (arregloDinUsuario==NULL){
        printf("Error al reservar memoria para el contenido visto por el usuario");
        exit(0);
    }

    do {
        menuRaizUsuarioPrint(&opcion);
        switch (opcion){
        case 1:
            mostrarListarContenidoUsuario(archivoCont, arregloDinUsuario, &validos, &total);
            break;
        case 2:
            chequeoRegistrarVisualPlural(usuarioLog, archivoVis, archivoCont, &arregloDinUsuario, &validos, &total);
            break;
        case 3:
            menuReportesUsuario(usuarioLog);
            break;
        case 4:
            accionCerrandoSesion();
            flag=1;
            break;
        case 5:
            accionCerrandoTodo();
            exit(0);
            break;

        default:
            errorOpcionInvalida();
            break;
        }
    } while (flag==0);
}



///REPORTES (usuario logueado)
int menuReportesUsuario(stUsuario usuarioLogueado)
{
    int opcion;
    char archivoContenido[] = "contenido/contenido.bin";
    char archivoUsuarios[]  = "usuarios/usuario.bin";
    char archivoVis[] = "visualizaciones/visualizaciones.bin";
    do{
        prMenuReportesUsuario(&opcion);
        switch(opcion){
        case 1:
            contenidoQueVioElUsuario(archivoContenido, archivoVis, usuarioLogueado.idUsuario);
            break;
        case 2:
            reportePromedioCalificacionesUsuario(archivoContenido, archivoVis, usuarioLogueado);
            break;
        case 3:
            reporteTop5MasCalificadosDeUsuario(archivoContenido, archivoVis, usuarioLogueado);
            break;
        case 4:
            accionVolviendoAtras();
            break;
        default:
            errorOpcionInvalida();
        }
    }while(opcion!=4);
}

///GENERAL (mutuas para usuario y para admin)

void mostrarListarContenido(char archivo[])
{
    int option;
    int flag=0;
    do{
        prMostrarContenidoTodo(&option);
        switch(option)
        {
            case 1:
                mostrarPeliculas(archivo);
                break;
            case 2:
                mostrarSeries(archivo);
                break;
            case 3:
                mostrarTodoContenido(archivo);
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

