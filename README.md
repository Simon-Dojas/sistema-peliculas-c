# Sistema de gestión de plataforma audiovisual

Proyecto universitario en equipo desarrollado en C. Es una aplicación de consola para administrar un catálogo de películas y series, registrar visualizaciones y consultar reportes.

## Funcionalidades

- Inicio de sesión con roles de administrador y usuario común.
- Gestión de usuarios y del catálogo audiovisual.
- Búsqueda de contenido y reportes de visualizaciones.

## Cómo compilar en Windows

Se necesita GCC para Windows (MinGW-w64) disponible como `gcc` en la terminal. Desde la carpeta raíz del proyecto, ejecutá en PowerShell:

```powershell
gcc -std=gnu17 -I . main.c contenido/contenido.c reportes/reportes.c usuarios/usuario.c utils/utils.c visualizaciones/visualizaciones.c -o Peliculas.exe
.\Peliculas.exe
```

Ejecutá el programa desde la raíz, ya que usa rutas relativas para leer y escribir sus datos. El código actual usa funciones de consola de Windows y GCC genera advertencias por el uso de `gets()`.

## Datos locales

El proyecto guarda los usuarios, el catálogo y las visualizaciones en archivos binarios locales. Esos archivos se excluyen del repositorio porque pueden contener datos personales y contraseñas. Un clon limpio puede compilar y abrir el menú inicial. Para iniciar sesión necesita un archivo local `usuarios/usuario.bin` con cuentas de prueba. La inicialización automática de datos queda pendiente.
