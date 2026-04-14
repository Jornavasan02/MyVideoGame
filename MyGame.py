class Entidad:
    def __init__(self, nombre, salud, ataque, defensa):
        self.nombre = nombre
        self.hp = salud
        self.ataque = ataque
        self.defensa = defensa

class Jugador(Entidad):
    def __init__(self, nombre, salud, ataque, defensa):
        # La superclase Entidad se encarga de guardar estos 4 datos
        super().__init__(nombre, salud, ataque, defensa)

        # Solo agregamos lo que es exclusivo del Jugador
        self.nivel = 1
        self.experiencia = 0
        self.exp_para_subir = 100 # Necesita 100 puntos para llegar a Nivel 2

class Enemigo(Entidad):
    # Agregamos recompensa_xp a los requisitos que pide la clase
    def __init__(self, nombre, salud, ataque, defensa, recompensa_xp):
        super().__init__(nombre, salud, ataque, defensa)

        # Solo agregamos lo exclusivo del Enemigo
        self.recompensa_xp = recompensa_xp

# --- EL CICLO PRINCIPAL (GAME LOOP) ---
def iniciar_combate():
    heroe = Jugador("Héroe", 100, 25, 10)
    # Al crear al Jaguar, ahora le pasamos los 5 datos (el último es la XP que da al morir, ej. 50)
    monstruo = Enemigo("Jaguar", 50, 15, 5, 50)

    jugando = True

    print(f"¡Un {monstruo.nombre} bloquea tu camino!")

    # El bucle se mantiene vivo mientras ambos tengan HP y el jugador no huya
    while jugando and heroe.hp > 0 and monstruo.hp > 0:

        # 1. Mostrar estado (Render)
        print("\n" + "="*40)
        #Mostramos los datos del heroe (Nivel y XP)
        print(f" {heroe.nombre}[Nivel {heroe.nivel}]")
        print(f" HP: {heroe.hp} | XP: {heroe.experiencia}/{heroe.exp_para_subir}")
        print("_" * 40)
        #Mostramos los datos del monstruo
        print(f" Enemigo: {monstruo.nombre} | HP: {monstruo.hp}")
        print("="*40)

        print("1. Atacar")
        print("2. Curarse")
        print("3. Huir")


        # 2. Leer decisión (Input)
        accion = input("¿Qué deseas hacer? (1/2/3): ")

        # 3. Actualizar estado (Update)
        if accion == "1":
            print(f"\n¡Atacas al {monstruo.nombre} con tu espada!")
            monstruo.hp -= 15  # Daño fijo por ahora

            # Si el monstruo sobrevive, contraataca
            if monstruo.hp > 0:
                print(f"El {monstruo.nombre} te golpea de vuelta.")
                heroe.hp -= 10

        elif accion == "2":
            print("\nTe tomas una poción y recuperas 20 HP.")
            heroe.hp += 20
            # El enemigo aprovecha tu turno de curación para atacar
            print(f"El {monstruo.nombre} ataca mientras te curas.")
            heroe.hp -= 10

        elif accion == "3":
            print("\nDecides huir para luchar otro día...")
            jugando = False # Esto rompe el ciclo

        else:
            print("\nAcción no válida. Pierdes tu turno por dudar.")

    # --- FIN DEL CICLO ---
    print("\n--- FIN DEL COMBATE ---")

    # Evaluamos qué pasó después de que el ciclo terminó
    if heroe.hp <= 0:
        print("Has sido derrotado. Fin del juego.")

    elif monstruo.hp <= 0:
        # Aquí va toda la lógica de victoria y experiencia
        print(f"¡Has derrotado al {monstruo.nombre}!")
        print(f"¡Obtienes {monstruo.recompensa_xp} puntos de experiencia!")
        heroe.experiencia += monstruo.recompensa_xp

        # Revisamos si sube de nivel con los puntos recién ganados
        if heroe.experiencia >= heroe.exp_para_subir:
            heroe.nivel += 1
            print(f"\n¡SÚPER! ¡Has alcanzado el Nivel {heroe.nivel}!")

            # Aquí le damos su premio
            heroe.hp += 20
            heroe.ataque += 5

            # Y le ponemos una meta más alta para el siguiente nivel
            heroe.exp_para_subir += 50

# --- TUS CLASES (Entidad, Jugador, Enemigo) VAN AQUÍ ARRIBA ---
# (No las copies de nuevo, deja las que ya tienes)

# 1. EL CICLO DE COMBATE (Ahora recibe al héroe como invitado)
def iniciar_combate(heroe):
    # ¡Ojo! Ya no creamos al héroe aquí. Ahora lo recibimos como parámetro.
    monstruo = Enemigo("Jaguar", 50, 15, 5, 50)
    jugando_combate = True

    print(f"\n¡Un {monstruo.nombre} bloquea tu camino!")

    while jugando_combate and heroe.hp > 0 and monstruo.hp > 0:
        # Render del HUD
        print("\n" + "="*40)
        print(f" {heroe.nombre} [Nivel {heroe.nivel}]")
        print(f" HP: {heroe.hp} | XP: {heroe.experiencia}/{heroe.exp_para_subir}")
        print("-" * 40)
        print(f" Enemigo: {monstruo.nombre} | HP: {monstruo.hp}")
        print("="*40)
        print("1. Atacar\n2. Curarse\n3. Huir")

        accion = input("¿Qué deseas hacer? (1/2/3): ")

        if accion == "1":
            print(f"\n¡Atacas al {monstruo.nombre} con tu espada!")
            monstruo.hp -= 15
            if monstruo.hp > 0:
                print(f"El {monstruo.nombre} te golpea de vuelta.")
                heroe.hp -= 10

        elif accion == "2":
            print("\nTe tomas una poción y recuperas 20 HP.")
            heroe.hp += 20
            print(f"El {monstruo.nombre} ataca mientras te curas.")
            heroe.hp -= 10

        elif accion == "3":
            print("\nDecides huir para luchar otro día...")
            jugando_combate = False

        else:
            print("\nAcción no válida. Pierdes tu turno.")

    # Fin del combate
    print("\n--- FIN DEL COMBATE ---")
    if heroe.hp <= 0:
        print("Has sido derrotado en batalla...")
    elif monstruo.hp <= 0:
        print(f"¡Has derrotado al {monstruo.nombre}!")
        print(f"¡Obtienes {monstruo.recompensa_xp} puntos de experiencia!")
        heroe.experiencia += monstruo.recompensa_xp

        if heroe.experiencia >= heroe.exp_para_subir:
            heroe.nivel += 1
            print(f"\n¡SÚPER! ¡Has alcanzado el Nivel {heroe.nivel}!")
            # Subimos sus stats (El premio)
            heroe.hp += 20
            heroe.ataque += 5
            heroe.exp_para_subir += 50


# 2. EL CICLO DEL MUNDO (El nuevo motor principal)
def arrancar_juego():
    # El héroe nace UNA SOLA VEZ cuando abres el programa
    heroe = Jugador("Héroe", 100, 25, 10)
    jugando_mundo = True

    print("\n¡Bienvenido a MiVideoGame!")

    while jugando_mundo:
        print("\n" + "*"*40)
        print(f" CAMPAMENTO SEGURO")
        print(f" {heroe.nombre} - Nivel {heroe.nivel} | HP: {heroe.hp}")
        print("*"*40)
        print("1. Salir a explorar (Iniciar Combate)")
        print("2. Descansar junto a la fogata (Recuperar HP)")
        print("3. Salir del juego")

        opcion = input("Elige tu destino (1/2/3): ")

        if opcion == "1":
            # Le pasamos nuestro héroe a la función de combate
            iniciar_combate(heroe)

            # Si el héroe muere en combate, rompemos el ciclo del mundo para terminar el juego
            if heroe.hp <= 0:
                print("\nGAME OVER.")
                jugando_mundo = False

        elif opcion == "2":
            print("\nDuermes plácidamente. Tus heridas se han curado.")
            # Un pequeño truco para curarlo al tope dependiendo de su nivel
            heroe.hp = 100 + (heroe.nivel * 20)

        elif opcion == "3":
            print("\nCerrando el juego... ¡Hasta la próxima aventura!")
            jugando_mundo = False

        else:
            print("\nOpción no válida en el campamento.")

# Ejecutamos el motor principal
arrancar_juego()
