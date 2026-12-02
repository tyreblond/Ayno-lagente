#include <iostream>
#include "cola.h"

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