#include <iostream>
#include <string>

using namespace std;

const int MAX_ALUMNOS = 10;
const int MAX_MATERIAS = 10;
const int MAX_CALIFICACIONES = 10;

class Materia {
private:
    string nombre;
    string clave;
    int creditos;

public:
    Materia() : nombre(""), clave(""), creditos(0) {}

    Materia(string n, string c, int cr) : nombre(""), clave(""), creditos(0) {
        setNombre(n);
        setClave(c);
        setCreditos(cr);
    }

    void setNombre(const string &n) {
        if (!n.empty()) nombre = n;
    }

    string getNombre() const {
        return nombre;
    }

    void setClave(const string &c) {
        if (!c.empty()) clave = c;
    }

    string getClave() const {
        return clave;
    }

    void setCreditos(int cr) {
        if (cr >= 0) creditos = cr;
    }

    int getCreditos() const {
        return creditos;
    }

    void mostrar() const {
        cout << nombre << " (" << clave << ", " << creditos << " creditos)";
    }
};

class Calificacion {
private:
    string claveMateria;
    double nota;

public:
    Calificacion() : claveMateria(""), nota(0.0) {}

    Calificacion(string clave, double n) : claveMateria(""), nota(0.0) {
        setClaveMateria(clave);
        setNota(n);
    }

    void setClaveMateria(const string &c) {
        if (!c.empty()) claveMateria = c;
    }

    string getClaveMateria() const {
        return claveMateria;
    }

    void setNota(double n) {
        if (n >= 0.0 && n <= 10.0) {
            nota = n;
        } else {
            cout << "Nota invalida (debe estar entre 0 y 10).\n";
        }
    }

    double getNota() const {
        return nota;
    }

    void mostrar() const {
        cout << claveMateria << ": " << nota;
    }
};

class Alumno {
private:
    string nombre;
    int edad;
    double promedio;
    Materia materias[MAX_MATERIAS];
    Calificacion calificaciones[MAX_CALIFICACIONES];
    int numMaterias;
    int numCalificaciones;

public:
    Alumno() : nombre(""), edad(0), promedio(0.0), numMaterias(0), numCalificaciones(0) {
        cout << "Alumno creado\n";
    }

    Alumno(string n, int e) : nombre(""), edad(0), promedio(0.0), numMaterias(0), numCalificaciones(0) {
        setNombre(n);
        setEdad(e);
        cout << "Alumno creado\n";
    }

    ~Alumno() {
        cout << "Alumno destruido\n";
    }

    void setNombre(const string &n) {
        if (!n.empty()) nombre = n;
    }

    string getNombre() const {
        return nombre;
    }

    void setEdad(int e) {
        if (e >= 0) edad = e;
        else cout << "Edad invalida (debe ser >= 0).\n";
    }

    int getEdad() const {
        return edad;
    }

    void setPromedio(double p) {
        if (p >= 0.0 && p <= 10.0) promedio = p;
        else cout << "Promedio invalido (debe estar entre 0 y 10).\n";
    }

    double getPromedio() const {
        return promedio;
    }

    int getNumMaterias() const {
        return numMaterias;
    }

    int getNumCalificaciones() const {
        return numCalificaciones;
    }

    void agregarMateria(const Materia &m) {
        if (numMaterias >= MAX_MATERIAS) {
            cout << "No hay espacio para mas materias.\n";
            return;
        }
        materias[numMaterias] = m;
        numMaterias++;
    }

    int buscarMateria(const string &clave) const {
        for (int i = 0; i < numMaterias; i++) {
            if (materias[i].getClave() == clave) {
                return i;
            }
        }
        return -1;
    }

    bool registrarCalificacion(const string &clave, double nota) {
        if (buscarMateria(clave) == -1) {
            return false;
        }
        if (numCalificaciones >= MAX_CALIFICACIONES) {
            return false;
        }
        calificaciones[numCalificaciones] = Calificacion(clave, nota);
        numCalificaciones++;
        recalcularPromedio();
        return true;
    }

    void recalcularPromedio() {
        if (numCalificaciones == 0) {
            setPromedio(0.0);
            return;
        }
        double suma = 0.0;
        for (int i = 0; i < numCalificaciones; i++) {
            suma += calificaciones[i].getNota();
        }
        setPromedio(suma / numCalificaciones);
    }

    void mostrar() const {
        cout << nombre
             << " | Edad: " << edad
             << " | Promedio: " << promedio << "\n";
    }

    void mostrarHistorial() const {
        if (numMaterias == 0) {
            cout << "El alumno no tiene materias registradas.\n";
            return;
        }

        cout << "\n--- Historial academico de " << nombre << " ---\n";
        for (int i = 0; i < numMaterias; i++) {
            cout << "- ";
            materias[i].mostrar();
            cout << ": ";

            double nota = -1.0;
            for (int j = 0; j < numCalificaciones; j++) {
                if (calificaciones[j].getClaveMateria() == materias[i].getClave()) {
                    nota = calificaciones[j].getNota();
                    break;
                }
            }

            if (nota < 0.0) {
                cout << "sin calificacion\n";
            } else {
                cout << nota << "\n";
            }
        }
    }
};

void registrarAlumno(Alumno alumnos[], int &cantidad);
void mostrarTodos(const Alumno alumnos[], int cantidad);
int buscarAlumno(const Alumno alumnos[], int cantidad, const string &nombre);
void buscarAlumnoPorNombre(const Alumno alumnos[], int cantidad);
void eliminarAlumno(Alumno alumnos[], int &cantidad);
void modificarAlumno(Alumno alumnos[], int cantidad);
void intercambiarAlumnos(Alumno alumnos[], int cantidad);
void agregarMateria(Alumno alumnos[], int cantidad);
void registrarCalificacion(Alumno alumnos[], int cantidad);
void mostrarHistorial(Alumno alumnos[], int cantidad);
void menu(Alumno alumnos[], int &cantidad);

int main() {
    Alumno alumnos[MAX_ALUMNOS];
    int cantidad = 0;

    menu(alumnos, cantidad);
    return 0;
}

void registrarAlumno(Alumno alumnos[], int &cantidad) {
    if (cantidad >= MAX_ALUMNOS) {
        cout << "No hay espacio para mas alumnos.\n";
        return;
    }

    Alumno &a = alumnos[cantidad];

    cin.ignore();
    string nombre;
    cout << "Nombre: ";
    getline(cin, nombre);
    a.setNombre(nombre);

    int edad = 0;
    cout << "Edad: ";
    cin >> edad;
    cin.ignore();
    a.setEdad(edad);

    cantidad++;
    cout << "Alumno registrado (" << cantidad << "/" << MAX_ALUMNOS << ").\n";
}

void mostrarTodos(const Alumno alumnos[], int cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cout << "\n--- Listado de alumnos ---\n";
    for (int i = 0; i < cantidad; i++) {
        cout << i + 1 << ". ";
        alumnos[i].mostrar();
    }
}

int buscarAlumno(const Alumno alumnos[], int cantidad, const string &nombre) {
    for (int i = 0; i < cantidad; i++) {
        if (alumnos[i].getNombre() == nombre) {
            return i;
        }
    }
    return -1;
}

void buscarAlumnoPorNombre(const Alumno alumnos[], int cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cin.ignore();
    string nombre;
    cout << "Nombre a buscar: ";
    getline(cin, nombre);

    int pos = buscarAlumno(alumnos, cantidad, nombre);
    if (pos == -1) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    cout << "\n--- Alumno encontrado ---\n";
    alumnos[pos].mostrar();
}

void eliminarAlumno(Alumno alumnos[], int &cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cin.ignore();
    string nombre;
    cout << "Nombre del alumno a eliminar: ";
    getline(cin, nombre);

    int pos = buscarAlumno(alumnos, cantidad, nombre);
    if (pos == -1) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    for (int i = pos; i < cantidad - 1; i++) {
        alumnos[i] = alumnos[i + 1];
    }
    cantidad--;

    cout << "Alumno eliminado correctamente.\n";
}

void modificarAlumno(Alumno alumnos[], int cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cin.ignore();
    string nombre;
    cout << "Nombre del alumno a modificar: ";
    getline(cin, nombre);

    int pos = buscarAlumno(alumnos, cantidad, nombre);
    if (pos == -1) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    Alumno &a = alumnos[pos];

    string nuevoNombre;
    cout << "Nuevo nombre: ";
    getline(cin, nuevoNombre);
    a.setNombre(nuevoNombre);

    int nuevaEdad = 0;
    cout << "Nueva edad: ";
    cin >> nuevaEdad;
    cin.ignore();
    a.setEdad(nuevaEdad);

    cout << "Alumno modificado correctamente.\n";
}

void intercambiarAlumnos(Alumno alumnos[], int cantidad) {
    if (cantidad < 2) {
        cout << "Se necesitan al menos dos alumnos para intercambiar.\n";
        return;
    }

    int a = 0, b = 0;
    cout << "Posicion del primer alumno (1-" << cantidad << "): ";
    cin >> a;
    cout << "Posicion del segundo alumno (1-" << cantidad << "): ";
    cin >> b;

    if (a < 1 || a > cantidad || b < 1 || b > cantidad) {
        cout << "Posiciones invalidas.\n";
        return;
    }

    int i = a - 1;
    int j = b - 1;

    Alumno temp = alumnos[i];
    alumnos[i] = alumnos[j];
    alumnos[j] = temp;

    cout << "Alumnos intercambiados correctamente.\n";
}

void agregarMateria(Alumno alumnos[], int cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cin.ignore();
    string nombre;
    cout << "Nombre del alumno: ";
    getline(cin, nombre);

    int pos = buscarAlumno(alumnos, cantidad, nombre);
    if (pos == -1) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    string nombreMateria, clave;
    int creditos = 0;
    cout << "Nombre de la materia: ";
    getline(cin, nombreMateria);
    cout << "Clave de la materia: ";
    getline(cin, clave);
    cout << "Creditos: ";
    cin >> creditos;
    cin.ignore();

    Materia m(nombreMateria, clave, creditos);
    alumnos[pos].agregarMateria(m);

    cout << "Materia agregada a " << alumnos[pos].getNombre() << ".\n";
}

void registrarCalificacion(Alumno alumnos[], int cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cin.ignore();
    string nombre;
    cout << "Nombre del alumno: ";
    getline(cin, nombre);

    int pos = buscarAlumno(alumnos, cantidad, nombre);
    if (pos == -1) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    string clave;
    double nota = 0.0;
    cout << "Clave de la materia: ";
    getline(cin, clave);
    cout << "Nota (0-10): ";
    cin >> nota;
    cin.ignore();

    if (alumnos[pos].registrarCalificacion(clave, nota)) {
        cout << "Calificacion registrada.\n";
    } else {
        cout << "No se pudo registrar: materia inexistente o sin espacio.\n";
    }
}

void mostrarHistorial(Alumno alumnos[], int cantidad) {
    if (cantidad == 0) {
        cout << "No hay alumnos registrados.\n";
        return;
    }

    cin.ignore();
    string nombre;
    cout << "Nombre del alumno: ";
    getline(cin, nombre);

    int pos = buscarAlumno(alumnos, cantidad, nombre);
    if (pos == -1) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    alumnos[pos].mostrarHistorial();
}

void menu(Alumno alumnos[], int &cantidad) {
    int opcion = 0;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1 Registrar alumno\n";
        cout << "2 Mostrar todos los alumnos\n";
        cout << "3 Buscar alumno por nombre\n";
        cout << "4 Eliminar alumno\n";
        cout << "5 Modificar alumno\n";
        cout << "6 Intercambiar dos alumnos\n";
        cout << "7 Agregar materia\n";
        cout << "8 Registrar calificacion\n";
        cout << "9 Mostrar historial academico\n";
        cout << "10 Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: registrarAlumno(alumnos, cantidad); break;
            case 2: mostrarTodos(alumnos, cantidad); break;
            case 3: buscarAlumnoPorNombre(alumnos, cantidad); break;
            case 4: eliminarAlumno(alumnos, cantidad); break;
            case 5: modificarAlumno(alumnos, cantidad); break;
            case 6: intercambiarAlumnos(alumnos, cantidad); break;
            case 7: agregarMateria(alumnos, cantidad); break;
            case 8: registrarCalificacion(alumnos, cantidad); break;
            case 9: mostrarHistorial(alumnos, cantidad); break;
            case 10: cout << "Saliendo del sistema...\n"; break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 10);
}
