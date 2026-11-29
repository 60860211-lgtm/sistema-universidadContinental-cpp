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
