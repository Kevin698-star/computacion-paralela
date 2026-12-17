import pandas as pd
from graphviz import Digraph
from itertools import product

class DFA:
    def __init__(self, estados, alfabeto, inicial, finales, transiciones):
        self.estados = estados
        self.alfabeto = alfabeto
        self.inicial = inicial
        self.finales = finales
        self.transiciones = transiciones

    def mostrar_matriz(self):
        df = pd.DataFrame(self.transiciones).T
        print("\nMatriz de transicion:")
        print(df)

    def evaluar(self, cadena):
        estado_actual = self.inicial
        print(f"\nInicio en el estado: {estado_actual}")

        for simbolo in cadena:
            if simbolo not in self.alfabeto:
                print(f"Simbolo '{simbolo}' no esta en el alfabeto")
                return False
            estado_actual = self.transiciones[estado_actual][simbolo]
            print(f"Con '{simbolo}' -> voy a {estado_actual}")

        if estado_actual in self.finales:
            print("Cadena aceptada")
            return True
        else:
            print("Cadena rechazada")
            return False

    def generar_cadenas_aceptadas(self, max_longitud=5, cantidad=5):
        print(f"\nGenerando hasta {cantidad} cadenas aceptadas (longitud <= {max_longitud}):")
        aceptadas = []
        for L in range(0, max_longitud + 1):  # Incluye cadena vacia
            for simbolos in product(self.alfabeto, repeat=L):
                cadena = ''.join(simbolos)
                estado = self.inicial
                valido = True
                for s in simbolos:
                    if s not in self.transiciones.get(estado, {}):
                        valido = False
                        break
                    estado = self.transiciones[estado][s]
                if valido and estado in self.finales:
                    aceptadas.append(cadena)
                    if len(aceptadas) == cantidad:
                        break
            if len(aceptadas) == cantidad:
                break
        if aceptadas:
            for c in aceptadas:
                print(f"'{c}'")
        else:
            print("No se encontraron cadenas aceptadas.")

    def dibujar_grafo(self, nombre="dfa_parcial"):
        dot = Digraph(comment='DFA del Parcial')
        dot.attr(rankdir='LR')

        # Flecha al estado inicial
        dot.node('start', shape='none', label='')
        dot.edge('start', self.inicial)

        # Estados
        for estado in self.estados:
            if estado in self.finales:
                dot.node(estado, shape='doublecircle')
            else:
                dot.node(estado, shape='circle')

        # Transiciones
        for estado_origen, trans in self.transiciones.items():
            for simbolo, estado_destino in trans.items():
                dot.edge(estado_origen, estado_destino, label=simbolo)

        dot.render(nombre, format='png', cleanup=True)
        print(f"\nGrafo guardado como '{nombre}.png'")

# --- Definicion del DFA segun el diagrama ---
estados = ['q0', 'q1']
alfabeto = ['0', '1']
inicial = 'q0'
finales = ['q0', 'q1']  # Ambos son estados finales (circulos dobles en el diagrama)

transiciones = {
    'q0': {'0': 'q0', '1': 'q1'},
    'q1': {'0': 'q0', '1': 'q1'}
}

# Crear el DFA
dfa = DFA(estados, alfabeto, inicial, finales, transiciones)

# Mostrar matriz de transicion
dfa.mostrar_matriz()

# Generar 5 cadenas aceptadas
dfa.generar_cadenas_aceptadas(cantidad=5)

# Dibujar el grafo
dfa.dibujar_grafo("dfa_parcial")

# Evaluacion interactiva
print("\n--- Evaluacion manual de cadenas ---")
while True:
    cadena = input("Ingrese una cadena (deje vacio para salir): ")
    if cadena == "":
        print("Programa terminado.")
        break
    dfa.evaluar(cadena)
    print("-" * 40)