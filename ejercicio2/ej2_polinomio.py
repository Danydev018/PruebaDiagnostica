import time
import math
from typing import List, Tuple


def generar_triangulo_pascal(n: int) -> List[List[int]]:
    triangulo = []
    for i in range(n + 1):
        fila = [1] * (i + 1)
        for j in range(1, i):
            fila[j] = triangulo[i - 1][j - 1] + triangulo[i - 1][j]
        triangulo.append(fila)
    return triangulo


def mostrar_triangulo_pascal(triangulo: List[List[int]], n: int) -> None:
    print(f"\n=== TRIÁNGULO DE PASCAL PARA n = {n} ===")

    # Mostrar solo primeras y últimas filas para n grandes
    filas_a_mostrar = min(n, 15)

    for i in range(filas_a_mostrar + 1):
        print(f"Fila {i:3}: ", end="")
        # Espacios para centrar
        print("  " * (n - i), end="")
        for j in range(i + 1):
            print(f"{triangulo[i][j]:12} ", end="")
        print()

    if n > 15:
        print("...")
        # Mostrar algunas filas del medio y final
        filas_intermedias = min(5, n - 16)
        for i in range(16, 16 + filas_intermedias):
            print(f"Fila {i:3}: ", end="")
            print(
                f"{triangulo[i][0]} {triangulo[i][1]} ... {triangulo[i][i // 2]} ... {triangulo[i][i - 1]} {triangulo[i][i]}"
            )

        if n > 21:
            print("...")

        # Mostrar últimas 5 filas
        for i in range(max(n - 4, 16 + filas_intermedias), n + 1):
            print(f"Fila {i:3}: ", end="")
            print(
                f"{triangulo[i][0]} {triangulo[i][1]} ... {triangulo[i][i // 2]} ... {triangulo[i][i - 1]} {triangulo[i][i]}"
            )


def generar_polinomio(triangulo: List[List[int]], n: int) -> List[int]:
    return triangulo[n]


def mostrar_polinomio(coeficientes: List[int], n: int) -> None:
    print(f"\n=== POLINOMIO (x+1)^{n} ===")
    print("f(x) = ", end="")

    primer_termino = True
    for i in range(n, -1, -1):
        if coeficientes[i] != 0:
            if not primer_termino and coeficientes[i] > 0:
                print(" + ", end="")
            elif coeficientes[i] < 0:
                print(" - ", end="")

            coef_abs = abs(coeficientes[i])
            if i == 0:
                print(coef_abs, end="")
            elif i == 1:
                if coef_abs == 1:
                    print("x", end="")
                else:
                    print(f"{coef_abs}x", end="")
            else:
                if coef_abs == 1:
                    print(f"x^{i}", end="")
                else:
                    print(f"{coef_abs}x^{i}", end="")

            primer_termino = False
    print()


def evaluar_polinomio_con_pasos(coeficientes: List[int], n: int, x: float) -> None:
    print(f"\n=== EVALUACIÓN DEL POLINOMIO PARA x = {x} ===")

    # Mostrar la expresión
    print("Calculando f(", x, ") = ", end="", sep="")

    primer_termino = True
    for i in range(n, -1, -1):
        if coeficientes[i] != 0:
            if not primer_termino and coeficientes[i] > 0:
                print(" + ", end="")

            if i == 0:
                print(coeficientes[i], end="")
            elif i == 1:
                if coeficientes[i] == 1:
                    print(f"({x})", end="")
                else:
                    print(f"{coeficientes[i]}*({x})", end="")
            else:
                if coeficientes[i] == 1:
                    print(f"({x})^{i}", end="")
                else:
                    print(f"{coeficientes[i]}*({x})^{i}", end="")

            primer_termino = False
    print("\n")

    # Calcular y mostrar cada término paso a paso
    resultado = 0.0
    print("Calculando términos:\n")

    for i in range(n, -1, -1):
        if coeficientes[i] != 0:
            potencia = math.pow(x, i)
            termino = float(coeficientes[i]) * potencia
            resultado += termino

            print(f"Término x^{i}:")
            print(f"  Coeficiente: {coeficientes[i]}")
            print(f"  Cálculo: {coeficientes[i]} * {x}^{i}", end="")
            if i > 1:
                print(f" = {coeficientes[i]} * {potencia}", end="")
            print(f" = {termino}")
            print(f"  Suma parcial: {resultado}\n")

    print("=== RESULTADO FINAL ===")
    print(f"f({x}) = {resultado}")

    # Verificación directa
    verificacion = math.pow(x + 1, n)
    print(f"Verificación: ({x} + 1)^{n} = {verificacion}")
    print(f"Diferencia: {abs(resultado - verificacion)}")


def validar_n(n: int) -> bool:
    return n >= 0


def main():
    """Función principal del programa"""
    print("=== EXPANDIR (x+1)^n MEDIANTE TRIÁNGULO DE PASCAL (PYTHON) ===")

    triangulo = None
    coeficientes = None

    while True:
        try:
            n_input = input(
                "\nIngrese el valor de n (entero no negativo, -1 para salir): "
            )
            n = int(n_input)

            if n == -1:
                print("Saliendo del programa...")
                break

            if not validar_n(n):
                print("Error: n debe ser un entero no negativo.")
                continue

            if n > 1000:
                print("ADVERTENCIA: n > 1000 puede tomar tiempo considerable")

            print(f"\nGenerando triángulo de Pascal para n = {n}...")

            # Medir tiempo de generación
            inicio = time.time()
            triangulo = generar_triangulo_pascal(n)
            fin = time.time()
            tiempo_generacion = (fin - inicio) * 1000  # Convertir a milisegundos

            mostrar_triangulo_pascal(triangulo, n)

            coeficientes = generar_polinomio(triangulo, n)
            mostrar_polinomio(coeficientes, n)

            print(f"\nTriángulo generado en: {tiempo_generacion:.2f} milisegundos")

            # Evaluar el polinomio
            try:
                x_input = input("\nIngrese el valor de x para evaluar el polinomio: ")
                x = float(x_input)

                evaluar_polinomio_con_pasos(coeficientes, n, x)

            except ValueError:
                print("Error: x debe ser un número válido.")
                continue

        except ValueError:
            print("Error: n debe ser un número entero válido.")
            continue
        except KeyboardInterrupt:
            print("\n\nPrograma interrumpido por el usuario.")
            break
        except Exception as e:
            print(f"Error inesperado: {e}")
            continue


if __name__ == "__main__":
    main()
