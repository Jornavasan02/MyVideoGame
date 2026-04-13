class Entidad:
    def __init__(self, nombre, salud, ataque, defensa):
        self.nombre = nombre
        self.salud = salud
        self.ataque = ataque
        self.defensa = defensa

class Jugador(Entidad):
    def __init__(self, nombre, salud, ataque, defensa):
        super().__init__(nombre, salud, ataque, defensa)
        self.nivel = 1
        self.experiencia = 0

class Enemigo(Entidad):
    def __init__(self, nombre, salud, ataque, defensa):
        super().__init__(nombre, salud, ataque, defensa)

def iniciar_juego():
    jugador = Jugador("Heroe", 100, 15, 5)
    enemigo = Enemigo("Goblin", 30, 8, 2)

    jugando = True
    print(f"\n¡Comienza la aventura, {jugador.nombre}!")

    # Comienza el bucle de juego (Game loop)
    while jugando:
        print(f"\nTe encuentras con un {enemigo.nombre}.")
        accion = input("¿Que deseas hacer? (atacar/salir): ").lower()

        if accion == "atacar":
            print(f"¡Atacas al {enemigo.nombre}!")
            # Aqui se aplicara la logica de combate y experiencia
        elif accion == "salir":
            print("Saliendo del Juego...")
            jugando = False
        else:
            print("Accion no reconocida. Intenta de nuevo.")

if __name__ == "__main__":
    iniciar_juego()
