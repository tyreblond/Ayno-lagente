#include <iostream>
#include "cola.h"

using namespace std;
/**
Proposito: inicializar la cola circular.
Parametros: se envia un puntero al struct cola.
*/
void crear_cola (Cola* cola){
	cola->inicio=0;
	cola->fin=0;
	cola->cantidad=0;
}
/**
 Proposito: verificar si la cola creada se encuentra vacia.
 Parametros: puntero constante al struct cola.
 Retorno: true si esta vacia, false en caso contrario.
	*/
bool esta_vacia(const Cola* cola){
	return cola->cantidad==0;
}
/**
Proposito: verificar si la cola creada se encuentra vacia.
Parametros: puntero constante al struct cola.
Retorno: true si esta llena, false de caso contrario.
	*/
bool esta_llena (const Cola* cola){
	return cola->cantidad==CAPACIDAD;
}
/**
Proposito: insertar a un cliente al final de la cola.
Parametros: puntero a cola y cliente a insertar.
Retorno: true si se inserto al cliente en la cola, false si estaba llena.
	*/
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
/**
Proposito: extraer al primer cliente de la cola.
Parametros: puntero a cola y puntero al cliente extraido.
Retorno: true si se extrajo, false si no habia clientes que extraer.
	*/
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
/**
Proposito: consultar al primer cliente sin extraerlo.
Parametros: puntero constante a cola y puntero a cliente.
Retorno: true si existe un cliente, false si esta vacia.
	*/
bool frente (const Cola* cola, Cliente* cliente){
	if (esta_vacia(cola)){
		cout << "No hay clientes en espera.";
		return false;
	}
	*cliente=cola->clientes[cola->inicio];
	return true;
}
