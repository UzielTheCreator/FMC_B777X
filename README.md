FMC_B777X – SIMULADOR DE NAVEGACION AERONAUTICA
=============================================

AUTOR
-----
UzielTheCreator


DESCRIPCION
-----------
FMC_B777X es un simulador basico de un Flight Management Computer (FMC)
inspirado en el Boeing 777X.

El programa permite simular la navegacion de una aeronave mediante
calculos aerodinamicos y de navegacion, mostrando telemetria de vuelo,
actualizacion de posicion y almacenamiento de historial.

El sistema se ejecuta en consola y esta desarrollado en C/C++ con una
estructura modular basada en archivos .h y .cpp.


CARACTERISTICAS
---------------
- Ingreso manual de datos de vuelo
- Escenarios de vuelo precargados:
  * Subsonico
  * Transonico
  * Supersonico
- Calculo de:
  * Velocidad del sonido
  * Numero Mach
  * Velocidad respecto al suelo (GS)
  * Track real
- Actualizacion de latitud y longitud
- Historial de telemetria (hasta 10 registros)
- Interfaz de consola con colores ANSI
- Validacion de datos de entrada


TECNOLOGIAS USADAS
------------------
- Lenguaje C / C++
- Compilador g++
- Libreria math.h
- Consola de Windows (CMD / PowerShell)


ESTRUCTURA DEL PROYECTO
----------------------
proyectoB77x/
|
|-- include/
|   |-- calculos_aerodinamicos.h
|   |-- calculos_navegacion.h
|   |-- conversiones.h
|
|-- src/
|   |-- calculos_aerodinamicos.cpp
|   |-- calculos_navegacion.cpp
|   |-- conversiones.cpp
|   |-- main.cpp
|
|-- README.txt


COMPILACION
-----------
Desde la carpeta raiz del proyecto ejecutar:

g++ src/*.cpp -Iinclude -o FMC_B777X.exe


EJECUCION
---------
./FMC_B777X.exe


EJEMPLO DE USO
--------------
1. Ejecutar el programa
2. Seleccionar una opcion del menu principal
3. Ingresar datos manuales o cargar datos precargados
4. Calcular la siguiente posicion de vuelo
5. Visualizar la telemetria
6. Consultar el historial de vuelo


FUNCIONAMIENTO GENERAL
----------------------
- Los angulos se convierten a radianes para los calculos fisicos
- El numero Mach se calcula a partir de la TAS y la velocidad del sonido
- La velocidad respecto al suelo considera el viento
- La posicion geografica se actualiza usando GS y track
- Cada iteracion se guarda en una matriz de historial


LICENCIA
--------
Proyecto educativo sin fines comerciales.
Uso libre para aprendizaje y demostraciones academicas.


CIERRE
------
Este proyecto demuestra la aplicacion practica de programacion,
matematicas y fisica en un contexto aeronautico.

Sirve como base para simuladores de vuelo mas avanzados o proyectos
academicos de ingenieria.

Buen vuelo.
