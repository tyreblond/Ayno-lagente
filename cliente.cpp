#include <iostream>
#include <iomanip>
#include "cliente.h"
#include "validaciones.h"

using namespace std;
/**
 * Proposito: capturar y validar los datos del cliente.
 * Parametros: puntero a la estructura Cliente.
 * Retorno: true si la captura fue correcta,
 * false si no fue posible continuar.
 */
bool capturar_cliente(Cliente* cliente)
{
    // Capturar nombre.
    cout << "\nNombre completo: ";

    while (!leer_nombre(cliente->nombreCompleto, MAX_NOMBRE))
    {
        if (cin.eof() || cin.bad())
            return false;

        cout << "Nombre invalido. Intente nuevamente.\n";
        cout << "Nombre completo: ";
    }

    // Capturar hora de llegada.
    do
    {
        cout << "\nHora de llegada (0-23): ";

        while (!leer_entero(cliente->llegada.hora))
        {
            if (cin.eof() || cin.bad())
                return false;

            cout << "Ingrese una hora valida: ";
        }

        cout << "Minutos (0-59): ";

        while (!leer_entero(cliente->llegada.minuto))
        {
            if (cin.eof() || cin.bad())
                return false;

            cout << "Ingrese minutos validos: ";
        }

        if (!validar_hora(cliente->llegada.hora,
                         cliente->llegada.minuto))
        {
            cout << "Hora de llegada invalida.\n";
        }

    } while (!validar_hora(cliente->llegada.hora,
                           cliente->llegada.minuto));

    // Capturar servicio.
    cout << "\nSERVICIOS DISPONIBLES\n";
    cout << "1. Deposito\n";
    cout << "2. Retiro\n";
    cout << "3. Pago de servicios\n";
    cout << "4. Asesoria\n";

    cout << "\nSeleccione el servicio: ";

    while (!leer_entero(cliente->servicio) ||
           !validar_servicio(cliente->servicio))
    {
        if (cin.eof() || cin.bad())
            return false;

        cout << "Servicio invalido. Intente nuevamente: ";
    }

    // Capturar tiempo estimado de atencion.
    cout << "\nTiempo estimado de atencion (minutos): ";

    while (!leer_entero(cliente->tiempoEstimado) ||
           !validar_tiempo_estimado(cliente->tiempoEstimado))
    {
        if (cin.eof() || cin.bad())
            return false;

        cout << "Tiempo invalido. Intente nuevamente: ";
    }

    return true;
}

/**
 * Proposito: obtener el nombre del servicio.
 * Parametros: codigo numerico del servicio.
 * Retorno: cadena de caracteres con el nombre.
 */
const char* nombre_servicio(int servicio)
{
    switch (servicio)
    {
        case 1:
            return "Deposito";

        case 2:
            return "Retiro";

        case 3:
            return "Pago de servicios";

        case 4:
            return "Asesoria";

        default:
            return "Desconocido";
    }
}

/**
 * Proposito: mostrar los datos de un cliente.
 * Parametros: puntero constante a Cliente.
 * Retorno: ninguno.
 */
void mostrar_cliente(const Cliente* cliente)
{
    cout << "\nNumero de cliente: "
         << setfill('0') << setw(3)
         << cliente->numeroCliente
         << setfill(' ') << endl;

    cout << "Nombre: "
         << cliente->nombreCompleto << endl;

    cout << "Hora de llegada: "
         << setfill('0') << setw(2)
         << cliente->llegada.hora << ":"
         << setw(2)
         << cliente->llegada.minuto
         << setfill(' ') << endl;

    cout << "Servicio: "
         << nombre_servicio(cliente->servicio)
         << endl;

    cout << "Tiempo estimado: "
         << cliente->tiempoEstimado
         << " minutos\n";
}
