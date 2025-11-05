#include <iostream>
#include <string>
#include <cctype>
#include <map>
using namespace std;

bool esCaracterIdentificador(char c) {
    return isalnum(c) || c == '_';
}

string traducirPalabra(const string& palabra) {
    static const map<string, string> diccionario = {
        {"if", "si"}, {"else", "sino"}, {"while", "mientras"}, {"for", "para"},
        {"int", "entero"}, {"float", "flotante"}, {"char", "caracter"},
        {"return", "devolver"}, {"printf", "imprimir"}, {"scanf", "leer"},
        {"void", "vacio"}, {"struct", "estructura"}, {"break", "romper"},
        {"continue", "continuar"}, {"switch", "interruptor"}, {"case", "caso"}
    };

    auto it = diccionario.find(palabra);
    return (it != diccionario.end()) ? it->second : "";
}


string* traducirCodigoC(const string& codigoFuente) {

    string* codigoTraducido = new string();
    size_t i = 0;
    size_t longitud = codigoFuente.length();

    while (i < longitud) {
        if (isalpha(codigoFuente[i]) || codigoFuente[i] == '_') {
            string palabra;

            while (i < longitud && esCaracterIdentificador(codigoFuente[i])) {
                palabra += codigoFuente[i++];
            }

            string traduccion = traducirPalabra(palabra);
            *codigoTraducido += !traduccion.empty() ? traduccion : palabra;
        } else {
            *codigoTraducido += codigoFuente[i++];
        }
    }

    return codigoTraducido;
}


string* cargarProgramaC() {

    string* programaC = new string(R"(
#include <stdio.h>

int main() {
    int edad = 0;
    float altura = 0.0;
    char nombre[50];

    printf("Ingrese su nombre: ");
    scanf("%s", nombre);

    printf("Ingrese su edad: ");
    scanf("%d", &edad);

    printf("Ingrese su altura en metros: ");
    scanf("%f", &altura);

    if (edad >= 18) {
        printf("Eres mayor de edad\n");
    } else {
        printf("Eres menor de edad\n");
    }

    for (int i = 0; i < 3; i++) {
        printf("Iteracion %d\n", i);
    }

    int opcion = 2;
    switch (opcion) {
        case 1:
            printf("Opcion 1\n");
            break;
        case 2:
            printf("Opcion 2\n");
            break;
        default:
            printf("Otra opcion\n");
    }

    return 0;
}
)");

    return programaC;
}

int main() {

    string* programaC = cargarProgramaC();

    cout << "=== PROGRAMA ORIGINAL EN C ===" << endl;
    cout << *programaC << endl;


    string* codigoTraducido = traducirCodigoC(*programaC);

    cout << "\n=== PROGRAMA TRADUCIDO ===" << endl;
    cout << *codigoTraducido << endl;


    cout << "=== INFORMACION DE MEMORIA ===" << endl;
    cout << "Tamaño del programa original: " << programaC->length() << " caracteres" << endl;
    cout << "Tamaño del programa traducido: " << codigoTraducido->length() << " caracteres" << endl;
    cout << "Dirección memoria programa original: " << programaC << endl;
    cout << "Dirección memoria programa traducido: " << codigoTraducido << endl;


    delete programaC;
    delete codigoTraducido;

    cout << "\nMemoria liberada correctamente." << endl;

    return 0;
}
