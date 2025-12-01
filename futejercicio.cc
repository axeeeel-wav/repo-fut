#include <iostream>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

// =============================================
// =========== 1. STRUCT DEL JUGADOR ===========
// =============================================
struct Jugador {
    string nombre;
    string dorsal;
    int goles;
    int partidos;
    float promedio;

    Jugador() {
        nombre = "";
        dorsal = "";
        goles = 0;
        partidos = 0;
        promedio = 0.0;
    }
};

// map principal:
// key = nombre del equipo
// value = map de jugadores (key = dorsal)
map<string, map<string, Jugador>> mundial;


// =========================================================
// =========== 2. FUNCION SOLICITAR INFORMACIÓN ============
// =========================================================
void solicitarInformacion(Jugador &j) {
    cout << "Ingrese nombre del jugador: ";
    getline(cin, j.nombre);

    cout << "Ingrese dorsal: ";
    getline(cin, j.dorsal);

    cout << "Ingrese cantidad de goles: ";
    cin >> j.goles;

    cout << "Ingrese partidos jugados: ";
    cin >> j.partidos;

    cin.ignore(); // limpiar buffer
}


// =====================================================
// ===== 3. FUNCION PARA CALCULAR PROMEDIO DE GOLES ====
// =====================================================
void calcularPromedio(Jugador &j) {
    if (j.partidos > 0)
        j.promedio = (float)j.goles / j.partidos;
    else
        j.promedio = 0.0;
}


// ================================================================
// =========== 4. ACTUALIZAR ESTADÍSTICAS DE UN JUGADOR ===========
// ================================================================
void actualizarEstadisticas(map<string, map<string, Jugador>> &mundial,
                            string equipo, string dorsal) {
    if (mundial.count(equipo) == 0) {
        cout << "El equipo no existe.\n";
        return;
    }
    if (mundial[equipo].count(dorsal) == 0) {
        cout << "El jugador no existe.\n";
        return;
    }

    int nuevosGoles, nuevosPartidos;

    cout << "Ingrese nuevos goles del jugador: ";
    cin >> nuevosGoles;
    cout << "Ingrese nuevos partidos jugados: ";
    cin >> nuevosPartidos;
    cin.ignore();

    mundial[equipo][dorsal].goles = nuevosGoles;
    mundial[equipo][dorsal].partidos = nuevosPartidos;

    calcularPromedio(mundial[equipo][dorsal]);

    cout << "Estadísticas actualizadas correctamente.\n";
}


// =====================================================================
// ======= 5. FUNCIÓN MOSTRAR INFORMACIÓN POR EQUIPO (OPCIÓN 4) ========
// =====================================================================
void mostrarInfoEquipo(string equipo,
                       map<string, map<string, Jugador>> &mundial) {
    if (mundial.count(equipo) == 0) {
        cout << "El equipo no existe.\n";
        return;
    }

    cout << "\n===== INFORMACIÓN DEL EQUIPO: " << equipo << " =====\n";

    for (auto &p : mundial[equipo]) {
        Jugador j = p.second;
        cout << "\nJugador: " << j.nombre << endl;
        cout << "Dorsal: " << j.dorsal << endl;
        cout << "Goles: " << j.goles << endl;
        cout << "Partidos: " << j.partidos << endl;
        cout << "Promedio de goles: " << j.promedio << endl;
    }
}


// =============================================
// ================ MENÚ ========================
// =============================================
void menu() {
    int opcion;

    do {
        cout << "\n=========== MENU ===========\n";
        cout << "1. Registrar jugador\n";
        cout << "2. Actualizar estadísticas\n";
        cout << "3. Mostrar información por equipo\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;
        cin.ignore();

        if (opcion == 1) {

            string equipo;
            Jugador j;

            cout << "Ingrese nombre del equipo: ";
            getline(cin, equipo);

            solicitarInformacion(j);
            calcularPromedio(j);

            mundial[equipo][j.dorsal] = j;

            cout << "Jugador registrado con éxito.\n";

        } else if (opcion == 2) {

            string equipo, dorsal;

            cout << "Ingrese nombre del equipo: ";
            getline(cin, equipo);
            cout << "Ingrese dorsal del jugador: ";
            getline(cin, dorsal);

            actualizarEstadisticas(mundial, equipo, dorsal);

        } else if (opcion == 3) {

            string equipo;
            cout << "Ingrese nombre del equipo: ";
            getline(cin, equipo);

            mostrarInfoEquipo(equipo, mundial);

        } else if (opcion == 4) {
            cout << "Saliendo del programa...\n";
        } else {
            cout << "Opción no válida. Intente nuevamente.\n";
        }

    } while (opcion != 4);
}


// =============================
// ========== MAIN =============
// =============================
int main() {
    menu();
    return 0;
}
