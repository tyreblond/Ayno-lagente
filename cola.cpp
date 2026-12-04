#include <iomanip>
#include <iostream>
#include "cola.h"
#include <cstring>
#include "validaciones.h"

using namespace std;
void crear_cola (Cola* cola){
	cola->inicio=0;
	cola->fin=0;
	cola->cantidad=0;
}
bool esta_vacia(const Cola* cola){
	return cola->cantidad==0;
}
bool esta_llena (const Cola* cola){
	return cola->cantidad==CAPACIDAD;
}
bool encolar (Cola* cola, Cliente cliente){
	if (esta_llena(cola)){
		cout << "Sala de espera llena." << endl;
		return false;
	}
	cola->clientes [cola->fin]=cliente;
	cola->fin=(cola->fin+1) % CAPACIDAD;
	cola->cantidad++;
	return true;
}
bool desencolar (Cola* cola, Cliente* cliente){
	if (esta_vacia(cola)){
		cout << "No hay clientes en espera." << endl;
		return false;
	}
	*cliente = cola->clientes[cola->inicio];
	cola ->inicio = (cola->inicio+1) % CAPACIDAD;
	cola->cantidad--;
	return true;
}
bool frente (const Cola* cola, Cliente* cliente){
	if (esta_vacia(cola)){
		cout << "No hay clientes en espera.";
		return false;
	}
	*cliente=cola->clientes[cola->inicio];
	return true;
}

/**
 * Proposito: registrar un cliente en la cola.
 * Parametros: puntero a Cola y al siguiente turno.
 * Retorno: true si se registro correctamente,
 * false en caso contrario.
 */
bool registrar_cliente(Cola* cola, int* siguienteTurno)
{
    if (esta_llena(cola))
    {
        cout << "\nSala de espera llena.\n";
        return false;
    }

    Cliente cliente{};

    cout << "\n========================================\n";
    cout << "         REGISTRO DE CLIENTE\n";
    cout << "========================================\n";

    if (!capturar_cliente(&cliente))
    {
        cout << "\nRegistro cancelado.\n";
        return false;
    }

    cliente.numeroCliente = *siguienteTurno;

    if (encolar(cola, cliente))
    {
        (*siguienteTurno)++;

        cout << "\nCliente registrado correctamente.\n";

        mostrar_cliente(&cliente);

        return true;
    }

    return false;
}

/**
 * Proposito: mostrar los clientes en espera.
 * Parametros: puntero constante a Cola.
 * Retorno: ninguno.
 */
void mostrar_cola(const Cola* cola)
{
    cout << "\n=================================================\n";
    cout << "                COLA DE ESPERA\n";
    cout << "=================================================\n";

    cout << "Ocupacion: " << cola->cantidad
         << " / " << CAPACIDAD << endl;

    cout << "Estado: [";

    for (int i = 0; i < CAPACIDAD; i++)
    {
        if (i < cola->cantidad)
            cout << "#";
        else
            cout << "-";
    }

    cout << "]\n";

    if (esta_vacia(cola))
    {
        cout << "\nNo hay clientes en espera.\n";
        return;
    }

    for (int i = 0; i < cola->cantidad; i++)
    {
        int posicion = (cola->inicio + i) % CAPACIDAD;

        cout << "\n----------------------------------------\n";
        cout << "Posicion en espera: " << i + 1 << endl;

        mostrar_cliente(&cola->clientes[posicion]);
    }

    cout << "\n========================================\n";
}

/**
 * Proposito: convertir letras ASCII a minusculas.
 * Parametros: arreglo de caracteres.
 * Retorno: ninguno.
 */
static void convertir_minusculas(char texto[])
{
    for (int i = 0; texto[i] != '\0'; i++)
    {
        if (texto[i] >= 'A' && texto[i] <= 'Z')
        {
            texto[i] = texto[i] + ('a' - 'A');
        }
    }
}

/**
 * Proposito: buscar clientes en espera por nombre.
 * Parametros: puntero constante a Cola.
 * Retorno: ninguno.
 */
void buscar_clientes(const Cola* cola)
{
    if (esta_vacia(cola))
    {
        cout << "\nNo hay clientes en espera.\n";
        return;
    }

    char nombreBuscado[MAX_NOMBRE];
    char nombreCliente[MAX_NOMBRE];

    int coincidencias = 0;

    cout << "\n========================================\n";
    cout << "          BUSQUEDA DE CLIENTES\n";
    cout << "========================================\n";

    cout << "\nIngrese el nombre a buscar: ";

    while (!leer_nombre(nombreBuscado, MAX_NOMBRE))
    {
        if (cin.eof() || cin.bad())
            return;

        cout << "Nombre invalido. Intente nuevamente: ";
    }

    convertir_minusculas(nombreBuscado);

    for (int i = 0; i < cola->cantidad; i++)
    {
        int posicion = (cola->inicio + i) % CAPACIDAD;

        strcpy(nombreCliente,
               cola->clientes[posicion].nombreCompleto);

        convertir_minusculas(nombreCliente);

        if (strstr(nombreCliente, nombreBuscado) != nullptr)
        {
            coincidencias++;

            cout << "\n----------------------------------------\n";
            cout << "Posicion en espera: " << i + 1 << endl;

            mostrar_cliente(&cola->clientes[posicion]);
        }
    }

    if (coincidencias == 0)
    {
        cout << "\nNo se encontraron clientes.\n";
    }
    else
    {
        cout << "\nCoincidencias encontradas: "
             << coincidencias << endl;
    }
}
