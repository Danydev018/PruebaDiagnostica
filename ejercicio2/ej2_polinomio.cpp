#include <iostream>
#include <iomanip>
#include <cmath>
#include <chrono>
#include <gmpxx.h>

using namespace std;
using namespace std::chrono;

mpz_class** generarTrianguloPascal(int n);
void liberarTrianguloPascal(mpz_class** triangulo, int n);
void mostrarTrianguloPascal(mpz_class** triangulo, int n);
mpz_class* generarPolinomio(mpz_class** triangulo, int n);
void mostrarPolinomio(mpz_class* coeficientes, int n);
void evaluarPolinomioConPasos(mpz_class* coeficientes, int n, double x);
bool validarN(int n);

int main() {
    int n = 0;
    mpz_class* coeficientes = nullptr;
    mpz_class** triangulo = nullptr;

    cout << "=== EXPANDIR (x+1)^n MEDIANTE TRIANGULO DE PASCAL (GMP) ===" << endl;

    do {
        cout << "\nIngrese el valor de n (entero no negativo, -1 para salir): ";
        cin >> n;

        if (n == -1) {
            cout << "Saliendo del programa..." << endl;
            break;
        }

        if (!validarN(n)) {
            cout << "Error: n debe ser un entero no negativo." << endl;
            continue;
        }

        if (n > 1000) {
            cout << "ADVERTENCIA: n > 1000 puede tomar tiempo considerable" << endl;
        }

        // Liberar memoria anterior
        if (triangulo != nullptr) {
            liberarTrianguloPascal(triangulo, n);
        }
        if (coeficientes != nullptr) {
            delete[] coeficientes;
        }

        cout << "\nGenerando triangulo de Pascal para n = " << n << "..." << endl;
        auto inicio = high_resolution_clock::now();

        triangulo = generarTrianguloPascal(n);

        auto fin = high_resolution_clock::now();
        auto duracion = duration_cast<milliseconds>(fin - inicio);

        mostrarTrianguloPascal(triangulo, n);

        coeficientes = generarPolinomio(triangulo, n);
        mostrarPolinomio(coeficientes, n);
        cout << "\nTriangulo generado en: " << duracion.count() << " milisegundos" << endl;

        double x;
        cout << "\nIngrese el valor de x para evaluar el polinomio: ";
        cin >> x;

        evaluarPolinomioConPasos(coeficientes, n, x);

    } while (n != -1);

    // Liberar memoria
    if (triangulo != nullptr) {
        liberarTrianguloPascal(triangulo, n);
    }
    if (coeficientes != nullptr) {
        delete[] coeficientes;
    }

    return 0;
}


mpz_class** generarTrianguloPascal(int n) {
    mpz_class** triangulo = new mpz_class*[n + 1];
    for (int i = 0; i <= n; i++) {
        triangulo[i] = new mpz_class[i + 1];
        triangulo[i][0] = 1;
        triangulo[i][i] = 1;

        for (int j = 1; j < i; j++) {
            triangulo[i][j] = triangulo[i - 1][j - 1] + triangulo[i - 1][j];
        }
    }
    return triangulo;
}


void liberarTrianguloPascal(mpz_class** triangulo, int n) {
    for (int i = 0; i <= n; i++) {
        delete[] triangulo[i];
    }
    delete[] triangulo;
}

void mostrarTrianguloPascal(mpz_class** triangulo, int n) {
    cout << "\n=== TRIANGULO DE PASCAL PARA n = " << n << " ===" << endl;

    // Mostrar solo primeras y últimas filas para n grandes
    int filasAMostrar = min(n, 15);

    for (int i = 0; i <= filasAMostrar; i++) {
        cout << "Fila " << setw(3) << i << ": ";
        for (int j = 0; j <= i; j++) {
            cout << setw(12) << triangulo[i][j] << " ";
        }
        cout << endl;
    }

    if (n > 15) {
        cout << "...\n";
        // Mostrar algunas filas del medio y final
        int filasIntermedias = min(5, n - 16);
        for (int i = 16; i < 16 + filasIntermedias; i++) {
            cout << "Fila " << setw(3) << i << ": ";
            cout << triangulo[i][0] << " " << triangulo[i][1] << " ... "
                 << triangulo[i][i/2] << " ... " << triangulo[i][i-1] << " " << triangulo[i][i];
            cout << endl;
        }
        if (n > 21) {
            cout << "...\n";
        }
        // Mostrar últimas 5 filas
        for (int i = max(n-4, 16 + filasIntermedias); i <= n; i++) {
            cout << "Fila " << setw(3) << i << ": ";
            cout << triangulo[i][0] << " " << triangulo[i][1] << " ... "
                 << triangulo[i][i/2] << " ... " << triangulo[i][i-1] << " " << triangulo[i][i];
            cout << endl;
        }
    }
}

mpz_class* generarPolinomio(mpz_class** triangulo, int n) {
    mpz_class* coeficientes = new mpz_class[n + 1];
    for (int i = 0; i <= n; i++) {
        coeficientes[i] = triangulo[n][i];
    }
    return coeficientes;
}

void mostrarPolinomio(mpz_class* coeficientes, int n) {
    cout << "\n=== POLINOMIO (x+1)^" << n << " ===" << endl;
    cout << "f(x) = ";

    bool primerTermino = true;
    for (int i = n; i >= 0; i--) {
        if (coeficientes[i] != 0) {
            if (!primerTermino) {
                cout << " + ";
            }

            if (i == 0) {
                cout << coeficientes[i];
            } else if (i == 1) {
                if (coeficientes[i] == 1) {
                    cout << "x";
                } else {
                    cout << coeficientes[i] << "x";
                }
            } else {
                if (coeficientes[i] == 1) {
                    cout << "x^" << i;
                } else {
                    cout << coeficientes[i] << "x^" << i;
                }
            }
            primerTermino = false;
        }
    }
    cout << endl;


}

void evaluarPolinomioConPasos(mpz_class* coeficientes, int n, double x) {
    cout << "\n=== EVALUACION DEL POLINOMIO PARA x = " << x << " ===" << endl;

    // Para evaluación usamos double ya que mpz_class es para coeficientes enteros
    double resultado = 0;

    cout << "Calculando f(" << x << ") = ";

    // Mostrar expresión
    for (int i = n; i >= 0; i--) {
        if (i < n && coeficientes[i] != 0) cout << " + ";
        if (coeficientes[i] != 0) {
            if (i == 0) {
                cout << coeficientes[i];
            } else if (i == 1) {
                if (coeficientes[i] == 1) {
                    cout << "(" << x << ")";
                } else {
                    cout << coeficientes[i] << "*(" << x << ")";
                }
            } else {
                if (coeficientes[i] == 1) {
                    cout << "(" << x << ")^" << i;
                } else {
                    cout << coeficientes[i] << "*(" << x << ")^" << i;
                }
            }
        }
    }
    cout << endl << endl;

    cout << "Calculando terminos:" << endl << endl;

    for (int i = n; i >= 0; i--) {
        if (coeficientes[i] != 0) {
            // Convertir mpz_class a double para el cálculo
            double coef = coeficientes[i].get_d();
            double potencia = pow(x, i);
            double termino = coef * potencia;
            resultado += termino;

            cout << "Termino x^" << i << ":" << endl;
            cout << "  Coeficiente: " << coeficientes[i] << endl;
            cout << "  Calculo: " << coef << " * " << x << "^" << i;
            if (i > 1) {
                cout << " = " << coef << " * " << potencia;
            }
            cout << " = " << termino << endl;
            cout << "  Suma parcial: " << resultado << endl << endl;
        }
    }

    cout << "=== RESULTADO FINAL ===" << endl;
    cout << "f(" << x << ") = " << resultado << endl;

    // Verificación directa
    double verificacion = pow(x + 1, n);
    cout << "Verificacion: (" << x << " + 1)^" << n << " = " << verificacion << endl;
    cout << "Diferencia: " << abs(resultado - verificacion) << endl;
}

bool validarN(int n) {
    return n >= 0;
}
