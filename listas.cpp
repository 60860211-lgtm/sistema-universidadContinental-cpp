#include <iostream>
#include <string>

using namespace std;

// ==========================================
// GESTOR DE PROCESOS - LISTA ENLAZADA SIMPLE
// ==========================================
struct NodoProceso {
    int id;
    string nombre;
    int prioridad; // 1 = Alta, 2 = Media, 3 = Baja (segun criterio del equipo)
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

    // 1. Insercion de nuevos procesos (al final para mantener orden de llegada)
    bool insertarProceso(int id, string nombre, int prioridad) {
        if (buscarPorID(id) != NULL) {
            return false; // Evita IDs duplicados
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

    // 2. Eliminacion de procesos por ID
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

    // 3a. Busqueda de procesos por ID
    NodoProceso* buscarPorID(int idBuscado) {
        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            if (actual->id == idBuscado) {
                return actual;
            }
            actual = actual->siguiente;
        }
        return NULL;
    }

    // 3b. Busqueda de procesos por nombre
    NodoProceso* buscarPorNombre(string nombreBuscado) {
        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            if (actual->nombre == nombreBuscado) {
                return actual;
            }
            actual = actual->siguiente;
        }
        return NULL;
    }

    // 4. Modificacion de la prioridad de un proceso (por ID)
    bool modificarPrioridad(int idBuscado, int nuevaPrioridad) {
        NodoProceso* proceso = buscarPorID(idBuscado);
        if (proceso == NULL) {
            return false;
        }
        proceso->prioridad = nuevaPrioridad;
        return true;
    }

    // Visualizacion de procesos registrados
    void mostrarProcesos() {
        if (cabeza == NULL) {
            cout << "No hay procesos registrados.\n";
            return;
        }

        NodoProceso* actual = cabeza;
        while (actual != NULL) {
            cout << "[ID: " << actual->id
                 << " | Nombre: " << actual->nombre
                 << " | Prioridad: " << actual->prioridad << "]\n";
            actual = actual->siguiente;
        }
    }
};

int main() {
    ListaSimpleProcesos gestor;

    gestor.insertarProceso(101, "kernel_init", 1);
    gestor.insertarProceso(102, "browser_worker", 3);
    gestor.insertarProceso(103, "compiler_task", 2);

    cout << "--- Procesos registrados ---\n";
    gestor.mostrarProcesos();

    NodoProceso* porId = gestor.buscarPorID(103);
    if (porId != NULL) {
        cout << "\nBuscado por ID 103: " << porId->nombre
             << " (Prioridad: " << porId->prioridad << ")\n";
    }

    NodoProceso* porNombre = gestor.buscarPorNombre("browser_worker");
    if (porNombre != NULL) {
        cout << "Buscado por nombre 'browser_worker': ID " << porNombre->id
             << " (Prioridad: " << porNombre->prioridad << ")\n";
    }

    gestor.modificarPrioridad(102, 1);
    cout << "\n--- Tras actualizar prioridad del ID 102 a 1 ---\n";
    gestor.mostrarProcesos();

    gestor.eliminarProceso(101);
    cout << "\n--- Tras eliminar proceso ID 101 ---\n";
    gestor.mostrarProcesos();

    return 0;
}
