#ifndef USUARIO_H_INCLUDED
#define USUARIO_H_INCLUDED

#include <stdio.h>
#include <string.h>
#include <windows.h>

#define DIM 60



/// Usuario
typedef struct {
    int idUsuario;     // �nico y autoincremental
    char nombre[50];   // nombre completo del usuario
    char email[60];    // debe ser �nico, se usa para login
    char contrasenia[30]; // contrase�a (m�nimo 6 caracteres)
    char rol[15];      // "administrador" o "comun" (solo estas dos)
    int activo;        // 0 = eliminado (borrado l�gico), 1 = activo
} stUsuario;

///cargar usuario
void cargarUnUsuario();
int idUsuario();
void verificarNombre(char nombre[DIM]);
void verificarContraseniaUsuario(char contrasenia[DIM]);
void noMostrarContraseniaYcargar(char contrasenia[DIM]);
void verificarRolUsuario(char rol[DIM]);
void verificarGmail(char gmail[DIM]);

///dar de baja usuario
void bajaUsuario(stUsuario usuarioLogeado);
int contarUsuarios(FILE *archi);
void darDeBaja(FILE *archi,int *flag,int id);

///editar usuario
void editarUsuario(stUsuario usuarioLogeado);
int verificarId(FILE *archi,int id);
void mostrarUsuarioSinContrasenia(FILE *archi,stUsuario usuarios,int id);
void menuEditarUsuario(FILE *archi,stUsuario *editar,int id);
void editarUsuarioNombre(stUsuario *editar,int id);
void editarUsuarioEmail(stUsuario *editar,int id);
void editarUsuarioContrasenia(stUsuario *editar,int id);
void editarUsuarioRol(FILE *archi,int id,stUsuario *editar);


///buscar texto parcial
void buscarUsuarioGmail();
void ingresarGmailParcial(char parcial[DIM]);
void buscarGmailParcial(char parcial[DIM],FILE *archi);
void mostrarUnUsuario(stUsuario usuarios);


///listado
void listado();
int contarUsuariosActivos(FILE *archi);
void cargarUsuariosActivos(FILE *archi,stUsuario *activos);
void ordenarPorNombre(stUsuario *activos,int validos);
void mostrarUsuariosOrdenados(stUsuario *activos,int cantidad);
void mostrarUnUsuarioActivo(stUsuario usuarios);

///menus

void menuPrincipal(stUsuario usuarioLogeado);
void menuInicio();
void inicioDeSecion();
int buscarGmail(FILE *archi,stUsuario *usuarioLogeado);
void noMostrarContrasenialogin(char contrasenia[DIM]);


///MISCELANEOS
void mostrarUsuarioSinContrasenia(FILE *archi,stUsuario usuarios,int id);
void chequeoRegistrarVisualPlural(stUsuario usuarioLogueado, char archivoVis[], char archivoCont[], int** arregloDinUsuario, int *validos, int* total);

#endif // USUARIO_H_INCLUDED

