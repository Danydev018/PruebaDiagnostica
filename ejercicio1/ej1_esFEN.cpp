#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int verificarSlash(string texto);
bool verificarSegmentos(string texto);
bool verificarLetra(char letra);


int main() {
    string notacion = "rnbqkbnr/pppp2pp/8/8/8/8/PPPPPPPP/RNBQKBNR";

    bool esFen = verificarSegmentos(notacion);
    if (!esFen) {
        cout << " Por lo tanto la cadena proporcionada no es Fen."<<endl;
    } else {
        cout << "La cadena de texto proporcionada califica para notacion FEN!"<< endl;
    }
    return 0;
}

int verificarSlash(string texto) {
    int cantSlash = 0;
    int i = 0;
    for (i = 0 ; i < texto.size() ; i++) {

        if (static_cast<char>(texto[i]) == '/') {
            cantSlash++;
        }
    }
    return cantSlash;
}

bool verificarSegmentos(string texto) {

    int cantSlash = verificarSlash(texto);
    int acumSegmento = 0;
    int posSegmento = 0;
    int filas = 8;
    int i=0;

    if ( cantSlash != filas -1  ){
        cout << "El numero de slashes deben ser 7 y en el string hay: "<< cantSlash << endl; return false;
    }

        for (int i = 0 ; i < texto.size() ; i++) {
            if (texto[i] == '/') {
                if (acumSegmento != filas) {
                    cout << "el segmento numero "<<  posSegmento + 1 << " No cumple con los requisitos para notacion FEN."<< endl;
                    return false;
                }
                posSegmento++;
                acumSegmento = 0;


            } else if( verificarLetra( texto[i])  ) {
                acumSegmento++;

            } else if ( isdigit(texto[i])) {

                    acumSegmento = acumSegmento + texto[i] - '0';

            } else {
                cout << "el segmento "<< posSegmento + 1 << " posee una caracter invalido "<< texto[i] << endl;
                return false;
            }
        }


    return true;

}

bool verificarLetra(char letra) {

    switch (letra) {
        case 'p' : return true;
        case 'r' : return true;
        case 'n' : return true;
        case 'b' : return true;
        case 'q' : return true;
        case 'k' : return true;
        case 'K' : return true;
        case 'Q' : return true;
        case 'B' : return true;
        case 'N' : return true;
        case 'R' : return true;
        case 'P' : return true;
        default : return false;
    }
}
