#ifndef SIMULACION_H
#define SIMULACION_H

#include "cola.h"

// Procesa al siguiente cliente de la cola
bool simular_atencion(Cola* cola, Cliente* clienteAtendido,
                      int* tiempoTranscurrido);



#endif
