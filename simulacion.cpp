
#include "simulacion.h"
#include <iostream>
#include <climits>

using namespace std;

bool simular_atencion(Cola* cola, Cliente* clienteAtendido,
                      int* tiempoTranscurrido) {

    // Verificar que los punteros sean validos
    if (cola == nullptr || clienteAtendido == nullptr ||
        tiempoTranscurrido == nullptr) {
        return false;
    }

    // Consultar al siguiente cliente sin retirarlo
    Cliente siguiente;

    if (!frente(cola, &siguiente)) {
        return false;
    }

    // Verificar que el tiempo estimado sea positivo
    if (siguiente.tiempoEstimado <= 0 ||
        *tiempoTranscurrido < 0 ||
        *tiempoTranscurrido > INT_MAX - siguiente.tiempoEstimado) {
        return false;
    }

    // Retirar al cliente de la cola
    if (!desencolar(cola, clienteAtendido)) {
        return false;
    }

    // Acumular el tiempo de atencion
    *tiempoTranscurrido += clienteAtendido->tiempoEstimado;

    return true;
}
