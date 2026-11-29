#include <iostream>
#include <string>
#include <limits>

using namespace std;

// ==========================================
// ESTRUCTURA DEL ESTUDIANTE
// ==========================================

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

// ==========================================
// ESTRUCTURA DE LA COLA DE TURNOS
// ==========================================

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

// ==========================================
// ESTRUCTURA DE LA PILA DE HISTORIAL
// ==========================================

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

// ==========================================
// FUNCIONES PARA LEER DATOS
// ==========================================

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

// ==========================================
// FUNCIONES DE LA PILA
// ==========================================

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

// ==========================================
// FUNCIONES DE LA LISTA DE ESTUDIANTES
// ==========================================

Estudiante *buscarEstudiante(string dni)
{
    Estudiante *actual = listaEstudiantes;

    while (actual != NULL)
    {
        if ((*actual).dni == dni)
        {
            return actual;
        }

        actual = (*actual).siguiente;
    }

    return NULL;
}

void registrarEstudiante()
{
    Estudiante *nuevo = new Estudiante;

    cout << "\n===== REGISTRAR ESTUDIANTE =====\n";

    cout << "Nombre: ";
    (*nuevo).nombre = leerTexto();

    cout << "Apellido: ";
    (*nuevo).apellido = leerTexto();

    cout << "Edad: ";
    (*nuevo).edad = leerEntero();

    while ((*nuevo).edad <= 0)
    {
        cout << "Ingrese una edad valida: ";
        (*nuevo).edad = leerEntero();
    }

    cout << "DNI: ";
    (*nuevo).dni = leerTexto();

    if (buscarEstudiante((*nuevo).dni) != NULL)
    {
        cout << "\nYa existe un estudiante con ese DNI.\n";
        delete nuevo;
        return;
    }

    cout << "\nCantidad de cursos que llevara (1-7): ";
    (*nuevo).cantidadCursos = leerEntero();

    while ((*nuevo).cantidadCursos < 1 ||
           (*nuevo).cantidadCursos > 7)
    {
        cout << "Ingrese una cantidad entre 1 y 7: ";
        (*nuevo).cantidadCursos = leerEntero();
    }

    for (int i = 0; i < (*nuevo).cantidadCursos; i++)
    {
        cout << "Nombre del curso " << i + 1 << ": ";
        (*nuevo).cursos[i] = leerTexto();
    }

    // Datos iniciales de matricula

    (*nuevo).deuda = (*nuevo).cantidadCursos * PRECIO_CURSO;
    (*nuevo).pagoRealizado = false;
    (*nuevo).matriculado = false;

    // Asignar turno

    contadorTurnos++;

    (*nuevo).numeroTurno = contadorTurnos;

    // Insertar estudiante al final de la lista

    (*nuevo).siguiente = NULL;

    if (listaEstudiantes == NULL)
    {
        listaEstudiantes = nuevo;
    }
    else
    {
        Estudiante *actual = listaEstudiantes;

        while ((*actual).siguiente != NULL)
        {
            actual = (*actual).siguiente;
        }

        (*actual).siguiente = nuevo;
    }

    // Registrar turno en la cola

    NodoCola *nuevoTurno = new NodoCola;

    (*nuevoTurno).dni = (*nuevo).dni;
    (*nuevoTurno).numeroTurno = (*nuevo).numeroTurno;
    (*nuevoTurno).siguiente = NULL;

    if (colaTurnos.frente == NULL)
    {
        colaTurnos.frente = nuevoTurno;
        colaTurnos.final = nuevoTurno;
    }
    else
    {
        (*colaTurnos.final).siguiente = nuevoTurno;
        colaTurnos.final = nuevoTurno;
    }

    registrarHistorial("Registro del estudiante con DNI: " + (*nuevo).dni);

    cout << "\nEstudiante registrado correctamente.\n";
    cout << "Turno asignado: T-";

    if ((*nuevo).numeroTurno < 10)
        cout << "00";
    else if ((*nuevo).numeroTurno < 100)
        cout << "0";

    cout << (*nuevo).numeroTurno << endl;

    cout << "Costo por curso: S/ " << PRECIO_CURSO << endl;
    cout << "Cantidad de cursos: " << (*nuevo).cantidadCursos << endl;
    cout << "Deuda inicial: S/ " << (*nuevo).deuda << endl;
}

// ==========================================
// FUNCIONES DE LA COLA DE TURNOS
// ==========================================

void mostrarTurnos()
{
    if (colaTurnos.frente == NULL)
    {
        cout << "\nNo hay turnos pendientes.\n";
        return;
    }

    NodoCola *actual = colaTurnos.frente;

    cout << "\n===== TURNOS PENDIENTES =====\n";

    while (actual != NULL)
    {
        cout << "Turno: T-";

        if ((*actual).numeroTurno < 10)
            cout << "00";
        else if ((*actual).numeroTurno < 100)
            cout << "0";

        cout << (*actual).numeroTurno;

        cout << " | DNI: " << (*actual).dni << endl;

        actual = (*actual).siguiente;
    }
}

void atenderTurno()
{
    if (colaTurnos.frente == NULL)
    {
        cout << "\nNo hay estudiantes pendientes de atencion.\n";
        return;
    }

    NodoCola *atendido = colaTurnos.frente;

    cout << "\n===== ATENDIENDO TURNO =====\n";

    cout << "Turno: T-" << (*atendido).numeroTurno << endl;

    cout << "DNI: " << (*atendido).dni << endl;

    Estudiante *estudiante = buscarEstudiante((*atendido).dni);

    if (estudiante != NULL)
    {
        cout << "Estudiante: "
             << (*estudiante).nombre << " "
             << (*estudiante).apellido << endl;

        cout << "Deuda: S/ " << (*estudiante).deuda << endl;

        if ((*estudiante).matriculado)
        {
            cout << "Estado: MATRICULADO\n";
        }
        else
        {
            cout << "Estado: PENDIENTE DE PAGO\n";
        }
    }

    // Retirar el turno de la cola

    colaTurnos.frente = (*colaTurnos.frente).siguiente;

    if (colaTurnos.frente == NULL)
    {
        colaTurnos.final = NULL;
    }

    delete atendido;

    registrarHistorial("Atencion del turno del DNI: " +
                       (estudiante != NULL ? (*estudiante).dni : "desconocido"));
}

// ==========================================
// FUNCION PARA REGISTRAR EL PAGO
// ==========================================

void registrarPago()
{
    string dni;

    cout << "\n===== REGISTRAR PAGO DE MATRICULA =====\n";

    cout << "Ingrese el DNI del estudiante: ";
    dni = leerTexto();

    Estudiante *estudiante = buscarEstudiante(dni);

    if (estudiante == NULL)
    {
        cout << "\nNo se encontro al estudiante.\n";
        return;
    }

    cout << "\nEstudiante: "
         << (*estudiante).nombre << " "
         << (*estudiante).apellido << endl;

    cout << "Deuda actual: S/ " << (*estudiante).deuda << endl;

    if ((*estudiante).matriculado)
    {
        cout << "\nEl estudiante ya se encuentra matriculado.\n";
        return;
    }

    float costoTotal = (*estudiante).cantidadCursos * PRECIO_CURSO;

    cout << "\nCosto por curso: S/ " << PRECIO_CURSO << endl;
    cout << "Cantidad de cursos: "
         << (*estudiante).cantidadCursos << endl;
    cout << "Costo total de matricula: S/ "
         << costoTotal << endl;

    cout << "\nIngrese el monto pagado: S/ ";

    float pago;
    cin >> pago;

    while (pago < 0)
    {
        cout << "Ingrese un monto valido: ";
        cin >> pago;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (pago != costoTotal)
    {
        cout << "\nEl pago debe ser exactamente S/ "
             << costoTotal << ".\n";
        cout << "La deuda sigue pendiente.\n";
        return;
    }

    // Cancelar deuda y matricular automaticamente

    (*estudiante).deuda = 0;
    (*estudiante).pagoRealizado = true;
    (*estudiante).matriculado = true;

    registrarHistorial("Pago de matricula y matriculacion del DNI: " + dni);

    cout << "\nPago registrado correctamente.\n";
    cout << "La deuda ha sido cancelada.\n";
    cout << "El estudiante ha sido matriculado automaticamente.\n";
}

// ==========================================
// MOSTRAR INFORMACION DE UN ESTUDIANTE
// ==========================================

void mostrarInformacion(Estudiante *estudiante)
{
    cout << "\n===== INFORMACION DEL ESTUDIANTE =====\n";

    cout << "Nombre: " << (*estudiante).nombre << endl;
    cout << "Apellido: " << (*estudiante).apellido << endl;
    cout << "Edad: " << (*estudiante).edad << endl;
    cout << "DNI: " << (*estudiante).dni << endl;

    cout << "Turno: T-" << (*estudiante).numeroTurno << endl;

    cout << "\nCursos registrados:\n";

    for (int i = 0; i < (*estudiante).cantidadCursos; i++)
    {
        cout << i + 1 << ". "
             << (*estudiante).cursos[i] << endl;
    }

    cout << "\nCosto por curso: S/ " << PRECIO_CURSO << endl;
    cout << "Costo total de matricula: S/ "
         << (*estudiante).cantidadCursos * PRECIO_CURSO << endl;

    cout << "Deuda actual: S/ "
         << (*estudiante).deuda << endl;

    if ((*estudiante).pagoRealizado)
        cout << "Pago: REALIZADO\n";
    else
        cout << "Pago: PENDIENTE\n";

    if ((*estudiante).matriculado)
        cout << "Estado: MATRICULADO\n";
    else
        cout << "Estado: NO MATRICULADO\n";
}

// ==========================================
// BUSCAR ESTUDIANTE POR DNI
// ==========================================

void consultarEstudiante()
{
    string dni;

    cout << "\nIngrese el DNI del estudiante: ";
    dni = leerTexto();

    Estudiante *estudiante = buscarEstudiante(dni);

    if (estudiante == NULL)
    {
        cout << "\nNo se encontro al estudiante.\n";
        return;
    }

    mostrarInformacion(estudiante);
}

// ==========================================
// MOSTRAR TODOS LOS ESTUDIANTES
// ==========================================

void mostrarEstudiantes()
{
    if (listaEstudiantes == NULL)
    {
        cout << "\nNo hay estudiantes registrados.\n";
        return;
    }

    Estudiante *actual = listaEstudiantes;

    cout << "\n===== TODOS LOS ESTUDIANTES =====\n";

    while (actual != NULL)
    {
        mostrarInformacion(actual);

        actual = (*actual).siguiente;
    }
}

// ==========================================
// MOSTRAR ESTUDIANTES MATRICULADOS
// ==========================================

void mostrarMatriculados()
{
    Estudiante *actual = listaEstudiantes;

    bool encontrado = false;

    cout << "\n===== ESTUDIANTES MATRICULADOS =====\n";

    while (actual != NULL)
    {
        if ((*actual).matriculado)
        {
            mostrarInformacion(actual);
            encontrado = true;
        }

        actual = (*actual).siguiente;
    }

    if (!encontrado)
    {
        cout << "\nTodavia no hay estudiantes matriculados.\n";
    }
}

// ==========================================
// LIBERAR MEMORIA
// ==========================================

void liberarMemoria()
{
    while (listaEstudiantes != NULL)
    {
        Estudiante *temporal = listaEstudiantes;

        listaEstudiantes = (*listaEstudiantes).siguiente;

        delete temporal;
    }

    while (colaTurnos.frente != NULL)
    {
        NodoCola *temporal = colaTurnos.frente;

        colaTurnos.frente = (*colaTurnos.frente).siguiente;

        delete temporal;
    }

    colaTurnos.final = NULL;

    while (pilaHistorial != NULL)
    {
        NodoPila *temporal = pilaHistorial;

        pilaHistorial = (*pilaHistorial).siguiente;

        delete temporal;
    }
}

// ==========================================
// MENU PRINCIPAL
// ==========================================

int main()
{
    int opcion;

    do
    {
        cout << "\n====================================\n";
        cout << " SISTEMA DE MATRICULA DE ESTUDIANTES\n";
        cout << "====================================\n";

        cout << "1. Registrar estudiante\n";
        cout << "2. Ver turnos pendientes\n";
        cout << "3. Atender siguiente turno\n";
        cout << "4. Registrar pago de matricula\n";
        cout << "5. Ver estudiantes matriculados\n";
        cout << "6. Buscar estudiante por DNI\n";
        cout << "7. Ver todos los estudiantes\n";
        cout << "8. Ver historial de operaciones\n";
        cout << "0. Salir\n";

        cout << "\nSeleccione una opcion: ";

        opcion = leerEntero();

        switch (opcion)
        {
        case 1:
            registrarEstudiante();
            break;

        case 2:
            mostrarTurnos();
            break;

        case 3:
            atenderTurno();
            break;

        case 4:
            registrarPago();
            break;

        case 5:
            mostrarMatriculados();
            break;

        case 6:
            consultarEstudiante();
            break;

        case 7:
            mostrarEstudiantes();
            break;

        case 8:
            mostrarHistorial();
            break;

        case 0:
            cout << "\nSaliendo del sistema...\n";
            break;

        default:
            cout << "\nOpcion no valida.\n";
        }

    } while (opcion != 0);

    liberarMemoria();

    return 0;
}
