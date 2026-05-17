#include <iostream>
#include <string>
#include <chrono>

using namespace std;
using namespace chrono;

// Estructura del nodo
struct Participante {
    string nombre;
    string telefono;
    string horaRegistro;
    Participante* siguiente;
};

// Función para insertar inscripción al final
void insertarParticipante(Participante*& cabeza, string nombre, string telefono, string horaRegistro) {

    auto inicio = high_resolution_clock::now();

    Participante* nuevo = new Participante;

    nuevo->nombre = nombre;
    nuevo->telefono = telefono;
    nuevo->horaRegistro = horaRegistro;
    nuevo->siguiente = nullptr;

    if (cabeza == nullptr) {
        cabeza = nuevo;
    }
    else {
        Participante* temp = cabeza;

        while (temp->siguiente != nullptr) {
            temp = temp->siguiente;
        }

        temp->siguiente = nuevo;
    }

    auto fin = high_resolution_clock::now();
    auto duracion = duration_cast<microseconds>(fin - inicio);

    cout << "Tiempo de insertar participante: "
        << duracion.count() << " microsegundos\n";
}

// Función para mostrar inscritos
void mostrarLista(Participante* cabeza) {

    auto inicio = high_resolution_clock::now();

    if (cabeza == nullptr) {
        cout << "\nNo hay participantes registrados.\n";
        return;
    }

    Participante* temp = cabeza;

    cout << "\n===== LISTA DE PARTICIPANTES =====\n";

    while (temp != nullptr) {

        cout << "Nombre: " << temp->nombre << endl;
        cout << "Telefono: " << temp->telefono << endl;
        cout << "Hora de registro: " << temp->horaRegistro << endl;
        cout << "-----------------------------\n";

        temp = temp->siguiente;
    }

    auto fin = high_resolution_clock::now();
    auto duracion = duration_cast<microseconds>(fin - inicio);

    cout << "Tiempo de mostrar lista: "
        << duracion.count() << " microsegundos\n";
}

// Función para buscar teléfono
void buscarTelefono(Participante* cabeza, string telefonoBuscado) {

    auto inicio = high_resolution_clock::now();

    Participante* temp = cabeza;
    bool encontrado = false;

    while (temp != nullptr) {

        if (temp->telefono == telefonoBuscado) {

            cout << "\nParticipante encontrado:\n";
            cout << "Nombre: " << temp->nombre << endl;
            cout << "Telefono: " << temp->telefono << endl;
            cout << "Hora de registro: " << temp->horaRegistro << endl;

            encontrado = true;
            break;
        }

        temp = temp->siguiente;
    }

    if (!encontrado) {
        cout << "\nEl numero no se encuentra registrado.\n";
    }

    auto fin = high_resolution_clock::now();
    auto duracion = duration_cast<microseconds>(fin - inicio);

    cout << "Tiempo de busqueda: "
        << duracion.count() << " microsegundos\n";
}

int main() {

    auto inicioTotal = high_resolution_clock::now();

    Participante* lista = nullptr;

    int cantidad;

    cout << "Ingrese la cantidad de participantes: ";
    cin >> cantidad;

    cin.ignore();

    for (int i = 0; i < cantidad; i++) {

        string nombre, telefono, horaRegistro;

        cout << "\n===== PARTICIPANTE " << i + 1 << " =====\n";

        cout << "Nombre del participante: ";
        getline(cin, nombre);

        cout << "Numero de telefono: ";
        getline(cin, telefono);

        cout << "Hora de registro: ";
        getline(cin, horaRegistro);

        insertarParticipante(lista, nombre, telefono, horaRegistro);
    }

    mostrarLista(lista);

    string telefonoBuscado;

    cout << "\nIngrese el numero de telefono a buscar: ";
    getline(cin, telefonoBuscado);

    buscarTelefono(lista, telefonoBuscado);

    auto finTotal = high_resolution_clock::now();

    auto duracionTotal = duration_cast<microseconds>(finTotal - inicioTotal);

    cout << "\nTiempo total del programa: "
        << duracionTotal.count() << " microsegundos\n";

    return 0;
}