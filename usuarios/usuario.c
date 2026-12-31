#include "usuario.h"

#include <windows.h>
#include <conio.h>
void registrarVisualizacionesPlural(stUsuario usuarioLogueado, char archivoVisualizacion[], char archivoContenido[], int** arregloDinamicoContVistosHoy, int* validos, int* total);


void pasarMinusculaString (char string[]){
    int cantidadLetras = strlen(string);
    for (int i=0; i<cantidadLetras; i++){
        string[i]=tolower(string[i]);
    }
}

void cargarUnUsuario()
{
    FILE *archi=fopen("usuarios/usuario.bin","ab");

    char aux[DIM];
    stUsuario aux2;
    aux2.idUsuario=idUsuario();

    verificarNombre(aux);
    pasarMinusculaString(aux);
    strcpy(aux2.nombre,aux);

    verificarGmail(aux);
    pasarMinusculaString(aux);
    strcpy(aux2.email,aux);

    verificarContraseniaUsuario(aux);
    strcpy(aux2.contrasenia,aux);

    verificarRolUsuario(aux);
    pasarMinusculaString(aux);
    strcpy(aux2.rol,aux);
    aux2.activo=1;

    fwrite(&aux2,sizeof(stUsuario),1,archi);
    fclose(archi);
}

int idUsuario()
{
    int bytes,suma;
    FILE *archi=fopen("usuarios/usuario.bin","rb");
    if(archi!=NULL)
    {
        fseek(archi,0,SEEK_END);
        bytes=ftell(archi);
        suma=(bytes/sizeof(stUsuario))+1;
        fclose(archi);
        return suma;
    }else
    {
        fclose(archi);
        return 0;
    }
}

void verificarNombre(char nombre[DIM])
{
    int flag=0;
    while(flag==0)
    {
        printf("\n ingrese el nombre (maximo 50 caracteres) ");
        fflush(stdin);
        gets(nombre);
        if(strlen(nombre)<=50)
        {
            flag=1;
        }else
        {
            printf("\n el nombre supera el limite");
        }
    }
    system("cls");
}


void verificarContraseniaUsuario(char contrasenia[DIM])
{
    int flag=0;
    while(flag==0)
    {
        noMostrarContraseniaYcargar(contrasenia);
        if(strlen(contrasenia)>=6 && strlen(contrasenia)<=30)
        {
            flag=1;
        }else
        {
            printf("\n la contrasenia ingresada es erronea ");
        }
    }
    system("cls");
}
 void noMostrarContraseniaYcargar(char contrasenia[DIM])
 {

    char c;
    int i = 0;

    printf("\ningrese una contrasenia entre 6 y 30 caracteres ");

    while (1)
    {
        c=_getch();  // lee un carácter sin mostrarlo

        if (c==13)  // Enter
            break;

        else if (c==8)  // Backspace
        {
            if (i > 0)
            {
                i--;
                printf("\b \b"); // borra un asterisco
            }
        }
        else if (i < DIM - 1)  // evita desbordar el vector
        {
            contrasenia[i++] = c;
            printf("*"); // muestra asterisco
        }
    }

    contrasenia[i] = '\0';         // termina el string
    printf("\n");
 }

void verificarRolUsuario(char rol[DIM])
{
    int flag=0;
    while(flag==0)
    {
        printf("\ningrese  el rol administrador o comun ");
        fflush(stdin);
        gets(rol);
        if(strcmpi(rol,"administrador")==0 || strcmpi(rol,"comun")==0 )
        {
            flag=1;
        }else
        {
            printf("\n el dato ingresado es erroneo ");
        }
    }
    system("cls");
}

void verificarGmail(char gmail[DIM])
{
    int flag=0;
    stUsuario aux;
    FILE *archi=fopen("usuarios/usuario.bin","rb");
    if(archi==NULL)
    {
        printf("\n error al abrir el archivo.");
        return;
    }
    do
    {
        fseek(archi,0,SEEK_SET);
        printf("\n igrese el gmail: ");
        fflush(stdin);
        gets(gmail);
        if(strchr(gmail,'@')==NULL)
        {
            printf("\n el gmail es incorrecto (falta el @).");
            continue;
        }else
        {
            flag=1;
        }
        while(fread(&aux,sizeof(stUsuario),1,archi)==1)
        {
            if(strcmpi(gmail,aux.email)==0)
            {
            printf("\n el gmail ya esta en uso.");
            flag=0;
            continue;
            }
        }
    }while(flag==0);
    fclose(archi);
    system("cls");
}









///////////////////////////////////////////////////////////////////////
///baja///

void bajaUsuario(stUsuario usuarioLogeado)
{
    int id, flag = 0;
    FILE *archi = fopen("usuarios/usuario.bin", "r+b");
    if (archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    printf("\nIngrese el ID del usuario a dar de baja: ");
    fflush(stdin);
    scanf("%i", &id);
    if (usuarioLogeado.idUsuario == id)
    {
        printf("\nNo puedes eliminarte a ti mismo.\n");
        fclose(archi);
        return;
    }
    darDeBaja(archi,&flag,id);
    if (flag == 0)
    {
        printf("\nEl ID ingresado no se encuentra.\n");
    }
    fclose(archi);
}

int contarUsuarios(FILE *archi)
{
    int bytes,cantidad;
    fseek(archi, 0, SEEK_END);
    bytes = ftell(archi);
    cantidad = bytes / sizeof(stUsuario);
    fseek(archi, 0, SEEK_SET);
    return cantidad;
}

void darDeBaja(FILE *archi,int *flag,int id)
{
    int indice=0;
    stUsuario aux;
    fseek(archi, 0, SEEK_SET);
    while (fread(&aux,sizeof(stUsuario),1,archi)==1)
    {
        if (aux.idUsuario==id)
        {
            aux.activo=0;
            fseek(archi,indice*sizeof(stUsuario),SEEK_SET);
            fwrite(&aux,sizeof(stUsuario),1,archi);
            printf("\nUsuario dado de baja correctamente.\n");
            *flag = 1;
            break;
        }
        indice++;
    }
}


///////////////////////////////////////////////////////////////
///modificar///

void editarUsuario(stUsuario usuarioLogeado)
{
    int dato,id;
    stUsuario editar;
    FILE *archi = fopen("usuarios/usuario.bin", "r+b");
    if (archi == NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    printf("\nIngrese el ID del usuario a modificar: ");
    fflush(stdin);
    scanf("%i",&id);
    if(id!=usuarioLogeado.idUsuario)
    {
    dato=verificarId(archi,id);
    if(dato==1)
    {
        fseek(archi,(id-1)* sizeof(stUsuario),SEEK_SET);
        fread(&editar,sizeof(stUsuario),1,archi);
        menuEditarUsuario(archi,&editar,id);
        fseek(archi,(id-1)* sizeof(stUsuario),SEEK_SET);
        fwrite(&editar, sizeof(stUsuario), 1, archi);

    }else
    {
        printf("\nel id ingresado no se encontro");
    }
    }else
    {
        printf("\n no puedes editar tu mismo usuario");
    }
    fclose(archi);
}
int verificarId(FILE *archi,int id)
{
    stUsuario aux;
    int bytes, cantidad;
    fseek(archi, 0, SEEK_END);
    bytes = ftell(archi);
    cantidad = bytes / sizeof(stUsuario);
    if(cantidad<id)
    {
        return 0;
    }
    fseek(archi,0,SEEK_SET);
    while(fread(&aux,sizeof(stUsuario),1,archi)==1)
    {
        if(aux.idUsuario==id)
        {
            mostrarUsuarioSinContrasenia(archi,aux,id);
            return 1;
        }
    }
    return 0;
}
void mostrarUsuarioSinContrasenia(FILE *archi,stUsuario usuarios,int id)
{
        int cantidad=strlen(usuarios.contrasenia);
        printf("\n id :%i ",usuarios.idUsuario);
        printf("\n nombre : ");
        puts(usuarios.nombre);
        printf(" email : ");
        puts(usuarios.email);
        printf(" rol : ");
        puts(usuarios.rol);
        printf("\n contraseña : ");
        for(int i=0;i<cantidad;i++)
        {
            printf("*");
        }
}

void menuEditarUsuario(FILE *archi,stUsuario *editar,int id)
{
    int option,flag=0;
    while(flag==0)
    {
    printf("\n 1.editar nombre");
    printf("\n 2.editar email");
    printf("\n 3.editar contrasenia");
    printf("\n 4.editar rol");
    printf("\n 5.volver atras");
    printf("\n\n");
    fflush(stdin);
    scanf("%i",&option);
    switch(option)
    {
    case 1:
        editarUsuarioNombre(editar,id);
        break;

    case 2:
        editarUsuarioEmail(editar,id);
        break;

    case 3:
        editarUsuarioContrasenia(editar,id);
        break;

    case 4:
        editarUsuarioRol(archi,id,editar);
        break;
    case 5:
        flag=1;
        break;

    default:
        printf("\n opcion invalida");
        break;
    }
    }
}

///editar nombre
void editarUsuarioNombre(stUsuario *editar,int id)
{
    char aux[DIM];
    verificarNombre(aux);
    pasarMinusculaString(aux);
    strcpy(editar->nombre,aux);
}
///editar email
void editarUsuarioEmail(stUsuario *editar,int id)
{
    char aux[DIM];
    verificarGmail(aux);
    pasarMinusculaString(aux);
    strcpy(editar->email,aux);
}
///editar contrasenia
void editarUsuarioContrasenia(stUsuario *editar,int id)
{
    char aux[DIM];
    verificarContraseniaUsuario(aux);
    strcpy(editar->contrasenia,aux);
}
///editar rol
void editarUsuarioRol(FILE *archi,int id,stUsuario *editar)
{
    char aux[DIM];
    verificarRolUsuario(aux);
    pasarMinusculaString(aux);
    strcpy(editar->rol,aux);

}









/////////////////////////////////////////////////////////
///buscar usuarion por texto parcial

void buscarUsuarioGmail()
{
    char parcial[DIM];
    FILE *archi=fopen("usuarios/usuario.bin", "rb");
    if (archi==NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    ingresarGmailParcial(parcial);
    buscarGmailParcial(parcial,archi);
    fclose(archi);
    printf("\n");
    system("pause");
}
void ingresarGmailParcial(char parcial[DIM])
{
    printf("\n ingresa gmail (parcial o exacto)");
    fflush(stdin);
    gets(parcial);
}

void buscarGmailParcial(char parcial[DIM],FILE *archi)
{
    int encontrado = 0;
    stUsuario aux;
    fseek(archi,0,SEEK_SET);
    while (fread(&aux,sizeof(stUsuario),1,archi)==1)
    {
        if(strstr(aux.email,parcial)!=NULL)
        {
            if(aux.activo==1)
            {
            mostrarUnUsuario(aux);
            encontrado++;
            }
        }
    }
    if (encontrado==0){
        printf("\nNo se han encontrado coincidencias.");
    }
}

void mostrarUnUsuario(stUsuario usuarios)
 {
        printf("\n id :%i ",usuarios.idUsuario);
        printf("\n nombre : ");
        puts(usuarios.nombre);
        printf(" email : ");
        puts(usuarios.email);
        printf(" rol : ");
        puts(usuarios.rol);
        printf(" estado : activo");
 }




/////////////////////////////////////////////////////////////////////////
///listado///

void listado()
{
    int cantidad;
    stUsuario *activos=NULL;
    FILE *archi = fopen("usuarios/usuario.bin","rb");
    if (archi==NULL)
    {
        printf("\nError al abrir el archivo.");
        return;
    }
    cantidad=contarUsuariosActivos(archi);
    activos=(stUsuario *)malloc(cantidad * sizeof(stUsuario));
    cargarUsuariosActivos(archi,activos);
    ordenarPorNombre(activos,cantidad);
    mostrarUsuariosOrdenados(activos,cantidad);
    free(activos);
    fclose(archi);
    printf("\n");
    system("pause");
    system("cls");
}

int contarUsuariosActivos(FILE *archi)
{
    int contador=0;
    stUsuario aux;
    fseek(archi, 0, SEEK_SET);
    while(fread(&aux,sizeof(stUsuario),1,archi)==1)
    {
        if(aux.activo==1)
        {
            contador++;
        }
    }return contador;
}

void cargarUsuariosActivos(FILE *archi,stUsuario *activos)
{
    stUsuario aux;
    int i=0;
    fseek(archi, 0, SEEK_SET);
    while(fread(&aux,sizeof(stUsuario),1,archi)==1)
    {
        if(aux.activo==1)
        {
            activos[i]=aux;
            i++;
        }
    }
}

void ordenarPorNombre(stUsuario *activos,int validos)
{
    stUsuario aux;
    for (int i=0;i<validos-1;i++)
    {
        for (int j=1+i;j<validos;j++)
        {
            if (strcmpi(activos[j].nombre,activos[i].nombre)<0)
            {
                aux=activos[i];
                activos[i]=activos[j];
                activos[j]=aux;
            }
        }
    }
}

void mostrarUsuariosOrdenados(stUsuario *activos,int cantidad)
{
    for(int i=0;i<cantidad;i++)
    {
        mostrarUnUsuarioActivo(activos[i]);
    }
}


void mostrarUnUsuarioActivo(stUsuario usuarios)
 {
        printf("\n id :%i ",usuarios.idUsuario);
        printf("\n nombre : ");
        puts(usuarios.nombre);
        printf(" email : ");
        puts(usuarios.email);
        printf(" rol : ");
        puts(usuarios.rol);
 }



/////////////////////////////////////////////////////////////
///menus///



int buscarGmail(FILE *archi,stUsuario *usuarioLogeado)
{
    char gmail[DIM];
    char contrasenia[DIM];
    int flag=0;
    stUsuario aux;
    printf("\ningrese el gmail : ");
    fflush(stdin);
    gets(gmail);
    noMostrarContrasenialogin(contrasenia);
    fseek(archi,0,SEEK_SET);
    while(flag==0 &&fread(&aux,sizeof(stUsuario),1,archi)==1)
    {
        if(strcmpi(aux.email,gmail)==0)
        {
            flag=1;
        }
    }
    if(flag==0)
    {
        printf("\nel gmail ingresado es erroneo");
    }
    if(flag==1)
    {
        if(strcmpi(aux.contrasenia,contrasenia)!=0)
        {
            printf("\nla contrasenia es erronea");
            flag=0;
        }else
        {
            *usuarioLogeado=aux;
        }
    }
    return flag;
}

void noMostrarContrasenialogin(char contrasenia[DIM])
 {

    char c;
    int i = 0;

    printf("\ningrese contrasenia : ");

    while (1)
    {
        c=_getch();  // lee un carácter sin mostrarlo

        if (c==13)  // Enter
            break;

        else if (c==8)  // Backspace
        {
            if (i > 0)
            {
                i--;
                printf("\b \b"); // borra un asterisco
            }
        }
        else if (i < DIM - 1)  // evita desbordar el vector
        {
            contrasenia[i++] = c;
            printf("*"); // muestra asterisco
        }
    }

    contrasenia[i] = '\0';         // termina el string
    printf("\n");
 }

void chequeoRegistrarVisualPlural(stUsuario usuarioLogueado, char archivoVis[], char archivoCont[], int** arregloDinUsuario, int *validos, int* total)
{
    system("cls");
    if (*validos > 0) {
        registrarVisualizacionesPlural(usuarioLogueado, archivoVis, archivoCont, arregloDinUsuario, validos, total);
    } else {
        printf("\nNo has visto ningun contenido hoy. Que estas esperando?\n");
        printf("Volviendo atras...");
        Sleep(2000);
        system("cls");
    }
}
