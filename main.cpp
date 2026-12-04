
#include <iostream>
#include <iomanip>

#include "cliente.h"
#include "cola.h"
#include "validaciones.h"
#include "simulacion.h"
#include "estadistica.h"

using namespace std;

// Mostrar el menu principal.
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

int main()
{
    Cola fila;
    Cliente atendido;
    Estadisticas estadisticas;

    int siguienteTurno = 1;
    int opcion = 0;
    int tiempoTranscurrido = 0;
    int confirmacion = 0;

    bool actividadRealizada = false;
    bool terminar = false;

    // Inicializar estructuras.
    crear_cola(&fila);
    inicializar_estadisticas(&estadisticas);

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
            {
                // Registrar cliente.
                if (registrar_cliente(&fila, &siguienteTurno))
                {
                    actividadRealizada = true;
                }

                break;
            }

            case 2:
            {
                // Simular atencion del siguiente cliente.
                if (simular_atencion(
                        &fila,
                        &atendido,
                        &tiempoTranscurrido))
                {
                    actividadRealizada = true;

                    cout << "\n========================================\n";
                    cout << "       CLIENTE ATENDIDO CORRECTAMENTE\n";
                    cout << "========================================\n";

                    mostrar_cliente(&atendido);

                    // Actualizar estadisticas.
                    if (registrar_cliente_atendido(
                            &estadisticas,
                            &atendido))
                    {
                        cout << "\nAtencion registrada correctamente.\n";

                        cout << "Tiempo simulado acumulado: "
                             << tiempoTranscurrido
                             << " minutos.\n";
                    }
                    else
                    {
                        cout << "\nERROR: No se pudo registrar "
                             << "la estadistica.\n";
                    }
                }
                else
                {
                    cout << "\nNo hay clientes pendientes de atencion.\n";
                }

                break;
            }

            case 3:
            {
                mostrar_cola(&fila);
                break;
            }

            case 4:
            {
                buscar_clientes(&fila);
                break;
            }

            case 5:
            {
                cout << "\n========================================\n";
                cout << "          REPORTE DE JORNADA\n";
                cout << "========================================\n";

                cout << "Clientes pendientes: "
                     << fila.cantidad << endl;

                cout << "Clientes atendidos: "
                     << estadisticas.totalClientesAtendidos << endl;

                cout << "Tiempo simulado acumulado: "
                     << tiempoTranscurrido
                     << " minutos.\n";

                mostrar_estadisticas(&estadisticas);

                break;
            }

            case 6:
            {
                // Validar que exista actividad antes de cerrar.
                if (!actividadRealizada)
                {
                    cout << "\n========================================\n";
                    cout << "       NO SE PUEDE CERRAR LA JORNADA\n";
                    cout << "========================================\n";

                    cout << "Debe registrar o atender al menos "
                         << "un cliente antes de salir.\n";

                    break;
                }

                // Confirmar cierre si quedan clientes pendientes.
                if (fila.cantidad > 0)
                {
                    cout << "\nADVERTENCIA: Hay "
                         << fila.cantidad
                         << " cliente(s) pendientes.\n";

                    cout << "Desea cerrar la jornada de todas formas?\n";
                    cout << "[1] Si\n";
                    cout << "[2] No, regresar al menu\n";
                    cout << "Seleccione: ";

                    while (!leer_entero(confirmacion) ||
                           (confirmacion != 1 && confirmacion != 2))
                    {
                        if (cin.eof() || cin.bad())
                            return 0;

                        cout << "Seleccione 1 o 2: ";
                    }

                    if (confirmacion == 2)
                    {
                        cout << "\nRegresando al menu principal...\n";
                        break;
                    }
                }

                // Mostrar cierre de jornada.
                cout << "\n========================================\n";
                cout << "             CIERRE DE JORNADA\n";
                cout << "========================================\n";

                cout << "Clientes pendientes: "
                     << fila.cantidad << endl;

                cout << "Clientes atendidos: "
                     << estadisticas.totalClientesAtendidos << endl;

                cout << "Tiempo total de atencion: "
                     << estadisticas.tiempoTotalAtencion
                     << " minutos.\n";

                cout << "\nGracias por utilizar el sistema.\n";
                cout << "Jornada finalizada.\n";

                terminar = true;

                break;
            }
        }

        if (cin.eof() || cin.bad())
            return 0;

    } while (!terminar);

    return 0;
}
