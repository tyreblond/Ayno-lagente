
#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include "cliente.h"

// Estructura para almacenar las estadisticas
struct Estadisticas {
    int totalClientesAtendidos;
    long long tiempoTotalAtencion;
    int clientesPorServicio[4];
};

// Inicializa las estadisticas
void inicializar_estadisticas(Estadisticas* estadisticas);

// Registra un cliente que ya fue atendido
bool registrar_cliente_atendido(Estadisticas* estadisticas,
                                const Cliente* cliente);

// Calcula el promedio de tiempo de atencion
double calcular_promedio_atencion(const Estadisticas* estadisticas);

// Muestra las estadisticas en consola
void mostrar_estadisticas(const Estadisticas* estadisticas);

#endif
