#include <iostream>
#include <string>
#include <limits>

using namespace std;



struct Estudiante
{
    string nombre;
    string apellido;
    int edad;
    string dni;

    string cursos[7];
    int cantidadCursos;

    int numeroTurno;
    float deuda;

    bool pagoRealizado;
    bool matriculado;

    Estudiante *siguiente;
};


struct NodoCola
{
    string dni;
    int numeroTurno;

    NodoCola *siguiente;
};

struct Cola
{
    NodoCola *frente;
    NodoCola *final;
};



struct NodoPila
{
    string descripcion;
    NodoPila *siguiente;
};

// ==========================================
// VARIABLES GLOBALES
// ==========================================

Estudiante *listaEstudiantes = NULL;

Cola colaTurnos = {NULL, NULL};

NodoPila *pilaHistorial = NULL;

int contadorTurnos = 0;

const float PRECIO_CURSO = 150.0;


int leerEntero()
{
    int numero;

    while (!(cin >> numero))
    {
        cout << "Ingrese un numero valido: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return numero;
}

string leerTexto()
{
    string texto;
    getline(cin, texto);
    return texto;
}


void registrarHistorial(string descripcion)
{
    NodoPila *nuevo = new NodoPila;

    (*nuevo).descripcion = descripcion;
    (*nuevo).siguiente = pilaHistorial;

    pilaHistorial = nuevo;
}

void mostrarHistorial()
{
    if (pilaHistorial == NULL)
    {
        cout << "\nNo hay operaciones registradas.\n";
        return;
    }

    NodoPila *actual = pilaHistorial;

    cout << "\n===== HISTORIAL DE OPERACIONES =====\n";

    while (actual != NULL)
    {
        cout << "- " << (*actual).descripcion << endl;
        actual = (*actual).siguiente;
    }
}
