#ifndef calculos_aerodinamicos_h
#define calculos_aerodinamicos_h

// Calcula la velocidad del sonido en función de la temperatura (°C)
// Retorna la velocidad del sonido en nudos (kt)
double calcularVelocidadSonido(double temperaturaCelsius);

// Calcula el número Mach a partir de la TAS y la velocidad del sonido
double calcularMach(double tas, double velocidadSonido);

#endif
