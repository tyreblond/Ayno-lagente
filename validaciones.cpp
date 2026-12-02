
#include "validaciones.h"
#include <iostream>

//------------------------------------------------
// Funcion auxiliar: Identificar letras del nombre 
//------------------------------------------------
//Comprueba si el caracter recibido es una letra 
static bool es_letra(unsigned char caracter)
{
    return (caracter >= 'A' && caracter <= 'Z') ||
           (caracter >= 'a' && caracter <= 'z');
}

//-----------------------------------------------
// Funcion: Validar nombre
//-----------------------------------------------

// Verifica que el nombre del cliente tenga caracteres permitidos
// guiones y apostrofes. Rechaza numeros y simbolos no permitidos
bool validar_nombre(const char nombre[], int longitudMaxima)
{
    if (nombre == nullptr || longitudMaxima <= 1)
        return false;

    int longitud = 0;

    while (longitud < longitudMaxima && nombre[longitud] != '\0')
        longitud++;

    if (longitud == 0 || longitud == longitudMaxima)
        return false;

    // No permitir espacios ni caracteres de control al inicio o final
    if (nombre[0] == ' ' || nombre[longitud - 1] == ' ')
        return false;

    bool tieneLetra = false;

    for (int i = 0; i < longitud; i++)
    {
        unsigned char caracter =
            static_cast<unsigned char>(nombre[i]);

        // Rechazar tabulaciones, retornos y otros controles ASCII
        if (caracter < 32 || caracter == 127)
            return false;

        // Letras 
        if (es_letra(caracter))
        {
            tieneLetra = true;
            continue;
        }

        // Espacios, guiones y apostrofes internos.
        if (caracter == ' ' || caracter == '-' || caracter == '\'')
            continue;

        // Lectura de letras acentuadas
        if (caracter == 0xC3 && i + 1 < longitud)
        {
            unsigned char siguiente =
                static_cast<unsigned char>(nombre[i + 1]);

            if ((siguiente >= 0x80 && siguiente <= 0x83) ||
                siguiente == 0x87 ||
                siguiente == 0x89 ||
                siguiente == 0x8D ||
                siguiente == 0x91 ||
                siguiente == 0x93 ||
                siguiente == 0x96 ||
                siguiente == 0x9A ||
                siguiente == 0x9C ||
                (siguiente >= 0xA0 && siguiente <= 0xA3) ||
                siguiente == 0xA7 ||
                siguiente == 0xA9 ||
                siguiente == 0xAD ||
                siguiente == 0xB1 ||
                siguiente == 0xB3 ||
                siguiente == 0xB6 ||
                siguiente == 0xBA ||
                siguiente == 0xBC)
            {
                tieneLetra = true;
                i++;
                continue;
            }
        }

        // Cualquier otro caracter no esta permitido.
        return false;
    }

    return tieneLetra;
}

//-----------------------------------------------
// Funcion: Validar numero de cliente
//-----------------------------------------------

// Parametro: numero de cliente
// Retorno: true si es positivo; false en caso contrario
bool validar_numero_cliente(int numeroCliente)
{
    return numeroCliente > 0;
}

//-----------------------------------------------
// Funcion: Validar hora
//-----------------------------------------------

// Parametros: hora y minuto
// Retorno: true si pertenecen al formato de 24 horas
bool validar_hora(int hora, int minuto)
{
    if (hora < 0 || hora > 23)
        return false;

    if (minuto < 0 || minuto > 59)
        return false;

    return true;
}

//-----------------------------------------------
// Funcion: Validar servicio
//-----------------------------------------------

// Parametro: codigo del servicio
// Retorno: true si esta entre 1 y 4
bool validar_servicio(int servicio)
{
    return servicio >= 1 && servicio <= 4;
}

//-----------------------------------------------
// Funcion: Validar tiempo estimado
//-----------------------------------------------

// Parametro: tiempo estimado de atencion
// Retorno: true si es mayor que cero
bool validar_tiempo_estimado(int tiempoEstimado)
{
    return tiempoEstimado > 0;
}

//-----------------------------------------------
// Funcion: Limpiar entrada
//-----------------------------------------------

// Descarta los caracteres restantes hasta el salto de linea
// o hasta encontrar el final de la entrada (EOF)
static void limpiar_entrada()
{
    char caracter;

    while (std::cin.get(caracter))
    {
        if (caracter == '\n')
            break;
    }
}

//-----------------------------------------------
// Funcion: Leer entero
//-----------------------------------------------

// Lee un numero entero sin permitir caracteres adicionales
// Controla entradas vacias, valores fuera de rango y EOF
// Retorno: true si la lectura fue correcta
bool leer_entero(int &valor)
{
    char entrada[50];

    std::cin.getline(entrada, 50);

    if (std::cin.bad())
        return false;

    if (std::cin.fail())
    {
        if (std::cin.eof())
            return false;

        std::cin.clear();
        limpiar_entrada();
        return false;
    }

    int i = 0;

    while (entrada[i] == ' ' || entrada[i] == '\t')
        i++;

    bool negativo = false;

    if (entrada[i] == '-' || entrada[i] == '+')
    {
        negativo = (entrada[i] == '-');
        i++;
    }

    if (entrada[i] < '0' || entrada[i] > '9')
        return false;

    long long numero = 0;

    long long limite = negativo ? 2147483648LL : 2147483647LL;

    while (entrada[i] >= '0' && entrada[i] <= '9')
    {
        int digito = entrada[i] - '0';

        if (numero > (limite - digito) / 10)
            return false;

        numero = numero * 10 + digito;
        i++;
    }

    while (entrada[i] == ' ' || entrada[i] == '\t')
        i++;

    if (entrada[i] != '\0')
        return false;

    if (negativo)
        numero = -numero;

    valor = static_cast<int>(numero);

    return true;
}

//-----------------------------------------------
// Funcion: Leer nombre 
//-----------------------------------------------

// Lee el nombre del cliente y posteriormente verifica su contenido
// Parametros: arreglo de caracteres y capacidad disponible
// Retorno: true si se pudo leer y validar correctamente
bool leer_nombre(char nombre[], int longitudMaxima)
{
    if (nombre == nullptr || longitudMaxima <= 1)
        return false;

    // Evita utilizar contenido anterior si la lectura falla
    nombre[0] = '\0';

    std::cin.getline(nombre, longitudMaxima);

    if (std::cin.bad())
        return false;

    if (std::cin.fail())
    {
        if (std::cin.eof())
            return false;

        std::cin.clear();
        limpiar_entrada();

        nombre[0] = '\0';
        return false;
    }

    return validar_nombre(nombre, longitudMaxima);
}

