#include "../include/conversiones.h"

// Constante PI
double PI = 3.14159265358979323846;

// Conversión grados → radianes
double gradosARadianes(double grados) {
    return grados * (PI / 180.0);
}

// Conversión radianes → grados
double radianesAGrados(double radianes) {
    return radianes * (180.0 / PI);
}
