#include <iostream>
#include <string>
#include <regex>

using namespace std;

class Validador {
public:
    // Método para validar notación científica
    bool esNotacionCientifica(const string& cadena) {
        regex patron(R"(^[-+]?[0-9]*\.?[0-9]+[eE][-+]?[0-9]+$)");
        return regex_match(cadena, patron);
    }

    // Método para validar dirección IP
    bool esDireccionIP(const string& cadena) {
        regex patron(R"(^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$)");
        return regex_match(cadena, patron);
    }

    // Método para validar correo electrónico
    bool esCorreoElectronico(const string& cadena) {
        regex patron(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
        return regex_match(cadena, patron);
    }

    // Método principal que determina el formato
    string determinarFormato(const string& cadena) {
        if (esCorreoElectronico(cadena)) {
            return "Correo electronico";
        } else if (esDireccionIP(cadena)) {
            return "direccion IP";
        } else if (esNotacionCientifica(cadena)) {
            return "Notacion Cientifica";
        } else {
            return "Formato desconocido";
        }
    }
};

int main() {
    Validador validador;
    string cadena;

    cout << "=== IDENTIFICADOR DE FORMATOS ===" << endl;
    cout << "Formatos reconocidos:" << endl;
    cout << "- Notación científica (ej: 1.23e10, -4.56E-5)" << endl;
    cout << "- Dirección IP (ej: 192.168.1.1, 10.0.0.255)" << endl;
    cout << "- Correo electrónico (ej: usuario@dominio.com)" << endl;
    cout << "==================================" << endl;

    while (true) {
        cout << "\nIngrese una cadena (o 'salir' para terminar): ";
        cin >> cadena;

        if (cadena == "salir") {
            break;
        }

        if (cadena.empty()) {
            cout << "Por favor, ingrese una cadena válida." << endl;
            continue;
        }

        string formato = validador.determinarFormato(cadena);
        cout << "La cadena \"" << cadena << "\" es de formato: " << formato << endl;
    }

    return 0;
}
