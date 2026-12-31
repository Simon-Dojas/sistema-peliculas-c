#include "utils.h"
#include "../usuarios/usuario.h"
#include "../contenido/contenido.h"
#include "../visualizaciones/visualizaciones.h"

#include <windows.h>
#include <errno.h>
void asignarMenuUsuario (stUsuario usuarioLog);
void menuRaizAdmin(stUsuario usuarioLog);
void menuRaizUsuario(stUsuario usuarioLog);

static int crearAdminDemo(const char *ruta)
{
    const stUsuario admin = {
        .idUsuario = 1,
        .nombre = "Administrador demo",
        .email = "admin.demo@example.com",
        .contrasenia = "DemoAdmin26!",
        .rol = "administrador",
        .activo = 1
    };

    FILE *archivo = fopen(ruta, "wbx");
    if (archivo == NULL)
    {
        perror("No se pudo crear el archivo de usuarios");
        return 0;
    }

    size_t escritos = fwrite(&admin, sizeof admin, 1, archivo);
    int resultadoCierre = fclose(archivo);

    if (escritos != 1 || resultadoCierre != 0)
    {
        fprintf(stderr, "No se pudo guardar la cuenta demo.\n");
        if (remove(ruta) != 0)
        {
            perror("No se pudo quitar el archivo incompleto");
        }
        return 0;
    }

    return 1;
}

///INICIO DE SESION
void prMenuInicioSesion(int *opcion)
{
    printf("===============================");
    printf("\n      INICIO DE SESION");
    printf("\n===============================\n");
    printf("1.Login \n");
    printf("2.Salir \n");
    fflush(stdin);
    scanf("%i", opcion);
}

void inicioDeSecion()
{
    system("cls");
    int i=0,flag=0;
    stUsuario usuarioLogeado;
    const char *ruta = "usuarios/usuario.bin";
    FILE *archi = fopen(ruta, "rb");

    if (archi == NULL && errno == ENOENT)
    {
        if (!crearAdminDemo(ruta))
        {
            return;
        }

        archi = fopen(ruta, "rb");
    }

    if (archi == NULL)
    {
        perror("No se pudo abrir el archivo de usuarios");
        return;
    }
    while(i<3 && flag==0)
    {
        if(buscarGmail(archi,&usuarioLogeado)==1)
        {
            flag=1;
        }else
        {
            i++;
        }
    }
    fclose(archi);
    if(flag==1)
    {
    system("cls");
    asignarMenuUsuario(usuarioLogeado);
    }else
    {
        printf("\nSe han agotado los 3 intentos.");
        Sleep(2000);
        system("cls");
    }
}

///CHEQUEO MENU A MOSTRAR
void asignarMenuUsuario (stUsuario usuarioLog)
{
    if (strcmpi(usuarioLog.rol, "administrador")==0){
        menuRaizAdmin(usuarioLog);
    } else {
        menuRaizUsuario(usuarioLog);
    }
}

///MENSAJE DE ERROR
void errorOpcionInvalida()
{
    system("cls");
    printf("\nOpcion invalida. Intente de nuevo...");
    Sleep(1000);
    system("cls");
}

///MENSAJE CERRANDO SESION
void accionCerrandoSesion()
{
    system("cls");
    printf("Cerrando sesion...");
    Sleep(1000);
    system("cls");
}

///MENSAJE SALIR EXIT
void accionCerrandoTodo()
{
    system("cls");
    printf("Saliendo del programa...");
    Sleep(1000);
    system("cls");
}
///MENSAJE VOLVER ATRAS
void accionVolviendoAtras()
{
    system("cls");
    printf("Volviendo atras...");
    Sleep(1000);
    system("cls");
}

///ADMIN ---------------------------------------------------------

///MENU RAIZ ADMIN
void prMenuRaizAdmin(int *opcionMenuAdmin)
{
    system("cls");
    printf("===============================");
    printf("\n      MENU PRINCIPAL");
    printf("\n===============================\n");
    printf("1. Gestionar Usuarios\n");
    printf("2. Gestionar Contenido\n");
    printf("3. Ver Visualizaciones\n");
    printf("4. Reportes (globales)\n");
    printf("5. Logout\n");
    printf("6. Salir\n");
    fflush(stdin);
    scanf("%i", opcionMenuAdmin);
}

///USUARIOS (admin)
void prMenuUsuariosAdmin(int *opcion)
{
    system("cls");
    printf("\n1. Cargar usuario");
    printf("\n2. Dar de baja un usuario");
    printf("\n3. Editar usuario");
    printf("\n4. Buscar usuario");
    printf("\n5. Lista de usuarios");
    printf("\n6. Volver atras\n");
    fflush(stdin);
    scanf("%i",opcion);
    system("cls");
}

///VISUALIZACIONES (admin)

void prMenuVisualizacionesAdmin(int *opcionVis)
{
    system("cls");
    printf("==============================");
    printf("\n   MENU VISUALIZACIONES");
    printf("\n==============================");
    printf("\n1) Registrar nueva visualizacion");
    printf("\n2) Mostrar todas");
    printf("\n3) Mostrar activas");
    printf("\n4) Mostrar eliminadas");
    printf("\n5) Buscar filtradas");
    printf("\n6) Eliminar visualizacion");
    printf("\n7) Ver usuarios por contenido");
    printf("\n8) Ver contenido por usuario");
    printf("\n0) Volver atras");
    printf("\nIngrese una opcion: ");
    fflush(stdin);
    scanf("%d", opcionVis);
    system("cls");
}

///CONTENIDO
void prMenuAdminContenido(int *seleccionar)
{
    system("cls");
    printf("===============================");
    printf("\n      MENU DE CONTENIDO");
    printf("\n===============================");
    printf("\n1. Agregar contenido");
    printf("\n2. Editar contenido");
    printf("\n3. Eliminar contenido");
    printf("\n4. Buscar contenido");
    printf("\n5. Mostrar contenido");
    printf("\n6. Volver atras");
    printf("\nIngrese su caso: ");
    fflush(stdin);
    scanf("%i",seleccionar);
    system("cls");
}

///REPORTES
void prMenuReportesAdmin(int *opcionElegir)
{
    system("cls");
    printf("===============================");
    printf("\n      MENU DE REPORTES");
    printf("\n===============================");
    printf("\n1. Peliculas por anio");
    printf("\n2. Series por estado");
    printf("\n3. Contenido que vio un usuario");
    printf("\n4. Promedio de calificaciones por contenido");
    printf("\n5. Top 5 contenidos mas calificados");
    printf("\n6. Usuario con mas visualizaciones");
    printf("\n7. Contenido sin visualizaciones");
    printf("\n8. Estadisticas por tipo");
    printf("\n0. Salir");
    printf("\nIngrese opcion: ");
    fflush(stdin);
    scanf("%d", opcionElegir);
}

///---------------------------------------------------------------

///USUARIO NO ADMIN ----------------------------------------------

///MENU RAIZ USUARIO
void menuRaizUsuarioPrint(int *opcionMenuUsuario)
{
    system("cls");
    printf("===============================");
    printf("\n      MENU PRINCIPAL");
    printf("\n===============================\n");
    printf("1. Ver Catalogo\n");
    printf("2. Registrar Visualizaciones\n");
    printf("3. Ver Reportes (personales)\n");
    printf("4. Logout\n");
    printf("5. Salir\n");
    fflush(stdin);
    scanf("%i", opcionMenuUsuario);
}


void listarContenidoUsuarioPrint(int *opcionMenuUsuario)
{
    system("cls");
    printf("\n1.Lista de peliculas");
    printf("\n2.Lista de series");
    printf("\n3.Lista todo el contenido");
    printf("\n4.Volver atras");
    printf("\nIngrese opcion: ");
    fflush(stdin);
    scanf("%i", opcionMenuUsuario);
    system("cls");
}

///REPORTES (usuario)
void prMenuReportesUsuario(int *opcion)
{
    system("cls");
    printf("===============================");
    printf("\n      MENU DE REPORTES");
    printf("\n===============================");
    printf("\n1.Mis visualizaciones");
    printf("\n2.Promedio de calificaciones de mis visualizaciones registradas");
    printf("\n3.Contenidos favoritos (mas calificados)");
    printf("\n4.Salir\n");
    fflush(stdin);
    scanf("%i", opcion);
}

void prMostrarContenidoTodo(int *opcion)
{
    system("cls");
    printf("\n1. Lista de peliculas");
    printf("\n2. Llista de series");
    printf("\n3. Lista todo el contenido");
    printf("\n4. Volver atras");
    printf("\nIngrese opcion: ");
    fflush(stdin);
    scanf("%i", opcion);
    system("cls");
}
