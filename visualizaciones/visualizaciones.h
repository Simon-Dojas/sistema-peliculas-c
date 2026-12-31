#ifndef VISUALIZACIONES_H_INCLUDED
#define VISUALIZACIONES_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "../usuarios/usuario.h"
#include "../contenido/contenido.h"


typedef struct
{
    int idVisualizacion; // único y autoincremental
    int idUsuario;     // referencia a stUsuario (FK)
    int idContenido;   // referencia a stContenido (FK)
    int fechaDia;      // día de la visualización (1-31)
    int fechaMes;      // mes de la visualización (1-12)
    int fechaAnio;     // año de la visualización
    int calificacion;  // 1 a 10 (escala de calificación)
    int activo;        // 0 = eliminado (borrado lógico), 1 = activo
} stVisualizacion;

int contadorVisualizacion();
stVisualizacion crearVisualizacion(int idUsuario, int idContenido, int calificacion, int dia, int mes, int anio);
void cargarFechaAut(int *dia, int *mes, int *anio);
void cargarFechaManual(int *dia, int *mes, int *anio);
int elegirFechaVisualizacion ();
int cargarCalificacion();
int modificarCalificacion(char archivo[], int idUsuario, int idContenido, int dia, int mes, int anio);
int existeVisualizacion(char archivo[], int idUsuario, int idContenido, int dia, int mes, int anio); ///devuelve 1 si todos lo del if() coincide, si no devuelve 0.
stContenido encontrarContenidoId (stVisualizacion v, char nombreArchivoContenido[]);

///FUNCION MAS IMPORTANTE, UTILIZA TODAS. MENOS LAS DE MOSTRAR.
void registrarVisualizacion(char archivo[], int idUsuario, int idContenido);

///FUNCION REGISTRAR VISUALIZACION PERO PARA USUARIOS QUE VIERON MAS DE UNA COSA SIN REGISTRAR
void registrarVisualizacionesPlural(stUsuario usuarioLogueado, char archivoVisualizacion[], char archivoContenido[], int** arregloDinamicoContVistosHoy, int* validos, int* total);

///FUNCIONES PARA MOSTRAR USUARIO COMUN
void mostrarVisualizacion(stVisualizacion v, stContenido c);
void mostrarArchivoVisualizaciones(char archivoVis[], char archivoCont[]); ///muestra todas
void mostrarVisualizacionesActivasOrdenadas(char archivoVis[], char archivoCont[]); ///funcion que tiene adentro la funcion: "ordenarYMostrarPorFecha"

///ordena por fecha las visualizaciones.
void mostrarVisualizacionesEliminadas(char archivoVis[], char archivoCont[]); ///le paso el arr[] con los datos y los ordena segun la fecha de carga


///ADMIN
void eliminarVisualizacion(char archivoVis[], char archivoCont[], int idVisualizacion);
int mostrarVisualizacionesFiltradas(char archivo[], stVisualizacion arr[], int idUsuario, int idContenido, int dia, int mes, int anio, int activo);
void mostrarVisualizacionesEliminadas(char archivoVis[], char archivoCont[]); ///solo activas == 0
int mostrarVisualizacionesActivas(char archivo[], stVisualizacion arr[]); ///solo las activas == 1
void registrarVisualizacionAdmin(char archivoVis[]);
void visualizacionFiltradaSuperEspecifico (char archivoVis[], char archivoCont[]);
void visualizacionEliminarElegir (char archivoVisualizacion[], char archivoCont[]);
void visualizacionVerPorIdElegirId (char archivoVisualizacion[], char archivoCont[]);
void visualizacionVerPorIdUsuarioElegirId(char archivoVisualizacion[], char archivoCont[]);

///USUARIO
void eliminarElementoArregloDinamicoYaCargadoVisualizaciones(int posicionElementoCargado, int** arregloDinamicoContenidosVistos, int* validos);


///piden idContenido y activo == 1 y muestra, las ordena mediante la funcion: "ordenarYMostrarPorFecha"
int mostrarTodasLosUsuariosSegunContenido(char archivo[], int idContenido, stVisualizacion arr[]);
void mostrarTodosLosUsuariosSegunContenidoOrdenado(char archivoVis[], char archivoCont[], int idContenido);

///piden idUsuario y activo == 1 y muestra, las ordena mediante la funcion: "ordenarYMostrarPorFecha"
int mostrarTodasLosContenidosSegunUsuario(char archivo[], int idUsuario, stVisualizacion arr[]);
void mostrarTodosLosContenidosSegunUsuarioOrdenado(char archivoVis[], char archivoCont[], int idUsuario);



#endif // VISUALIZACIONES_H_INCLUDED
