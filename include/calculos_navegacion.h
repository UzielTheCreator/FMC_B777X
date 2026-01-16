#ifndef calculos_nagecacion_h
#define calculos_nagecacion_h

// Calcula la velocidad respecto al suelo (Ground Speed)
double calcularVel_suelo(double tas, double headingRad,
                         double vel_viento, double vientoDirRad);

// Calcula el track real considerando el viento
double calcularTrack(double tas, double headingRad,
                     double vel_viento, double vientoDirRad);

// Actualiza la posición geográfica del avión (1 segundo)
void actualizarPosicion(double Vel_suelo, double trackRad,
                        double *lat, double *lon);

#endif
