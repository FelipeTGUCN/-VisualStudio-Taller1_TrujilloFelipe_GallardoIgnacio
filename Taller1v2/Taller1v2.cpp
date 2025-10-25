#include <iostream>
#include <ctime>
#include <cstdlib>
#include "Ciudad.h"
#include "Ladron.h"
using namespace std;

int main() {
    srand((unsigned)time(NULL));

    cout << "=== Taller MPP - Recorrido del ladron ===\n";

    
    string archivo = "ciudad.txt";
    cout << "Se usará archivo por defecto: ciudad.txt\n";

    Ciudad ciudad;
    ciudad.cargarDesdeArchivo(archivo);

    // Mostrar mapa inicial
    ciudad.mostrarMapa();

    // Preguntar opciones (usar while+if para validar)
    int tmp;
    int usarPerros = 0, usarAlarmas = 0, modoNoche = 0;

    // Perros (1/0)
    while (true) {
        cout << "\n¿Considerar perros? (1=Si, 0=No): ";
        if (cin >> tmp && (tmp == 0 || tmp == 1)) { usarPerros = tmp; break; }
        else {
            cout << "Entrada inválida. Intente de nuevo.\n";
            cin.clear(); cin.ignore(10000, '\n');
        }
    }

    // Alarmas
    while (true) {
        cout << "¿Considerar alarmas? (1=Si, 0=No): ";
        if (cin >> tmp && (tmp == 0 || tmp == 1)) { usarAlarmas = tmp; break; }
        else {
            cout << "Entrada inválida. Intente de nuevo.\n";
            cin.clear(); cin.ignore(10000, '\n');
        }
    }

    // Modo noche
    while (true) {
        cout << "Modo noche? (1=Noche, 0=Dia): ";
        if (cin >> tmp && (tmp == 0 || tmp == 1)) { modoNoche = tmp; break; }
        else {
            cout << "Entrada inválida. Intente de nuevo.\n";
            cin.clear(); cin.ignore(10000, '\n');
        }
    }

    // Aplicar eventos en la ciudad (modifican habilitado)
    ciudad.aplicarEventos(usarPerros != 0, usarAlarmas != 0, modoNoche != 0);

    // Mostrar mapa luego de eventos
    cout << "\nMapa luego de aplicar eventos (\"#\" = inhabilitada):\n";
    ciudad.mostrarMapa();

    // Configurar ladrón: pedir fila, columna, movimientos (validar)
    int filas = ciudad.getFilas();
    int columnas = ciudad.getColumnas();
    int filaInicio, colInicio, movimientos;

    while (true) {
        cout << "\nIngrese fila inicial del ladrón (0 - " << filas - 1 << "): ";
        if (cin >> filaInicio && filaInicio >= 0 && filaInicio < filas) break;
        else { cout << "Entrada inválida.\n"; cin.clear(); cin.ignore(10000, '\n'); }
    }

    while (true) {
        cout << "Ingrese columna inicial del ladrón (0 - " << columnas - 1 << "): ";
        if (cin >> colInicio && colInicio >= 0 && colInicio < columnas) break;
        else { cout << "Entrada inválida.\n"; cin.clear(); cin.ignore(10000, '\n'); }
    }

    while (true) {
        cout << "Ingrese número máximo de movimientos (1 - 1000): ";
        if (cin >> movimientos && movimientos > 0 && movimientos <= 1000) break;
        else { cout << "Entrada inválida.\n"; cin.clear(); cin.ignore(10000, '\n'); }
    }

    // Iniciar y ejecutar recorrido
    Ladron ladron;
    ladron.iniciar(filaInicio, colInicio, movimientos);
    ladron.recorrer(ciudad);

    cout << "\nFin del programa. Saludos!\n";
    return 0;
}

