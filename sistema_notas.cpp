#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

// ============================================================
//  FUNCIONES
// ============================================================

// Muestra el menu principal
void mostrarMenu() {
    cout << "\n========================================\n";
    cout << "   SISTEMA DE REGISTRO DE NOTAS\n";
    cout << "========================================\n";
    cout << "1. Registrar estudiante y nota\n";
    cout << "2. Ver todos los estudiantes\n";
    cout << "3. Ver estadisticas (promedio, max, min)\n";
    cout << "4. Salir\n";
    cout << "Elige una opcion: ";
}

// Valida que la nota este entre 0 y 20
bool notaValida(float nota) {
    return (nota >= 0 && nota <= 20);
}

// Registra un nuevo estudiante con su nota
void registrarEstudiante(vector<string>& nombres, vector<float>& notas) {
    string nombre;
    float nota;

    cout << "\nIngresa el nombre del estudiante: ";
    cin.ignore();
    getline(cin, nombre);

    if (nombre.empty()) {
        cout << "[ERROR] El nombre no puede estar vacio.\n";
        return;
    }

    cout << "Ingresa la nota (0 - 20): ";

    // Manejo de excepcion: si el usuario escribe letras en vez de numero
    if (!(cin >> nota)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Nota invalida. Debes ingresar un numero.\n";
        return;
    }

    if (!notaValida(nota)) {
        cout << "[ERROR] La nota debe estar entre 0 y 20.\n";
        return;
    }

    nombres.push_back(nombre);
    notas.push_back(nota);
    cout << "[OK] Estudiante registrado correctamente.\n";
}

// Muestra la lista de todos los estudiantes
void verEstudiantes(const vector<string>& nombres, const vector<float>& notas) {
    if (nombres.empty()) {
        cout << "\nNo hay estudiantes registrados aun.\n";
        return;
    }

    cout << "\n--- LISTA DE ESTUDIANTES ---\n";
    for (int i = 0; i < nombres.size(); i++) {
        cout << i + 1 << ". " << nombres[i] << " -> Nota: " << notas[i] << "\n";
    }
}

// Calcula y muestra promedio, nota maxima y minima
void verEstadisticas(const vector<string>& nombres, const vector<float>& notas) {
    if (notas.empty()) {
        cout << "\nNo hay datos para mostrar estadisticas.\n";
        return;
    }

    float suma = 0;
    float maxNota = notas[0];
    float minNota = notas[0];
    int idxMax = 0, idxMin = 0;

    for (int i = 0; i < notas.size(); i++) {
        suma += notas[i];
        if (notas[i] > maxNota) {
            maxNota = notas[i];
            idxMax = i;
        }
        if (notas[i] < minNota) {
            minNota = notas[i];
            idxMin = i;
        }
    }

    float promedio = suma / notas.size();

    cout << "\n--- ESTADISTICAS ---\n";
    cout << "Total de estudiantes : " << notas.size() << "\n";
    cout << "Promedio del grupo   : " << promedio << "\n";
    cout << "Nota mas alta        : " << maxNota << " (" << nombres[idxMax] << ")\n";
    cout << "Nota mas baja        : " << minNota << " (" << nombres[idxMin] << ")\n";
}

// ============================================================
//  FUNCION PRINCIPAL
// ============================================================
int main() {
    vector<string> nombres;
    vector<float> notas;
    int opcion;

    do {
        mostrarMenu();

        // Manejo de excepcion: si el usuario escribe letras en el menu
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Opcion invalida. Ingresa un numero del 1 al 4.\n";
            continue;
        }

        switch (opcion) {
            case 1:
                registrarEstudiante(nombres, notas);
                break;
            case 2:
                verEstudiantes(nombres, notas);
                break;
            case 3:
                verEstadisticas(nombres, notas);
                break;
            case 4:
                cout << "\nSaliendo del programa. Hasta luego!\n";
                break;
            default:
                cout << "[ERROR] Opcion no valida. Elige entre 1 y 4.\n";
        }

    } while (opcion != 4);

    return 0;
}
