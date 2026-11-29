// =====================================================================
//  SISTEMA UNIFICADO: Lista (procesos) + Pila (auditoria) + Colas FIFO
// =====================================================================
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ---------------------------------------------------------------------
// Utilidades de entrada (evitan problemas al mezclar cin >> y getline)
// ---------------------------------------------------------------------
void limpiarLinea() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Lee un entero de forma segura. Devuelve false si el usuario escribio algo no numerico.
bool leerEntero(int &valor) {
    if (!(cin >> valor)) {
        cin.clear();
        limpiarLinea();
        return false;
    }
    limpiarLinea();
    return true;
}

// =====================================================================
//  MODULO 1: GESTOR DE PROCESOS - LISTA ENLAZADA SIMPLE
// =====================================================================
struct NodoProceso {
    int id;
    string nombre;
    int prioridad; // 1 = Alta, 2 = Media, 3 = Baja
    NodoProceso* siguiente;

    NodoProceso(int idProceso, string nombreProceso, int prio)
        : id(idProceso), nombre(nombreProceso), prioridad(prio), siguiente(NULL) {}
};

class ListaSimpleProcesos {
private:
    NodoProceso* cabeza;

public:
    ListaSimpleProcesos() : cabeza(NULL) {}

    ~ListaSimpleProcesos() {
        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            NodoProceso* temp = actual->siguiente;
            delete actual;
            actual = temp;
        }
    }

    bool insertarProceso(int id, string nombre, int prioridad) {
        if (buscarPorID(id) != NULL) {
            return false; // evita IDs duplicados
        }
        NodoProceso* nuevo = new NodoProceso(id, nombre, prioridad);
        if (cabeza == NULL) {
            cabeza = nuevo;
        } else {
            NodoProceso* actual = cabeza;
            while (actual->siguiente != NULL) {
                actual = actual->siguiente;
            }
            actual->siguiente = nuevo;
        }
        return true;
    }

    bool eliminarProceso(int idBuscado) {
        NodoProceso* actual = cabeza;
        NodoProceso* anterior = NULL;
        while (actual != NULL) {
            if (actual->id == idBuscado) {
                if (anterior == NULL) {
                    cabeza = actual->siguiente;
                } else {
                    anterior->siguiente = actual->siguiente;
                }
                delete actual;
                return true;
            }
            anterior = actual;
            actual = actual->siguiente;
        }
        return false;
    }

    NodoProceso* buscarPorID(int idBuscado) {
        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            if (actual->id == idBuscado) return actual;
            actual = actual->siguiente;
        }
        return NULL;
    }

    NodoProceso* buscarPorNombre(string nombreBuscado) {
        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            if (actual->nombre == nombreBuscado) return actual;
            actual = actual->siguiente;
        }
        return NULL;
    }

    bool modificarPrioridad(int idBuscado, int nuevaPrioridad) {
        NodoProceso* proceso = buscarPorID(idBuscado);
        if (proceso == NULL) return false;
        proceso->prioridad = nuevaPrioridad;
        return true;
    }

    void mostrarProcesos() {
        if (cabeza == NULL) {
            cout << "  No hay procesos registrados.\n";
            return;
        }
        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            cout << "  [ID: " << actual->id
                 << " | Nombre: " << actual->nombre
                 << " | Prioridad: " << actual->prioridad << "]\n";
            actual = actual->siguiente;
        }
    }
};

ListaSimpleProcesos gestor;

void menuProcesos() {
    int opcion, id, prio;
    string nombre;

    do {
        cout << "\n===== GESTOR DE PROCESOS (LISTA) =====\n";
        cout << "1. Insertar proceso\n";
        cout << "2. Eliminar proceso (por ID)\n";
        cout << "3. Buscar por ID\n";
        cout << "4. Buscar por nombre\n";
        cout << "5. Modificar prioridad\n";
        cout << "6. Mostrar procesos\n";
        cout << "0. Volver al menu principal\n";
        cout << "Opcion: ";
        if (!leerEntero(opcion)) {
            cout << "  Entrada incorrecta. Ingrese un numero.\n";
            opcion = -1;
            continue;
        }

        switch (opcion) {
        case 1:
            cout << "ID: ";
            if (!leerEntero(id)) { cout << "  ID invalido.\n"; break; }
            cout << "Nombre (sin espacios): ";
            cin >> nombre; limpiarLinea();
            cout << "Prioridad (1=Alta, 2=Media, 3=Baja): ";
            if (!leerEntero(prio) || prio < 1 || prio > 3) {
                cout << "  Prioridad invalida.\n";
                break;
            }
            if (gestor.insertarProceso(id, nombre, prio))
                cout << "  Proceso insertado.\n";
            else
                cout << "  Error: ya existe un proceso con ese ID.\n";
            break;
        case 2:
            cout << "ID a eliminar: ";
            if (!leerEntero(id)) { cout << "  ID invalido.\n"; break; }
            if (gestor.eliminarProceso(id)) cout << "  Proceso eliminado.\n";
            else                            cout << "  No se encontro el proceso.\n";
            break;
        case 3: {
            cout << "ID a buscar: ";
            if (!leerEntero(id)) { cout << "  ID invalido.\n"; break; }
            NodoProceso* p = gestor.buscarPorID(id);
            if (p != NULL)
                cout << "  Encontrado: " << p->nombre << " (Prioridad: " << p->prioridad << ")\n";
            else
                cout << "  No encontrado.\n";
            break;
        }
        case 4: {
            cout << "Nombre a buscar: ";
            cin >> nombre; limpiarLinea();
            NodoProceso* p = gestor.buscarPorNombre(nombre);
            if (p != NULL)
                cout << "  Encontrado: ID " << p->id << " (Prioridad: " << p->prioridad << ")\n";
            else
                cout << "  No encontrado.\n";
            break;
        }
        case 5:
            cout << "ID del proceso: ";
            if (!leerEntero(id)) { cout << "  ID invalido.\n"; break; }
            cout << "Nueva prioridad (1=Alta, 2=Media, 3=Baja): ";
            if (!leerEntero(prio) || prio < 1 || prio > 3) {
                cout << "  Prioridad invalida.\n";
                break;
            }
            if (gestor.modificarPrioridad(id, prio)) cout << "  Prioridad actualizada.\n";
            else                                     cout << "  No se encontro el proceso.\n";
            break;
        case 6:
            gestor.mostrarProcesos();
            break;
        case 0:
            break;
        default:
            cout << "  Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}

// =====================================================================
//  MODULO 2: PILA DE AUDITORIA (LIFO)
// =====================================================================
struct NodoPila {
    string descripcionAccion;
    string codigoAfectado;
    NodoPila* siguiente;
};

NodoPila* cima = NULL;

NodoPila* apilarAccion(NodoPila* cima, string descripcion, string codigo) {
    NodoPila* nuevo = new NodoPila;
    nuevo->descripcionAccion = descripcion;
    nuevo->codigoAfectado = codigo;
    nuevo->siguiente = cima;
    cima = nuevo;
    cout << "\nAccion registrada correctamente.\n";
    return cima;
}

void mostrarHistorial(NodoPila* cima) {
    if (cima == NULL) {
        cout << "\nEl historial esta vacio.\n";
        return;
    }
    NodoPila* actual = cima;
    cout << "\n===== HISTORIAL DE OPERACIONES =====\n";
    while (actual != NULL) {
        cout << "\nAccion: " << actual->descripcionAccion;
        cout << "\nCodigo afectado: " << actual->codigoAfectado;
        cout << "\n-----------------------------\n";
        actual = actual->siguiente;
    }
}

void buscarAccion(NodoPila* cima) {
    if (cima == NULL) {
        cout << "\nEl historial esta vacio.\n";
        return;
    }
    string codigo;
    bool encontrado = false;

    cout << "\nIngrese el codigo del alumno: ";
    getline(cin, codigo);

    NodoPila* actual = cima;
    while (actual != NULL) {
        if (actual->codigoAfectado == codigo) {
            cout << "\nAccion encontrada:";
            cout << "\nDescripcion: " << actual->descripcionAccion;
            cout << "\nCodigo: " << actual->codigoAfectado << endl;
            encontrado = true;
        }
        actual = actual->siguiente;
    }
    if (!encontrado) {
        cout << "\nNo se encontraron acciones para ese codigo.\n";
    }
}

NodoPila* deshacerUltimaAccion(NodoPila* cima) {
    if (cima == NULL) {
        cout << "\nNo existen acciones para deshacer.\n";
        return cima;
    }
    NodoPila* temp = cima;
    cout << "\n===== DESHACER OPERACION =====\n";
    cout << "Accion retirada: " << temp->descripcionAccion << endl;
    cout << "Codigo afectado: " << temp->codigoAfectado << endl;
    cima = cima->siguiente;
    delete temp;
    cout << "\nAccion retirada del historial.\n";
    return cima;
}

void verElementoSuperior(NodoPila* cima) {
    if (cima == NULL) {
        cout << "\nLa pila esta vacia.\n";
        return;
    }
    cout << "\n===== ELEMENTO SUPERIOR =====\n";
    cout << "Accion: " << cima->descripcionAccion << endl;
    cout << "Codigo: " << cima->codigoAfectado << endl;
}

bool estaVacia(NodoPila* cima) {
    return cima == NULL;
}

int tamanioPila(NodoPila* cima) {
    int contador = 0;
    NodoPila* actual = cima;
    while (actual != NULL) {
        contador++;
        actual = actual->siguiente;
    }
    return contador;
}

NodoPila* liberarPila(NodoPila* cima) {
    while (cima != NULL) {
        NodoPila* temp = cima;
        cima = cima->siguiente;
        delete temp;
    }
    return cima;
}

void menuPila() {
    int opcion;
    string descripcion, codigo;
    char confirmar;

    do {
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
        cout << "\n0. Volver al menu principal";
        cout << "\n\nSeleccione una opcion: ";

        if (!leerEntero(opcion)) {
            cout << "\nEntrada incorrecta. Ingrese un numero.\n";
            opcion = -1;
            continue;
        }

        switch (opcion) {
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
            if (estaVacia(cima)) cout << "\nLa pila esta vacia.\n";
            else                 cout << "\nLa pila contiene elementos.\n";
            break;
        case 7:
            cout << "\nCantidad de elementos: " << tamanioPila(cima) << endl;
            break;
        case 8:
            cout << "\nDesea eliminar todo el historial? (S/N): ";
            cin >> confirmar; limpiarLinea();
            if (confirmar == 'S' || confirmar == 's') {
                cima = liberarPila(cima);
                cout << "\nSe eliminaron todos los elementos.\n";
            } else {
                cout << "\nOperacion cancelada.\n";
            }
            break;
        case 0:
            break;
        default:
            cout << "\nOpcion incorrecta.\n";
        }
    } while (opcion != 0);
}

// =====================================================================
//  MODULO 3: COLAS FIFO (matricula, caja, tramites)
// =====================================================================
struct Turno {
    int    id;
    string alumno;
    string detalle;
    float  monto;
};

struct Nodo {
    Turno dato;
    Nodo* sig;
};

struct Cola {
    Nodo* frente;
    Nodo* fin;
    int   tamano;
};

void iniciar(Cola& c) {
    c.frente = NULL;
    c.fin = NULL;
    c.tamano = 0;
}

void encolar(Cola& c, Turno t) {
    Nodo* nuevo = new Nodo;
    nuevo->dato = t;
    nuevo->sig = NULL;
    if (c.frente == NULL) {
        c.frente = nuevo;
    } else {
        c.fin->sig = nuevo;
    }
    c.fin = nuevo;
    c.tamano++;
}

bool desencolar(Cola& c, Turno& t) {
    if (c.frente == NULL) return false;
    Nodo* aux = c.frente;
    t = aux->dato;
    c.frente = aux->sig;
    if (c.frente == NULL) c.fin = NULL;
    delete aux;
    c.tamano--;
    return true;
}

Nodo* buscar(Cola& c, string alumno) {
    Nodo* p = c.frente;
    while (p != NULL) {
        if (p->dato.alumno == alumno) return p;
        p = p->sig;
    }
    return NULL;
}

bool eliminar(Cola& c, int id) {
    Nodo* ant = NULL;
    Nodo* p = c.frente;
    while (p != NULL && p->dato.id != id) {
        ant = p;
        p = p->sig;
    }
    if (p == NULL) return false;
    if (ant == NULL) c.frente = p->sig;
    else             ant->sig = p->sig;
    if (p == c.fin) c.fin = ant;
    delete p;
    c.tamano--;
    return true;
}

void mostrar(Cola& c) {
    if (c.frente == NULL) {
        cout << "   (vacia)" << endl;
    }
    Nodo* p = c.frente;
    while (p != NULL) {
        cout << "   T-" << p->dato.id << " | " << p->dato.alumno
             << " | " << p->dato.detalle << " | S/ " << p->dato.monto << endl;
        p = p->sig;
    }
}

void liberarCola(Cola& c) {
    Turno t;
    while (desencolar(c, t)) {}
}

// ---------- Datos de prueba ----------
struct Curso {
    string codigo;
    int creditos, vacantes;
    int dia, ini, fin;
};

struct Alumno {
    string codigo;
    int creditos;
    float deuda;
    int cursos[10];
    int nCursos;
};

Curso cursos[3] = {
    { "101", 4, 2, 1, 800, 1000 },
    { "102", 4, 30, 1, 900, 1100 },   // cruza con 101
    { "103", 5, 0, 2, 800, 1100 }     // sin vacantes
};

Alumno alumnos[2] = {
    { "benjamin", 0, 1200, { 0 }, 0 },
    { "joaquin", 20, 800, { 0 }, 0 }
};

int buscarCurso(string cod) {
    for (int i = 0; i < 3; i++) {
        if (cursos[i].codigo == cod) return i;
    }
    return -1;
}

int buscarAlumno(string cod) {
    for (int i = 0; i < 2; i++) {
        if (alumnos[i].codigo == cod) return i;
    }
    return -1;
}

bool hayCruce(int a, int c) {
    for (int i = 0; i < alumnos[a].nCursos; i++) {
        Curso x = cursos[alumnos[a].cursos[i]];
        Curso y = cursos[c];
        if (x.dia == y.dia && x.ini < y.fin && y.ini < x.fin) return true;
    }
    return false;
}

// ---------- Atencion de las colas (registran en la pila de auditoria) ----------
void procesarMatricula(Cola& cola) {
    Turno t;
    if (!desencolar(cola, t)) {
        cout << "  No hay solicitudes." << endl;
        return;
    }
    int a = buscarAlumno(t.alumno);
    int c = buscarCurso(t.detalle);

    if (a == -1 || c == -1) {
        cout << "  RECHAZADO: alumno o curso no existe." << endl;
    } else if (cursos[c].vacantes == 0) {
        cout << "  RECHAZADO: no hay vacantes." << endl;
    } else if (alumnos[a].creditos + cursos[c].creditos > 22) {
        cout << "  RECHAZADO: supera 22 creditos." << endl;
    } else if (hayCruce(a, c)) {
        cout << "  RECHAZADO: cruce de horario." << endl;
    } else {
        cursos[c].vacantes--;
        alumnos[a].cursos[alumnos[a].nCursos] = c;
        alumnos[a].nCursos++;
        alumnos[a].creditos += cursos[c].creditos;
        cout << "  MATRICULA EXITOSA. Creditos: " << alumnos[a].creditos << endl;
        cima = apilarAccion(cima, "Matricula exitosa en curso " + cursos[c].codigo, t.alumno);
    }
}

void atenderCaja(Cola& cola) {
    Turno t;
    if (!desencolar(cola, t)) {
        cout << "  No hay turnos en caja." << endl;
        return;
    }
    int a = buscarAlumno(t.alumno);
    if (a == -1) {
        cout << "  Alumno no existe." << endl;
        return;
    }
    alumnos[a].deuda -= t.monto;
    if (alumnos[a].deuda < 0) alumnos[a].deuda = 0;
    cout << "  PAGO REGISTRADO. Deuda pendiente: S/ " << alumnos[a].deuda << endl;
    cima = apilarAccion(cima, "Pago registrado en caja", t.alumno);
}

void atenderTramite(Cola& cola) {
    Turno t;
    if (!desencolar(cola, t)) {
        cout << "  No hay tramites." << endl;
        return;
    }
    cout << "  TRAMITE ATENDIDO: " << t.detalle << " (alumno " << t.alumno << ")" << endl;
    cima = apilarAccion(cima, "Tramite atendido: " + t.detalle, t.alumno);
}

Cola caja, matricula, tramites;
int siguienteId = 1;

void menuColas() {
    int opcion, op;
    Turno t;

    do {
        cout << endl << "===== MENU DE COLAS =====" << endl;
        cout << "Alumnos: benjamin, joaquin | Cursos: 101, 102, 103" << endl;
        cout << "1. Encolar matricula     2. Procesar matricula" << endl;
        cout << "3. Encolar pago en caja  4. Atender caja" << endl;
        cout << "5. Encolar tramite       6. Atender tramite" << endl;
        cout << "7. Ver colas             8. Buscar turno" << endl;
        cout << "9. Cancelar turno        0. Volver al menu principal" << endl;
        cout << "Opcion: ";
        if (!leerEntero(opcion)) {
            cout << "  Entrada incorrecta. Ingrese un numero." << endl;
            opcion = -1;
            continue;
        }

        t.id = siguienteId;
        t.detalle = "-";
        t.monto = 0;

        switch (opcion) {
        case 1:
            cout << "Alumno: ";  cin >> t.alumno;
            cout << "Curso: ";   cin >> t.detalle;
            limpiarLinea();
            encolar(matricula, t);
            siguienteId++;
            break;
        case 2:
            procesarMatricula(matricula);
            break;
        case 3:
            cout << "Alumno: ";  cin >> t.alumno;
            cout << "Monto: ";
            if (!(cin >> t.monto)) {
                cin.clear();
                limpiarLinea();
                cout << "  Monto invalido." << endl;
                break;
            }
            limpiarLinea();
            encolar(caja, t);
            siguienteId++;
            break;
        case 4:
            atenderCaja(caja);
            break;
        case 5:
            cout << "Alumno: ";  cin >> t.alumno;
            cout << "Tramite (una palabra): ";  cin >> t.detalle;
            limpiarLinea();
            encolar(tramites, t);
            siguienteId++;
            break;
        case 6:
            atenderTramite(tramites);
            break;
        case 7:
            cout << "  CAJA:" << endl;       mostrar(caja);
            cout << "  MATRICULA:" << endl;  mostrar(matricula);
            cout << "  TRAMITES:" << endl;   mostrar(tramites);
            break;
        case 8: {
            cout << "Cola (1=caja 2=matricula 3=tramites): ";
            if (!leerEntero(op)) { cout << "  Opcion invalida." << endl; break; }
            cout << "Alumno: ";  cin >> t.alumno;
            limpiarLinea();
            Nodo* n = NULL;
            if (op == 1) n = buscar(caja, t.alumno);
            if (op == 2) n = buscar(matricula, t.alumno);
            if (op == 3) n = buscar(tramites, t.alumno);
            if (n != NULL) cout << "  Encontrado: T-" << n->dato.id << endl;
            else           cout << "  No encontrado." << endl;
            break;
        }
        case 9: {
            cout << "Cola (1=caja 2=matricula 3=tramites): ";
            if (!leerEntero(op)) { cout << "  Opcion invalida." << endl; break; }
            cout << "Id del turno: ";
            if (!leerEntero(t.id)) { cout << "  Id invalido." << endl; break; }
            bool ok = false;
            if (op == 1) ok = eliminar(caja, t.id);
            if (op == 2) ok = eliminar(matricula, t.id);
            if (op == 3) ok = eliminar(tramites, t.id);
            if (ok) cout << "  Turno cancelado." << endl;
            else    cout << "  No encontrado." << endl;
            break;
        }
        case 0:
            break;
        default:
            cout << "  Opcion incorrecta." << endl;
        }
    } while (opcion != 0);
}

// =====================================================================
//  PROGRAMA PRINCIPAL
// =====================================================================
int main() {
    iniciar(caja);
    iniciar(matricula);
    iniciar(tramites);

    int opcion;
    do {
        cout << "\n=====================================\n";
        cout << "        SISTEMA ACADEMICO\n";
        cout << "=====================================\n";
        cout << "1. Gestor de procesos (Lista)\n";
        cout << "2. Auditoria (Pila)\n";
        cout << "3. Colas (Matricula / Caja / Tramites)\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        if (!leerEntero(opcion)) {
            cout << "Entrada incorrecta. Ingrese un numero.\n";
            opcion = -1;
            continue;
        }

        switch (opcion) {
        case 1: menuProcesos(); break;
        case 2: menuPila();     break;
        case 3: menuColas();    break;
        case 0: cout << "\nSaliendo del sistema...\n"; break;
        default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);

    // Liberar memoria
    cima = liberarPila(cima);
    liberarCola(caja);
    liberarCola(matricula);
    liberarCola(tramites);

    return 0;
}
