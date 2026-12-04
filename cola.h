#ifndef COLA_H
#define COLA_H

#include "cliente.h"

// Capacidad maxima de la sala de espera.
const int CAPACIDAD = 5;

// Implementamos una cola circular.
struct Cola
{
    Cliente clientes[CAPACIDAD];
    int inicio;
    int fin;
    int cantidad;
};
// Operaciones canonicas del TDA Cola.
void crear_cola(Cola* cola);

bool encolar(Cola* cola, Cliente cliente);

bool desencolar(Cola* cola, Cliente* cliente);

bool frente(const Cola* cola, Cliente* cliente);

bool esta_vacia(const Cola* cola);

bool esta_llena(const Cola* cola);

bool registrar_cliente(Cola* cola, int* siguienteTurno);

void mostrar_cola(const Cola* cola);

void buscar_clientes(const Cola* cola);
#endif
