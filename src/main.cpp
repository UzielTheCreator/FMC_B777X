
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "../include/calculos_navegacion.h"
#include "../include/calculos_aerodinamicos.h"
#include "../include/conversiones.h"

#define base "\033[0m"
#define azul_f "\033[38;2;0;58;120m"
#define azul_m "\033[38;2;0;105;181m"
#define cian "\033[38;2;0;166;232m"
#define blanco "\033[97m"
#define verde "\033[38;2;0;170;140m"
#define rojo "\033[38;2;255;50;50m"
#define amarillo "\033[38;2;255;200;0m"
#define celeste "\033[38;2;100;200;255m"

double historial[10][7];
int indiceHistorial = 0;

void titulo();

void mostrarDatosVuelo(double *tas, double *velSonido, double *mach, double *gs);
void guardarHistorial(double lat, double lon, double tas, double gs, double trackDeg, double mach, double velSonido);
void imprimirHistorial();

void mostrarDatosVuelo(double *tas, double *velSonido, double *mach, double *gs);
void guardarHistorial(double lat, double lon, double tas, double gs, double trackDeg, double mach, double velSonido);

void imprimirHistorial();
void menuPrecargado();

double lat = 0.0, lon = 0.0;
double tas = 0.0, temperatura = 0.0;
double heading = 0.0, vientoSpeed = 0.0, vientoDir = 0.0;
double pitch = 0.0, roll = 0.0, yaw = 0.0;
int datosCargados = 0;

int main(){

    int opcion = 0;
    int valido;

    double *pLat = &lat;
    double *pLon = &lon;

    do{
        system("cls");

        titulo();

        printf("%s============================================================\n%s", azul_f, blanco);
        printf("||        %sSISTEMA DE NAVEGACION AERONAUTICA - FMC%s        %s||\n", blanco, azul_f, blanco);
        printf("%s============================================================\n\n", azul_f);

        printf("%sSeleccione una opcion:%s\n\n", azul_m, base);

        printf("%s [1]%s Ingresar datos manuales\n", cian, celeste);
        printf("%s [2]%s Mostrar datos actuales\n", cian, celeste);
        printf("%s [3]%s Calcular siguiente posicion (1s)\n", cian, celeste);
        printf("%s [4]%s Cargar datos precargados del Boeing 777X\n", cian, celeste);
        printf("%s [5]%s Mostrar historial (matriz)\n", cian, celeste);
        printf("%s [6]%s Salir\n\n", cian, celeste);

        printf("%sOpcion > %s", amarillo, base);

        do {
            printf("%sOpcion > %s", amarillo, base);
            valido = scanf("%d", &opcion);

            if (valido != 1) {
                printf("opcion invalida, debe ser un numero\n");
                while(getchar() != '\n');
            }
        } while (valido != 1);


        system("cls");

        switch (opcion){

        case 1:
        titulo();

        printf("%s============================================================\n%s", azul_f, blanco);
        printf("||        %sINGRESO MANUAL DE DATOS%s        %s||\n", blanco, azul_f, blanco);
        printf("%s============================================================\n\n", azul_f);

            do{
                printf("%sLatitud ( -90 a 90 ): %s", celeste, blanco);
                scanf("%lf", &lat);

                if (lat < -90 || lat > 90)
                    printf("%sError: Latitud invalida.%s\n", rojo, base);

            } while (lat < -90 || lat > 90);

            do{
                printf("%sLongitud ( -180 a 180 ): %s", celeste, blanco);
                scanf("%lf", &lon);

                if (lon < -180 || lon > 180)
                    printf("%sError: Longitud invalida%s\n", rojo, base);

            } while (lon < -180 || lon > 180);

            do{
                printf("%sTAS (kt, >0): %s", celeste, blanco);
                scanf("%lf", &tas);

                if (tas <= 0)
                    printf("%sError: TAS invalida%s\n", rojo, base);

            } while (tas <= 0);

            do{
                printf("%sTemperatura (C, -90 a 50): %s", celeste, blanco);
                scanf("%lf", &temperatura);

                if (temperatura < -90 || temperatura > 50)
                    printf("%sError: Temperatura fuera de rango%s\n", rojo, base);

            } while (temperatura < -90 || temperatura > 50);

            do{
                printf("%sHeading (0 a 360): %s", celeste, blanco);
                scanf("%lf", &heading);

                if (heading < 0 || heading > 360)
                    printf("%sError: Heading invalido%s\n", rojo, base);

            } while (heading < 0 || heading > 360);

            do{
                printf("%sViento velocidad (kt, >=0): %s", celeste, blanco);
                scanf("%lf", &vientoSpeed);

                if (vientoSpeed < 0)
                    printf("%sError: La velocidad del viento no puede ser negativa%s\n", rojo, base);

            } while (vientoSpeed < 0);

            do{
                printf("%sViento direccion (0 a 360): %s", celeste, blanco);
                scanf("%lf", &vientoDir);

                if (vientoDir < 0 || vientoDir > 360)
                    printf("%sError: Direccion del viento invalida%s\n", rojo, base);

            } while (vientoDir < 0 || vientoDir > 360);

            do{
                printf("%sPitch (-90 a 90): %s", celeste, blanco);
                scanf("%lf", &pitch);

                if (pitch < -90 || pitch > 90)
                    printf("%sError: Pitch invalido%s\n", rojo, base);

            } while (pitch < -90 || pitch > 90);

            do{
                printf("%sRoll (-90 a 90): %s", celeste, blanco);
                scanf("%lf", &roll);

                if (roll < -90 || roll > 90)
                    printf("%sError: Roll invalido%s\n", rojo, base);

            } while (roll < -90 || roll > 90);

            do{
                printf("%sYaw (-90 a 90): %s", celeste, blanco);
                scanf("%lf", &yaw);

                if (yaw < -90 || yaw > 90)
                    printf("%sError: Yaw invalido%s\n", rojo, base);

            } while (yaw < -90 || yaw > 90);

            datosCargados = 1;

            printf("\n%sDatos cargados correctamente%s\n", verde, base);
            system("pause");
            break;

        case 2:
            if (!datosCargados){
                titulo();
                printf("%s============================================================\n%s", azul_f, blanco);
                printf("||        %sDATOS ACTUALES DEL VUELO%s        %s||\n", blanco, azul_f, blanco);
                printf("%s============================================================\n\n", azul_f);
                printf("%sNo hay datos cargados%s\n", rojo, base);
                }
            else{
                titulo();

                printf("%s============================================================\n%s", azul_f, blanco);
                printf("||        %sDATOS ACTUALES DEL VUELO%s        %s||\n", blanco, azul_f, blanco);
                printf("%s============================================================\n\n", azul_f);

                printf(" Latitud: %.6f\n", lat);
                printf(" Longitud: %.6f\n", lon);
                printf(" TAS: %.2f kt\n", tas);
                printf(" Temperatura: %.2f C\n", temperatura);
                printf(" Heading: %.2f\n", heading);
                printf(" Viento: %.2f kt desde %.2f\n", vientoSpeed, vientoDir);
                printf(" Pitch: %.2f   Roll: %.2f   Yaw: %.2f\n", pitch, roll, yaw);
            }
            printf("\n");
            system("pause");
            break;

        case 3:
            if (!datosCargados){
                titulo();
                printf("%s============================================================\n%s", azul_f, blanco);
                printf("||        %sREPORTE DE VUELO%s        %s||\n", blanco, azul_f, blanco);
                printf("%s============================================================\n\n", azul_f);
                printf("%sCargue datos primero%s\n", rojo, base);
                system("pause");
                break;
            }
            else{

                double headingRad = gradosARadianes(heading);
                double vientoRad = gradosARadianes(vientoDir);

                double velSonido = calcularVelocidadSonido(temperatura);
                double mach = calcularMach(tas, velSonido);

                double gs = calcularVel_suelo(tas, headingRad, vientoSpeed, vientoRad);
                double trackRad = calcularTrack(tas, headingRad, vientoSpeed, vientoRad);
                double trackDeg = radianesAGrados(trackRad);

                double latVieja = lat;
                double lonVieja = lon;

                actualizarPosicion(gs, trackRad, pLat, pLon);

                guardarHistorial(lat, lon, tas, gs, trackDeg, mach, velSonido);

                titulo();

                printf("%s============================================================\n%s", azul_f, blanco);
                printf("||        %sREPORTE DE VUELO%s        %s||\n", blanco, azul_f, blanco);
                printf("%s============================================================\n\n", azul_f);

                mostrarDatosVuelo(&tas, &velSonido, &mach, &gs);

                printf("\n%s--- NAVEGACION ---%s\n", azul_m, base);
                printf(" Track real: %.2f\n", trackDeg);

                printf(" Latitud: %.6f -> %s%.6f%s\n", latVieja, verde, lat, base);
                printf(" Longitud: %.6f -> %s%.6f%s\n", lonVieja, verde, lon, base);

                printf("\n%s--- INTERPRETACION ---\n%s", azul_m, base);
                printf(" Mach indica cuantas veces la velocidad del avion supera la velocidad del sonido.\n");
                printf("  - Mach < 0.8: Subsonico (mas lento que el sonido)\n");
                printf("  - 0.8 <= Mach <= 1.2: Transonico (cercano a la velocidad del sonido)\n");
                printf("  - Mach > 1.2: Supersonico (mas rapido que el sonido)\n\n");
                printf(" Velocidad respecto al suelo (GS) muestra la velocidad real\n");
                printf(" a la que el avion se desplaza sobre la Tierra, considerando viento.\n");
                printf("  - Mayor GS = Avion avanza mas rapido sobre el terreno.\n");

                printf("\n%s=========================================================%s\n", azul_f, base);
                system("pause");
            }
            break;

        case 4:
            menuPrecargado();
            break;

        case 5:
            imprimirHistorial();
            break;

        case 6:
            printf("%sSaliendo del sistema de vuelo...%s\n", rojo, base);
            break;

        default:
            printf("%sOpcion invalida%s\n", rojo, base);
            system("pause");
            break;
        }

    } while (opcion != 6);

    return 0;
}

void titulo(){
        printf("%s", azul_f);
        printf("   ____   ___   _____  ___   _   _   ____  \n");
        printf("  | __ ) / _ \\ | ____||_ _| | \\ | | / ___| \n");
        printf("  |  _ \\| | | ||  _|   | |  |  \\| || |  _  \n");
        printf("  | |_) | |_| || |___  | |  | |\\  || |_| | \n");
        printf("  |____/ \\___/ |_____||___| |_| \\_| \\____| \n\n");
        printf("%s", base);

        printf("%s                BOEING %s7 7 7 X\n\n", blanco, azul_m);
}

void mostrarDatosVuelo(double *tas, double *velSonido, double *mach, double *gs){
    printf("%s--- TELEMETRIA ---\n%s", azul_m, base);
    printf(" TAS: %.2f kt\n", *tas);
    printf(" Velocidad del sonido: %.2f kt\n", *velSonido);
    printf(" Mach: M %.3f\n", *mach);
    printf(" Velocidad respecto al suelo: %s%.2f kt%s\n", verde, *gs, base);
    printf(" Regimen de vuelo: ");
    if (*mach < 0.8){
        printf("Subsonico\n");
    }
    else if (*mach <= 1.2){
        printf("Transonico\n");
    }
    else{
        printf("Supersonico\n");
    }

}

void guardarHistorial(double lat, double lon, double tas, double gs, double trackDeg, double mach, double velSonido){
    if (indiceHistorial >= 10){
        printf("\n%sAdvertencia: se reiniciaran los registros del historial%s\n", amarillo, base);
        indiceHistorial = 0;
    }
    historial[indiceHistorial][0] = lat;
    historial[indiceHistorial][1] = lon;
    historial[indiceHistorial][2] = tas;
    historial[indiceHistorial][3] = gs;
    historial[indiceHistorial][4] = trackDeg;
    historial[indiceHistorial][5] = mach;
    historial[indiceHistorial][6] = velSonido;
    indiceHistorial++;
}

void imprimirHistorial(){
    system("cls");
        titulo();

        printf("%s============================================================\n%s", azul_f, blanco);
        printf("||        %sHISTORIAL DE TELEMETRIA (max 10 registros)%s        %s||\n", blanco, azul_f, blanco);
        printf("%s============================================================\n\n", azul_f);

    if (indiceHistorial == 0){
        printf("%sNo hay registros en el historial.%s\n\n", rojo, base);
        system("pause");
        return;
    }
    printf("%sindice |    Lat     |    Lon     | TAS |  GS | Track | Mach  | V.Sonido (kt)%s\n", blanco, base);
    printf("--------------------------------------------------------------------------\n");

    int i;
    int registros = indiceHistorial;
    for (i = 0; i < registros; i++){
        printf("%3d | %10g | %10g | %3.0f | %4.1f | %6.2f | %5.3f | %8.2f\n",
               i + 1,
               historial[i][0],
               historial[i][1],
               historial[i][2],
               historial[i][3],
               historial[i][4],
               historial[i][5],
               historial[i][6]);
    }
    printf("\n\n");
    system("pause");
}

void menuPrecargado(){
    int opcionPre = 0;
    do{
        system("cls");

        printf("%s", azul_f);
        printf("   ____   ___   _____  ___   _   _   ____  \n");
        printf("  | __ ) / _ \\ | ____||_ _| | \\ | | / ___| \n");
        printf("  |  _ \\| | | ||  _|   | |  |  \\| || |  _  \n");
        printf("  | |_) | |_| || |___  | |  | |\\  || |_| | \n");
        printf("  |____/ \\___/ |_____||___| |_| \\_| \\____| \n\n");
        printf("%s", base);

        printf("%s          BOEING 7 7 7 X - DATOS PRECARGADOS%s\n\n", blanco, azul_m);

        printf("%s============================================================\n%s", azul_f, blanco);
        printf("||        %sESCENARIOS DE VUELO PRECONFIGURADOS%s        %s||\n", blanco, azul_f, blanco);
        printf("%s============================================================\n\n", azul_f);

        printf("%sSeleccione un escenario:%s\n\n", azul_m, base);

        printf("%s [1]%s Subsonico\n", cian, celeste);
        printf("%s [2]%s Transonico\n", cian, celeste);
        printf("%s [3]%s Supersonico\n", cian, celeste);
        printf("%s [4]%s Regresar al menu principal\n\n", cian, celeste);

        printf("%sOpcion > %s", amarillo, base);
        scanf("%d", &opcionPre);

        switch (opcionPre){
        case 1:
            lat = 47.4502;
            lon = -122.3088;
            tas = 400;
            temperatura = -50;
            heading = 90;
            vientoSpeed = 25;
            vientoDir = 310;
            pitch = 2;
            roll = 0;
            yaw = 0;
            datosCargados = 1;
            printf("%sSubsonico cargado%s\n", verde, base);
            system("pause");
            break;
        case 2:
            lat = 47.4502;
            lon = -122.3088;
            tas = 500;
            temperatura = -50;
            heading = 90;
            vientoSpeed = 25;
            vientoDir = 310;
            pitch = 2;
            roll = 0;
            yaw = 0;
            datosCargados = 1;
            printf("%sTransonico cargado%s\n", verde, base);
            system("pause");
            break;
        case 3:
            lat = 47.4502;
            lon = -122.3088;
            tas = 800;
            temperatura = -50;
            heading = 90;
            vientoSpeed = 25;
            vientoDir = 310;
            pitch = 2;
            roll = 0;
            yaw = 0;
            datosCargados = 1;
            printf("%sSupersonico cargado%s\n", verde, base);
            system("pause");
            break;
        case 4:
            break;
        default:
            printf("%sOpcion invalida%s\n", rojo, base);
            system("pause");
            break;
        }
    } while (opcionPre != 4);
}