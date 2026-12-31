#ifndef REPORTES_H_INCLUDED
#define REPORTES_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../usuarios/usuario.h"
#include "../contenido/contenido.h"
#include "../visualizaciones/visualizaciones.h"

float promedioCalificacion(char archivoVis[], int idContenido);
void reportePeliculasPorAnio(char archivoContenido[], char archivoVis[], int anio);
void seriesActivasConEstadoYPromedio(char archivoContenido[], char archivoVis[], int estado);
void mostrarContenidoConVisualizacion(stContenido c, stVisualizacion v);
void contenidoQueVioElUsuario(char archivoContenido[], char archivoVis[], int idUsuario);

///admin
int cargarContenidosConPromedioAdmin(char archivoContenido[], char archivoVis[], stContenido cont[], float prom[], int dim);
void ordenarPromedio(stContenido cont[], float prom[], int v);
void mostrarReportePromedio(stContenido cont[], float prom[], int v);
void reportePromedioCalificaciones(char archivoContenido[], char archivoVis[]);
void reporteTop5MasCalificados(char archivoContenido[], char archivoVis[]);
int contarVisualizacionesDeUsuario(char archivoVis[], int idUsuario);
void reporteUsuariosConCantidadVisualizaciones(char archivoUsuarios[], char archivoVis[]);
int tieneVisualizaciones(FILE* archiVis, int idContenido);
int cargarContenidosSinVisualizaciones(char archivoContenido[], char archivoVis[], stContenido cont[], int dimension);
void ordenarPorTituloAscendente(stContenido cont[], int v);
void mostrarReporteContenidoSinVis(stContenido contenido);
void reporteContenidoSinVisualizaciones(char archivoContenido[], char archivoVis[]);
void contarPorTipo(char archivoContenido[], int *pelis, int *series);
float promedioPorTipo(char archivoContenido[], char archivoVis[], char tipo[]);
void reporteEstadisticasPorTipo(char archivoContenido[], char archivoVis[]);
int contarCantidadContenidoConCalificaciones(char archivoContenido[], char archivoVis[]);
///usuario
void chequeoRolUsuarioLogueado (stUsuario usuarioLogueado, int *v, char archivoVis[], stContenido c, stContenido cont[], float prom[]);
float promedioCalificacionUsuario(char archivoVis[], int idContenido, int idUser);
int cargarContenidosConPromedioUsuario(char archivoContenido[], char archivoVis[], stContenido cont[], float prom[], int validos, stUsuario usuarioLog);
void reportePromedioCalificacionesUsuario(char archivoContenido[], char archivoVis[], stUsuario usuarioLogueado);
///auxiliares
void rprtIngreseAnio(char archivoContenido[], char archivoVis[]);
void rprtIngreseEstado (char archivoContenido[], char archivoVis[]);
void rptrContenidoVioUsuarioId (char archivoContenido[], char archivoVis[]);

#endif // REPORTES_H_INCLUDED
