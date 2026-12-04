#include <iostream>
#include <iomanip>
#include "cliente.h"
#include "cola.h"
#include "validaciones.h"

using namespace std;

/**
 * Proposito: mostrar el menu principal.
 * Parametros: puntero constante a Cola y siguiente turno.
 * Retorno: ninguno.
 */
void mostrar_menu(const Cola* cola, int siguienteTurno)
{
    cout << "\n================================================\n";
    cout << "              AY NO, LA GENTE\n";
    cout << "        SIMULADOR DE COLAS BANCARIAS\n";
    cout << "           UNAH | DIA-295 | 2026\n";
    cout << "================================================\n";

    cout << "Clientes en espera: "
         << setfill('0') << setw(2)
         << cola->cantidad << " / "
         << setw(2) << CAPACIDAD
         << setfill(' ') << endl;

    cout << "Proximo turno: "
         << setfill('0') << setw(3)
         << siguienteTurno
         << setfill(' ') << endl;

    cout << "------------------------------------------------\n";

    cout << "[1] Registrar cliente\n";
    cout << "[2] Atender siguiente cliente\n";
    cout << "[3] Mostrar cola de espera\n";
    cout << "[4] Buscar cliente por nombre\n";
    cout << "[5] Reporte de jornada\n";
    cout << "[6] Salir del sistema\n";

    cout << "------------------------------------------------\n";
    cout << "Seleccione una opcion: ";
}

/**
 * Proposito: controlar la ejecucion del simulador.
 * Parametros: ninguno.
 * Retorno: 0 al finalizar correctamente.
 */
int main()
{
    Cola fila;
    Cliente atendido;

    int siguienteTurno = 1;
    int opcion = 0;

    crear_cola(&fila);

    do
    {
        mostrar_menu(&fila, siguienteTurno);

        while (!leer_entero(opcion) ||
               opcion < 1 || opcion > 6)
        {
            if (cin.eof() || cin.bad())
                return 0;

            cout << "Opcion invalida. Intente nuevamente: ";
        }

        switch (opcion)
        {
            case 1:
                registrar_cliente(&fila, &siguienteTurno);
                break;

            case 2:
                // Atencion provisional para pruebas.
                if (desencolar(&fila, &atendido))
                {
                    cout << "\nCLIENTE LLAMADO A CAJA\n";
                    mostrar_cliente(&atendido);
                }
                break;

            case 3:
                mostrar_cola(&fila);
                break;

            case 4:
                buscar_clientes(&fila);
                break;

            case 5:
                // Pendiente de integrar las estadisticas.
                cout << "\nModulo de estadisticas pendiente.\n";
                break;

            case 6:
                cout << "\nGracias por utilizar el sistema.\n";
                cout << "Jornada finalizada.\n";
                break;
        }

        if (cin.eof() || cin.bad())
            return 0;

    } while (opcion != 6);

    return 0;
}

