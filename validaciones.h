
#ifndef VALIDACIONES_H
#define VALIDACIONES_H

// Comprueba que el nombre no este vacio
// y que respete la longitud maxima
bool validar_nombre(const char nombre[], int longitudMaxima);

// Comprueba que el numero de cliente sea positivo
bool validar_numero_cliente(int numeroCliente);

// Comprueba que la hora y los minutos sean validos
bool validar_hora(int hora, int minuto);

// Comprueba que el servicio este entre 1 y 4
bool validar_servicio(int servicio);

// Comprueba que el tiempo estimado sea positivo
bool validar_tiempo_estimado(int tiempoEstimado);

// Lee un numero entero y controla entradas incorrectas
bool leer_entero(int &valor);

// Lee un nombre y comprueba su longitud
bool leer_nombre(char nombre[], int longitudMaxima);

#endif

