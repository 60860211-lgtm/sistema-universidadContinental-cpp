// Cola FIFO
#include <iostream>
#include <string>
using namespace std;

// cola enlazada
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
    }
    else {
        c.fin->sig = nuevo;
    }
    c.fin = nuevo;
    c.tamano++;
}

bool desencolar(Cola& c, Turno& t) {
    if (c.frente == NULL) {
        return false;
    }
    Nodo* aux = c.frente;
    t = aux->dato;
    c.frente = aux->sig;
    if (c.frente == NULL) {
        c.fin = NULL;
    }
    delete aux;
    c.tamano--;
    return true;
}

Nodo* buscar(Cola& c, string alumno) {
    Nodo* p = c.frente;
    while (p != NULL) {
        if (p->dato.alumno == alumno) {
            return p;
        }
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
    if (p == NULL) {
        return false;
    }
    if (ant == NULL) {
        c.frente = p->sig;
    }
    else {
        ant->sig = p->sig;
    }
    if (p == c.fin) {
        c.fin = ant;
    }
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

// datos d prueba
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
    { "102", 4, 30, 1, 900, 1100 },    
    { "103", 5, 0, 2, 800, 1100 }      
};

Alumno alumnos[2] = {
    { "benjamin", 0, 1200,{ 0 }, 0 },
    { "joaquin", 20, 800,{ 0 }, 0 }           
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

// cruze d horarios
bool hayCruce(int a, int c) {
    for (int i = 0; i < alumnos[a].nCursos; i++) {
        Curso x = cursos[alumnos[a].cursos[i]];   // curso  matriculado
        Curso y = cursos[c];                      // curso nuevo
        if (x.dia == y.dia && x.ini < y.fin && y.ini < x.fin) {
            return true;
        }
    }
    return false;
}

// proceso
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
    }
    else if (cursos[c].vacantes == 0) {
        cout << "  RECHAZADO: no hay vacantes." << endl;
    }
    else if (alumnos[a].creditos + cursos[c].creditos > 22) {
        cout << "  RECHAZADO: supera 22 creditos." << endl;
    }
    else if (hayCruce(a, c)) {
        cout << "  RECHAZADO: cruce de horario." << endl;
    }
    else {
        cursos[c].vacantes--;
        alumnos[a].cursos[alumnos[a].nCursos] = c;
        alumnos[a].nCursos++;
        alumnos[a].creditos += cursos[c].creditos;
        cout << "  MATRICULA EXITOSA. Creditos: " << alumnos[a].creditos << endl;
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
}

void atenderTramite(Cola& cola) {
    Turno t;
    if (!desencolar(cola, t)) {
        cout << "  No hay tramites." << endl;
        return;
    }
    cout << "  TRAMITE ATENDIDO: " << t.detalle << " (alumno " << t.alumno << ")" << endl;
}

// main
int main() {
    Cola caja, matricula, tramites;
    iniciar(caja);
    iniciar(matricula);
    iniciar(tramites);
    int opcion, op, id = 1;
    Turno t;

    do {
        cout << endl << "===== MENU DE COLAS =====" << endl;
        cout << "Alumnos: benjamin, joaquin | Cursos: 101, 102, 103" << endl;
        cout << "1. Encolar matricula     2. Procesar matricula" << endl;
        cout << "3. Encolar pago en caja  4. Atender caja" << endl;
        cout << "5. Encolar tramite       6. Atender tramite" << endl;
        cout << "7. Ver colas             8. Buscar turno" << endl;
        cout << "9. Cancelar turno        0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        t.id = id;
        t.detalle = "-";
        t.monto = 0;

        switch (opcion) {
        case 1:
            cout << "Alumno: ";  cin >> t.alumno;
            cout << "Curso: ";   cin >> t.detalle;
            encolar(matricula, t);
            id++;
            break;
        case 2:
            procesarMatricula(matricula);
            break;
        case 3:
            cout << "Alumno: ";  cin >> t.alumno;
            cout << "Monto: ";   cin >> t.monto;
            encolar(caja, t);
            id++;
            break;
        case 4:
            atenderCaja(caja);
            break;
        case 5:
            cout << "Alumno: ";  cin >> t.alumno;
            cout << "Tramite (una palabra): ";  cin >> t.detalle;
            encolar(tramites, t);
            id++;
            break;
        case 6:
            atenderTramite(tramites);
            break;
        case 7:
            cout << "  CAJA:" << endl;       mostrar(caja);
            cout << "  MATRICULA:" << endl;  mostrar(matricula);
            cout << "  TRAMITES:" << endl;   mostrar(tramites);
            break;
        case 8:
            cout << "Cola (1=caja 2=matricula 3=tramites): ";  cin >> op;
            cout << "Alumno: ";  cin >> t.alumno;
            Nodo* n;
            n = NULL;
            if (op == 1) n = buscar(caja, t.alumno);
            if (op == 2) n = buscar(matricula, t.alumno);
            if (op == 3) n = buscar(tramites, t.alumno);
            if (n != NULL) cout << "  Encontrado: T-" << n->dato.id << endl;
            else           cout << "  No encontrado." << endl;
            break;
        case 9:
            cout << "Cola (1=caja 2=matricula 3=tramites): ";  cin >> op;
            cout << "Id del turno: ";  cin >> t.id;
            bool ok;
            ok = false;
            if (op == 1) ok = eliminar(caja, t.id);
            if (op == 2) ok = eliminar(matricula, t.id);
            if (op == 3) ok = eliminar(tramites, t.id);
            if (ok) cout << "  Turno cancelado." << endl;
            else    cout << "  No encontrado." << endl;
            break;
        }
    } while (opcion != 0);

    return 0;
}