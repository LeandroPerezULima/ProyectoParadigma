/*
 * Sistema Inteligente de Recomendacion Academica
 * Modulo C++ - Paradigma imperativo
 *
 * Este programa registra cursos, prerrequisitos, notas de estudiantes
 * y areas de interes, y genera los archivos CSV (carpeta ../data) que
 * luego seran leidos por los modulos en Haskell (funcional) y
 * Prolog (logico).
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// ---------------------------------------------------------------------
// Estructuras
// ---------------------------------------------------------------------

struct Curso {
    string codigo;
    string nombre;
    string area;
    int creditos;
};

struct Prerrequisito {
    string curso;
    string prerrequisito;
};

struct RegistroHistorial {
    string estudiante;
    string codigoCurso;
    double nota;
};

struct Interes {
    string estudiante;
    string area;
};

// ---------------------------------------------------------------------
// Rutas de los archivos CSV (carpeta compartida con Haskell y Prolog)
// ---------------------------------------------------------------------

const string RUTA_CURSOS         = "../data/cursos.csv";
const string RUTA_PRERREQUISITOS = "../data/prerrequisitos.csv";
const string RUTA_HISTORIAL      = "../data/historial.csv";
const string RUTA_INTERESES      = "../data/intereses.csv";

// ---------------------------------------------------------------------
// Funciones auxiliares
// ---------------------------------------------------------------------

// Busca un curso por su codigo; devuelve nullptr si no existe.
Curso* buscarCurso(vector<Curso>& cursos, const string& codigo) {
    for (size_t i = 0; i < cursos.size(); i++) {
        if (cursos[i].codigo == codigo) return &cursos[i];
    }
    return nullptr;
}

bool existeCurso(vector<Curso>& cursos, const string& codigo) {
    return buscarCurso(cursos, codigo) != nullptr;
}

string nombreDeCurso(vector<Curso>& cursos, const string& codigo) {
    Curso* c = buscarCurso(cursos, codigo);
    return (c != nullptr) ? c->nombre : codigo;
}

// Limpia el buffer de entrada tras usar cin >> antes de un getline.
void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ---------------------------------------------------------------------
// Carga de datos iniciales (seed) para cumplir los minimos del enunciado
// ---------------------------------------------------------------------

void cargarDatosIniciales(vector<Curso>& cursos,
                           vector<Prerrequisito>& prerrequisitos,
                           vector<RegistroHistorial>& historial,
                           vector<Interes>& intereses) {
    cursos = {
        {"CS101", "Programacion I", "Programacion", 4},
        {"CS102", "Programacion II", "Programacion", 4},
        {"CS201", "Estructura de Datos", "Programacion", 4},
        {"BD101", "Base de Datos I", "Datos", 4},
        {"BD102", "Base de Datos II", "Datos", 4},
        {"IA101", "Inteligencia Artificial", "IA", 4},
        {"MA101", "Matematica Discreta", "Matematica", 3},
        {"RD101", "Redes de Computadoras", "Redes", 3}
    };

    prerrequisitos = {
        {"CS102", "CS101"},
        {"CS201", "CS102"},
        {"BD101", "CS102"},
        {"BD102", "BD101"},
        {"IA101", "CS201"},
        {"RD101", "CS101"}
    };

    historial = {
        {"estudiante1", "CS101", 15},
        {"estudiante1", "CS102", 12},
        {"estudiante1", "BD101", 9},
        {"estudiante1", "MA101", 14},
        {"estudiante2", "CS101", 17},
        {"estudiante2", "CS102", 16},
        {"estudiante2", "CS201", 15},
        {"estudiante2", "IA101", 18}
    };

    intereses = {
        {"estudiante1", "Programacion"},
        {"estudiante1", "Datos"},
        {"estudiante2", "IA"},
        {"estudiante2", "Programacion"}
    };
}

// ---------------------------------------------------------------------
// Registro de informacion (entrada por consola)
// ---------------------------------------------------------------------

void registrarCurso(vector<Curso>& cursos) {
    Curso c;
    cout << "\n--- Registrar nuevo curso ---\n";
    cout << "Codigo del curso: ";
    cin >> c.codigo;

    if (existeCurso(cursos, c.codigo)) {
        cout << "Error: ya existe un curso con ese codigo.\n";
        return;
    }

    limpiarBuffer();
    cout << "Nombre del curso: ";
    getline(cin, c.nombre);
    cout << "Area academica: ";
    getline(cin, c.area);
    cout << "Numero de creditos: ";
    cin >> c.creditos;

    cursos.push_back(c);
    cout << "Curso registrado correctamente.\n";
}

void registrarPrerrequisito(vector<Prerrequisito>& prerrequisitos, vector<Curso>& cursos) {
    string curso, prerreq;
    cout << "\n--- Registrar prerrequisito ---\n";
    cout << "Codigo del curso: ";
    cin >> curso;
    cout << "Codigo del prerrequisito: ";
    cin >> prerreq;

    if (!existeCurso(cursos, curso) || !existeCurso(cursos, prerreq)) {
        cout << "Error: ambos codigos deben corresponder a cursos ya registrados.\n";
        return;
    }
    if (curso == prerreq) {
        cout << "Error: un curso no puede ser prerrequisito de si mismo.\n";
        return;
    }

    prerrequisitos.push_back({curso, prerreq});
    cout << "Prerrequisito registrado correctamente.\n";
}

void registrarNota(vector<RegistroHistorial>& historial, vector<Curso>& cursos) {
    RegistroHistorial r;
    cout << "\n--- Registrar nota de estudiante ---\n";
    cout << "Identificador del estudiante: ";
    cin >> r.estudiante;
    cout << "Codigo del curso: ";
    cin >> r.codigoCurso;

    if (!existeCurso(cursos, r.codigoCurso)) {
        cout << "Error: el curso ingresado no existe.\n";
        return;
    }

    cout << "Nota obtenida (0-20): ";
    cin >> r.nota;

    if (r.nota < 0 || r.nota > 20) {
        cout << "Error: la nota debe estar entre 0 y 20.\n";
        return;
    }

    historial.push_back(r);
    cout << "Nota registrada correctamente.\n";
}

void registrarInteres(vector<Interes>& intereses, vector<Curso>& cursos) {
    Interes it;
    cout << "\n--- Registrar area de interes ---\n";
    cout << "Identificador del estudiante: ";
    cin >> it.estudiante;

    // Se listan las areas academicas existentes (derivadas de los cursos)
    // para orientar al usuario, evitando areas inconsistentes con Prolog.
    vector<string> areas;
    for (size_t i = 0; i < cursos.size(); i++) {
        bool repetida = false;
        for (size_t j = 0; j < areas.size(); j++) {
            if (areas[j] == cursos[i].area) repetida = true;
        }
        if (!repetida) areas.push_back(cursos[i].area);
    }
    cout << "Areas academicas disponibles: ";
    for (size_t i = 0; i < areas.size(); i++) {
        cout << areas[i] << (i + 1 < areas.size() ? ", " : "\n");
    }

    cout << "Area de interes: ";
    cin >> it.area;

    intereses.push_back(it);
    cout << "Area de interes registrada correctamente.\n";
}

// ---------------------------------------------------------------------
// Generacion de archivos CSV
// ---------------------------------------------------------------------

void guardarCursosCSV(vector<Curso>& cursos) {
    ofstream archivo(RUTA_CURSOS);
    archivo << "codigo,nombre,area,creditos\n";
    for (size_t i = 0; i < cursos.size(); i++) {
        archivo << cursos[i].codigo << "," << cursos[i].nombre << ","
                << cursos[i].area << "," << cursos[i].creditos << "\n";
    }
    archivo.close();
}

void guardarPrerrequisitosCSV(vector<Prerrequisito>& prerrequisitos) {
    ofstream archivo(RUTA_PRERREQUISITOS);
    archivo << "curso,prerrequisito\n";
    for (size_t i = 0; i < prerrequisitos.size(); i++) {
        archivo << prerrequisitos[i].curso << "," << prerrequisitos[i].prerrequisito << "\n";
    }
    archivo.close();
}

void guardarHistorialCSV(vector<RegistroHistorial>& historial) {
    ofstream archivo(RUTA_HISTORIAL);
    archivo << "estudiante,codigoCurso,nota\n";
    for (size_t i = 0; i < historial.size(); i++) {
        archivo << historial[i].estudiante << "," << historial[i].codigoCurso << ","
                << historial[i].nota << "\n";
    }
    archivo.close();
}

void guardarInteresesCSV(vector<Interes>& intereses) {
    ofstream archivo(RUTA_INTERESES);
    archivo << "estudiante,area\n";
    for (size_t i = 0; i < intereses.size(); i++) {
        archivo << intereses[i].estudiante << "," << intereses[i].area << "\n";
    }
    archivo.close();
}

void guardarTodo(vector<Curso>& cursos, vector<Prerrequisito>& prerrequisitos,
                  vector<RegistroHistorial>& historial, vector<Interes>& intereses) {
    guardarCursosCSV(cursos);
    guardarPrerrequisitosCSV(prerrequisitos);
    guardarHistorialCSV(historial);
    guardarInteresesCSV(intereses);
    cout << "\n[OK] Archivos CSV actualizados en la carpeta data/.\n";
}

// ---------------------------------------------------------------------
// Consultas
// ---------------------------------------------------------------------

void mostrarCursos(vector<Curso>& cursos) {
    cout << "\n--- Cursos registrados (" << cursos.size() << ") ---\n";
    cout << left << setw(8) << "Codigo" << setw(28) << "Nombre"
         << setw(14) << "Area" << "Creditos\n";
    for (size_t i = 0; i < cursos.size(); i++) {
        cout << left << setw(8) << cursos[i].codigo << setw(28) << cursos[i].nombre
             << setw(14) << cursos[i].area << cursos[i].creditos << "\n";
    }
}

void mostrarHistorialEstudiante(vector<RegistroHistorial>& historial, vector<Curso>& cursos,
                                 const string& estudiante) {
    cout << "\n--- Historial academico de " << estudiante << " ---\n";
    bool encontrado = false;
    for (size_t i = 0; i < historial.size(); i++) {
        if (historial[i].estudiante == estudiante) {
            cout << historial[i].codigoCurso << " - "
                 << nombreDeCurso(cursos, historial[i].codigoCurso)
                 << " : " << historial[i].nota << "\n";
            encontrado = true;
        }
    }
    if (!encontrado) cout << "No se encontro historial para este estudiante.\n";
}

// aprobados = true -> lista cursos con nota >= 11; false -> nota < 11
void mostrarCursosPorEstado(vector<RegistroHistorial>& historial, vector<Curso>& cursos,
                             const string& estudiante, bool aprobados) {
    cout << "\n--- Cursos " << (aprobados ? "aprobados" : "desaprobados")
         << " de " << estudiante << " ---\n";
    bool encontrado = false;
    for (size_t i = 0; i < historial.size(); i++) {
        if (historial[i].estudiante != estudiante) continue;
        bool aprobo = historial[i].nota >= 11;
        if (aprobo == aprobados) {
            cout << historial[i].codigoCurso << " - "
                 << nombreDeCurso(cursos, historial[i].codigoCurso)
                 << " (" << historial[i].nota << ")\n";
            encontrado = true;
        }
    }
    if (!encontrado) {
        cout << "No hay cursos " << (aprobados ? "aprobados" : "desaprobados")
             << " registrados.\n";
    }
}

void mostrarReporteGeneral(vector<RegistroHistorial>& historial, vector<Curso>& cursos,
                            const string& estudiante) {
    double suma = 0;
    int aprobados = 0, desaprobados = 0, totalRegistros = 0;
    double notaMax = -1, notaMin = 21;
    string cursoMax, cursoMin;

    for (size_t i = 0; i < historial.size(); i++) {
        if (historial[i].estudiante != estudiante) continue;

        totalRegistros++;
        suma += historial[i].nota;

        if (historial[i].nota >= 11) aprobados++;
        else desaprobados++;

        if (historial[i].nota > notaMax) {
            notaMax = historial[i].nota;
            cursoMax = historial[i].codigoCurso;
        }
        if (historial[i].nota < notaMin) {
            notaMin = historial[i].nota;
            cursoMin = historial[i].codigoCurso;
        }
    }

    cout << "\n--- Reporte general ---\n";
    if (totalRegistros == 0) {
        cout << "El estudiante " << estudiante << " no tiene historial registrado.\n";
        return;
    }

    double promedio = suma / totalRegistros;

    cout << fixed << setprecision(1);
    cout << "Estudiante: " << estudiante << "\n";
    cout << "Promedio general: " << promedio << "\n";
    cout << "Cursos aprobados: " << aprobados << "\n";
    cout << "Cursos desaprobados: " << desaprobados << "\n";
    cout << "Curso con mayor nota: " << nombreDeCurso(cursos, cursoMax) << "\n";
    cout << "Curso con menor nota: " << nombreDeCurso(cursos, cursoMin) << "\n";
}

// ---------------------------------------------------------------------
// Menu principal
// ---------------------------------------------------------------------

void mostrarMenu() {
    cout << "\n===================================================\n";
    cout << " SISTEMA INTELIGENTE DE RECOMENDACION ACADEMICA (C++)\n";
    cout << "===================================================\n";
    cout << "1. Registrar curso\n";
    cout << "2. Registrar prerrequisito\n";
    cout << "3. Registrar nota de estudiante\n";
    cout << "4. Registrar area de interes\n";
    cout << "5. Mostrar cursos registrados\n";
    cout << "6. Mostrar historial academico de un estudiante\n";
    cout << "7. Mostrar cursos aprobados de un estudiante\n";
    cout << "8. Mostrar cursos desaprobados de un estudiante\n";
    cout << "9. Mostrar reporte general de un estudiante\n";
    cout << "10. Generar/actualizar archivos CSV\n";
    cout << "0. Salir\n";
    cout << "Seleccione una opcion: ";
}

int main() {
    vector<Curso> cursos;
    vector<Prerrequisito> prerrequisitos;
    vector<RegistroHistorial> historial;
    vector<Interes> intereses;

    // Se cargan datos base y se genera la primera version de los CSV
    // para que Haskell y Prolog siempre tengan archivos validos disponibles.
    cargarDatosIniciales(cursos, prerrequisitos, historial, intereses);
    guardarTodo(cursos, prerrequisitos, historial, intereses);

    int opcion = -1;
    string estudiante;

    while (opcion != 0) {
        mostrarMenu();
        cin >> opcion;

        if (cin.fail()) {
            limpiarBuffer();
            cout << "\nOpcion invalida.\n";
            continue;
        }

        switch (opcion) {
            case 1:
                registrarCurso(cursos);
                guardarTodo(cursos, prerrequisitos, historial, intereses);
                break;
            case 2:
                registrarPrerrequisito(prerrequisitos, cursos);
                guardarTodo(cursos, prerrequisitos, historial, intereses);
                break;
            case 3:
                registrarNota(historial, cursos);
                guardarTodo(cursos, prerrequisitos, historial, intereses);
                break;
            case 4:
                registrarInteres(intereses, cursos);
                guardarTodo(cursos, prerrequisitos, historial, intereses);
                break;
            case 5:
                mostrarCursos(cursos);
                break;
            case 6:
                cout << "Identificador del estudiante: ";
                cin >> estudiante;
                mostrarHistorialEstudiante(historial, cursos, estudiante);
                break;
            case 7:
                cout << "Identificador del estudiante: ";
                cin >> estudiante;
                mostrarCursosPorEstado(historial, cursos, estudiante, true);
                break;
            case 8:
                cout << "Identificador del estudiante: ";
                cin >> estudiante;
                mostrarCursosPorEstado(historial, cursos, estudiante, false);
                break;
            case 9:
                cout << "Identificador del estudiante: ";
                cin >> estudiante;
                mostrarReporteGeneral(historial, cursos, estudiante);
                break;
            case 10:
                guardarTodo(cursos, prerrequisitos, historial, intereses);
                break;
            case 0:
                cout << "\nSaliendo del sistema...\n";
                break;
            default:
                cout << "\nOpcion invalida.\n";
        }
    }

    return 0;
}
