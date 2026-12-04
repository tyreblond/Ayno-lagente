#ifndef CLIENTE_H
#define CLIENTE_H

// Longitud maxima para el nombre.
const int MAX_NOMBRE = 100;

// La hora esta en formato de 24 horas.
struct Hora
{
    int hora;
    int minuto;
};

// Datos del cliente.
struct Cliente
{
    int numeroCliente;
    char nombreCompleto[MAX_NOMBRE];
    Hora llegada;
    int servicio;
    int tiempoEstimado;
};
// Captura y valida los datos de un cliente.
bool capturar_cliente(Cliente* cliente);
// Funciones de gestion de clientes.
const char* nombre_servicio(int servicio);
void mostrar_cliente(const Cliente* cliente);
#endif
