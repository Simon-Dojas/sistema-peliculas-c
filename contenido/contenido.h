#ifndef CONTENIDO_H_INCLUDED
#define CONTENIDO_H_INCLUDED
#include <stdio.h>
#include <windows.h>


/// Contenido
typedef struct {
    int idContenido;   // único y autoincremental
    char titulo[100];   // debe ser único
    char tipo[10];     // "pelicula" o "serie" (solo estas dos opciones)
    int anio;          // año de estreno
    char sinopsis[300]; // descripción del contenido
    int duracion;      // en minutos (solo para películas: 40-300)
    int estado;        // 0=finalizado, 1=en emisión (solo para series)
    int activo;        // 0 = eliminado (borrado lógico), 1 = activo
} stContenido;




///------------------ CARGA DE CONTENIDO -------------------
void agregarContenido(char archivo[]);
void cargarTitulo(stContenido *conte, char archivo[]);
int existeTitulo(char archivo[], char titulo[]);
void cargarTipo(stContenido *conte);
void cargarAnio(stContenido *conte);
void cargarDuracion(stContenido *conte);
void cargarSinopsis(stContenido *conte);

void cargarContenidoVisto(char archivo[], int opcionElegida, int* arregloDinUsuario, int *validos, int* total); ///usuario

///------------------EDITAR CONTENIDO -----------------------
void CualEditar(char archivo[]);
void siEsEncontrado(stContenido conte, FILE *archi);
void editarContenido(FILE *archi, stContenido *conte);
void MostrarUnContenido(stContenido *conte);
void cargarTituloEditado(char archivo[], stContenido *conte);
void cargarAnioEditado(char archivo[], stContenido *conte);
void cargarSinopsisEditado(char archivo[], stContenido *conte);
void cargarDuracionEditado(stContenido *conte);

///------------------ELIMINAR CONTENIDO -----------------------
int tieneVisualizacionesActivas(char archivoVisualizaciones[], int idContenido);
void eliminarContenido(char archivoContenido[]);
void eliminarPorID(FILE *archiContenido, char archivoVisualizaciones[], int id);
void eliminarPorTitulo(FILE *archiContenido, char archivoVisualizaciones[], char titulo[]);

///------------------BUSCAR CONTENIDO -----------------------
void buscarContenido(char archivo[]);

///------------------LISTA PELICULAS -----------------------
void mostrarPeliculas(char archivo[]);
void mostrarContenidoVistoPeliculas (char archivo[], int* arregloDinamicoHistorialVistos, int validos);

///------------------LISTA SERIES -----------------------
void mostrarSeries(char archivo[]);
void mostrarContenidoVistoSeries (char archivo[], int* arregloDinamicoHistorialVistos, int validos);

///------------------LISTA CONTENIDO -----------------------
void mostrarTodoContenido(char archivo[]);
void chequearCuantosHayDeCadaUnoPlusImprimir (char archivo[], int* arregloDinamicoContenidoVistoHoy, int validos);
void mostrarListarContenidoUsuario(char archivo[], int* arregloDinUsuario, int *validos, int *total);
///------------------LISTA TODO CONT -----------------------
void mostrarListarContenido(char archivo[]);
void manejoResultadoElegido (int** arregloDinUsuario, int idElegido, int *validos, int *total);
///------------------- UTILITARIOS -------------------
int contadorContenido(FILE *archivoContenido);
void mostrarLista(stContenido conte);
void previewContenidoElegido(int opcion, char archivo[]);


#endif // CONTENIDO_H_INCLUDED
