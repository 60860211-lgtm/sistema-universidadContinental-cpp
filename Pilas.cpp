
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// estructura nodo pila//

struct NodoPila
{
    string descripcionAccion;
    string codigoAfectado;
    NodoPila *siguiente;
};

// varible cima//

NodoPila *cima = NULL;
// registrar accion//

NodoPila *apilarAccion(NodoPila *cima, string descripcion, string codigo)
{

    NodoPila *nuevo = new NodoPila;

    (*nuevo).descripcionAccion = descripcion;
    (*nuevo).codigoAfectado = codigo;

    (*nuevo).siguiente = cima;
    cima = nuevo;

    cout << "\nAccion registrada correctamente.\n";

    return cima;
}
// mostrar historial//

void mostrarHistorial(NodoPila *cima)
{

    if (cima == NULL)
    {
        cout << "\nEl historial esta vacio.\n";
        return;
    }

    NodoPila *actual = cima;

    cout << "\n===== HISTORIAL DE OPERACIONES =====\n";

    while (actual != NULL)
    {

        cout << "\nAccion: " << (*actual).descripcionAccion;
        cout << "\nCodigo afectado: " << (*actual).codigoAfectado;
        cout << "\n-----------------------------\n";

        actual = (*actual).siguiente;
    }
}
// busqueda por codigo//

void buscarAccion(NodoPila *cima)
{

    if (cima == NULL)
    {
        cout << "\nEl historial esta vacio.\n";
        return;
    }

    string codigo;
    bool encontrado = false;

    cout << "\nIngrese el codigo del alumno: ";
    cin >> codigo;

    NodoPila *actual = cima;

    while (actual != NULL)
    {

        if ((*actual).codigoAfectado == codigo)
        {

            cout << "\nAccion encontrada:";
            cout << "\nDescripcion: " << (*actual).descripcionAccion;
            cout << "\nCodigo: " << (*actual).codigoAfectado << endl;

            encontrado = true;
        }

        actual = (*actual).siguiente;
    }

    if (encontrado == false)
    {
        cout << "\nNo se encontraron acciones para ese codigo.\n";
    }
}
// deshacer accion//

NodoPila *deshacerUltimaAccion(NodoPila *cima)
{

    if (cima == NULL)
    {
        cout << "\nNo existen acciones para deshacer.\n";
        return cima;
    }

    NodoPila *temp = cima;

    cout << "\n===== DESHACER OPERACION =====\n";

    cout << "Accion retirada: "
         << (*temp).descripcionAccion << endl;

    cout << "Codigo afectado: "
         << (*temp).codigoAfectado << endl;

    cima = (*cima).siguiente;

    delete temp;

    cout << "\nAccion retirada del historial.\n";

    return cima;
}
// ver elemento superior//

void verElementoSuperior(NodoPila *cima)
{

    if (cima == NULL)
    {
        cout << "\nLa pila esta vacia.\n";
        return;
    }

    cout << "\n===== ELEMENTO SUPERIOR =====\n";

    cout << "Accion: " << (*cima).descripcionAccion << endl;
    cout << "Codigo: " << (*cima).codigoAfectado << endl;
}
// veriicar si la pila esta vacia//

bool estaVacia(NodoPila *cima)
{

    return cima == NULL;
}
// mostrr tamaño de la pila//

int tamanioPila(NodoPila *cima)
{

    int contador = 0;

    NodoPila *actual = cima;

    while (actual != NULL)
    {

        contador++;

        actual = (*actual).siguiente;
    }

    return contador;
}
// eliminar elementos//

NodoPila *liberarPila(NodoPila *cima)
{

    while (cima != NULL)
    {

        NodoPila *temp = cima;

        cima = (*cima).siguiente;

        delete temp;
    }

    return cima;
}
// ejecutor//

int main()
{

    int opcion;
    string descripcion;
    string codigo;
    char confirmar;

    do
    {

        cout << "\n================================\n";
        cout << "     PILA DE AUDITORIA LIFO\n";
        cout << "================================\n";

        cout << "\n1. Registrar accion (PUSH)";
        cout << "\n2. Mostrar historial";
        cout << "\n3. Buscar accion";
        cout << "\n4. Deshacer ultima accion (POP)";
        cout << "\n5. Ver elemento superior (TOP)";
        cout << "\n6. Verificar si la pila esta vacia";
        cout << "\n7. Mostrar tamano de la pila";
        cout << "\n8. Eliminar todos los elementos";
        cout << "\n0. Salir";

        cout << "\n\nSeleccione una opcion: ";

        if (!(cin >> opcion))
        {

            cout << "\nEntrada incorrecta. Ingrese un numero.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion)
        {

        case 1:

            cout << "\nIngrese la descripcion de la accion: ";
            getline(cin, descripcion);

            cout << "Ingrese el codigo del alumno: ";
            getline(cin, codigo);

            cima = apilarAccion(cima, descripcion, codigo);

            break;

        case 2:

            mostrarHistorial(cima);

            break;

        case 3:

            buscarAccion(cima);

            break;

        case 4:

            cima = deshacerUltimaAccion(cima);

            break;

        case 5:

            verElementoSuperior(cima);

            break;

        case 6:

            if (estaVacia(cima))
            {
                cout << "\nLa pila esta vacia.\n";
            }
            else
            {
                cout << "\nLa pila contiene elementos.\n";
            }

            break;

        case 7:

            cout << "\nCantidad de elementos: "
                 << tamanioPila(cima) << endl;

            break;

        case 8:

            cout << "\nDesea eliminar todo el historial? (S/N): ";
            cin >> confirmar;

            if (confirmar == 'S' || confirmar == 's')
            {

                cima = liberarPila(cima);

                cout << "\nSe eliminaron todos los elementos.\n";
            }
            else
            {

                cout << "\nOperacion cancelada.\n";
            }

            break;

        case 0:

            cout << "\nSaliendo del modulo de auditoria...\n";

            break;

        default:

            cout << "\nOpcion incorrecta.\n";
        }

    } while (opcion != 0);

    cima = liberarPila(cima);

    return 0;
}
