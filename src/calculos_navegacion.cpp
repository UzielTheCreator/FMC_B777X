#include "../include/calculos_navegacion.h"
#include <cmath>

using namespace std;

// Constante pi
double pi = 3.14159265359;

/*
    Calcula la velocidad respecto al suelo (GS)
    usando suma vectorial entre TAS y viento
*/
double calcularVel_suelo(double tas, double headingRad,
                         double vel_viento, double vientoDirRad) {

    // Componentes X y Y del vector velocidad
    double compX = (tas * cos(headingRad)) + (vel_viento * cos(vientoDirRad));
    double compY = (tas * sin(headingRad)) + (vel_viento * sin(vientoDirRad));

    // Magnitud del vector resultante
    return sqrt((compX * compX) + (compY * compY));
}

/*
    Calcula el track real del avión considerando el viento
*/
double calcularTrack(double tas, double headingRad,
                     double vel_viento, double vientoDirRad) {

    double num = (tas * sin(headingRad)) + (vel_viento * sin(vientoDirRad));
    double den = (tas * cos(headingRad)) + (vel_viento * cos(vientoDirRad));

    // atan2 evita errores de cuadrante
    double track = atan2(num, den);

    // Normaliza el ángulo a 0–2π
    if (track < 0)
        track += 2 * pi;

    return track;
}

/*
    Actualiza la latitud y longitud del avión
    asumiendo un desplazamiento de 1 segundo
*/
void actualizarPosicion(double Vel_suelo, double trackRad,
                        double *lat, double *lon) {

    // Distancia recorrida en 1 segundo (NM)
    double dNM = Vel_suelo / 3600.0;

    // Cambio en latitud
    double deltaLat = (dNM * cos(trackRad)) / 60.0;

    // Conversión de latitud a radianes
    double latRad = *lat * (pi / 180.0);

    // Evita división por cero cerca de los polos
    if (fabs(cos(latRad)) < 1e-12) return;

    // Cambio en longitud
    double deltaLon = (dNM * sin(trackRad)) / (60.0 * cos(latRad));

    // Actualización final
    *lat += deltaLat;
    *lon += deltaLon;
}
