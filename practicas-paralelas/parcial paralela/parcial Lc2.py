class DFA:
    def __init__(self):
        # Conjunto de estados
        self.states = {"q0", "q1"}
        # Alfabeto (símbolos permitidos)
        self.alphabet = {"0", "1"}
        # Estado inicial
        self.start = "q0"
        # Estados de aceptación
        self.accepts = {"q1"}
        # Función de transición
        self.transitions = {
            ("q0", "0"): "q0",
            ("q0", "1"): "q1",
            ("q1", "0"): "q0",
            ("q1", "1"): "q1"
        }

    def evaluate(self, string):
        # Comienza desde el estado inicial
        state = self.start
        # Recorre la cadena símbolo por símbolo
        for symbol in string:
            state = self.transitions[(state, symbol)]
        # Devuelve True si termina en un estado de aceptación
        return state in self.accepts


# Crear autómata
dfa = DFA()

# Ejemplos de cadenas (5 casos)
tests = ["0", "1", "10", "101", "111"]

for t in tests:
    print(f"{t} -> {dfa.evaluate(t)}")
# Este autómata acepta cadenas que terminan en '1'
