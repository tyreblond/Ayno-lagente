
#include "estadisticas.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Inicializar las estadisticas
void inicializar_estadisticas(Estadisticas* estadisticas) {

    if (estadisticas == nullptr) {
        return;
    }

    estadisticas->totalClientesAtendidos = 0;
    estadisticas->tiempoTotalAtencion = 0;

    for (int i = 0; i < 4; i++) {
        estadisticas->clientesPorServicio[i] = 0;
    }
}

// Registrar un cliente atendido
bool registrar_cliente_atendido(Estadisticas* estadisticas,
                                const Cliente* cliente) {

    if (estadisticas == nullptr || cliente == nullptr) {
        return false;
    }

    // Verificar que el servicio sea valido
    if (cliente->servicio < 1 || cliente->servicio > 4) {
        return false;
    }

    // Verificar que el tiempo sea positivo
    if (cliente->tiempoEstimado <= 0) {
        return false;
    }

    // Actualizar el total de clientes
    estadisticas->totalClientesAtendidos++;

    // Acumular el tiempo de atencion
    estadisticas->tiempoTotalAtencion += cliente->tiempoEstimado;

    // Contabilizar el servicio utilizado
    estadisticas->clientesPorServicio[cliente->servicio - 1]++;

    return true;
}

// Calcular el promedio de atencion
double calcular_promedio_atencion(const Estadisticas* estadisticas) {

    if (estadisticas == nullptr ||
        estadisticas->totalClientesAtendidos == 0) {
        return 0.0;
    }

    return static_cast<double>(
        estadisticas->tiempoTotalAtencion
    ) / estadisticas->totalClientesAtendidos;
}

// Mostrar las estadisticas
void mostrar_estadisticas(const Estadisticas* estadisticas) {

    if (estadisticas == nullptr) {
        cout << "No se pueden mostrar las estadisticas."
             << endl;
        return;
    }

    cout << "\n====================================" << endl;
    cout << "       ESTADISTICAS DEL BANCO" << endl;
    cout << "====================================" << endl;

    cout << "Clientes atendidos: "
         << estadisticas->totalClientesAtendidos << endl;

    cout << "Tiempo total de atencion: "
         << estadisticas->tiempoTotalAtencion
         << " minutos" << endl;

    cout << fixed << setprecision(2);

    cout << "Promedio de atencion: "
         << calcular_promedio_atencion(estadisticas)
         << " minutos" << endl;

    cout << "\nClientes atendidos por servicio:" << endl;

    cout << "1. Deposito: "
         << estadisticas->clientesPorServicio[0] << endl;

    cout << "2. Retiro: "
         << estadisticas->clientesPorServicio[1] << endl;

    cout << "3. Pago de servicios: "
         << estadisticas->clientesPorServicio[2] << endl;

    cout << "4. Asesoria: "
         << estadisticas->clientesPorServicio[3] << endl;

    cout << "====================================" << endl;
}
