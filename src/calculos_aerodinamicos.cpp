#include "../include/calculos_aerodinamicos.h"
#include <cmath>

using namespace std;

// Coeficiente adiabático del aire (gamma)
double G_aire = 1.4;

// Constante específica del aire (J/kg·K)
double R_aire = 287.0;

/*
    Calcula la velocidad del sonido según la temperatura del aire.
    - Convierte temperatura de Celsius a Kelvin
    - Aplica la ecuación física del sonido
    - Convierte el resultado a nudos (kt)
*/
double calcularVelocidadSonido(double temperaturaCelsius) {

    // Conversión a Kelvin
    double tempKelvin = temperaturaCelsius + 273.15;

    // Fórmula física: a = sqrt(gamma * R * T)
    double velocidadMS = sqrt(G_aire * R_aire * tempKelvin);

    // Conversión de m/s a nudos
    return velocidadMS * 1.94384;
}

/*
    Calcula el número Mach.
    Mach = TAS / velocidad del sonido
*/
double calcularMach(double tas, double velocidadSonido) {

    // Validación de seguridad
    if (velocidadSonido <= 0) return 0.0;

    return tas / velocidadSonido;
}
