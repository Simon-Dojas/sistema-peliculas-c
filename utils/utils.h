#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED
#include <stdio.h>

///INICIO DE SESION
int menuInicioSesion(int *opcion);


///MISCELANEOS
void errorOpcionInvalida();
void accionCerrandoSesion();
void accionCerrandoTodo();
void accionVolviendoAtras();


///ADMIN
void menuRaizAdminPrint(int *opcionMenuAdmin);
void prMenuUsuariosAdmin(int *opcion);
void prMenuAdminContenido(int *seleccionar);
void prMenuReportesAdmin(int *opcionElegir);
void prMostrarContenidoTodo(int *opcion);


///USUARIO
void menuRaizUsuarioPrint(int *opcionMenuUsuario);
void listarContenidoUsuarioPrint(int *opcionMenuUsuario);
void prMenuReportesUsuario(int *opcion);

#endif // UTILS_H_INCLUDED
