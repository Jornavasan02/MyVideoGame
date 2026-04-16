#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

// --- 1. ESTRUCTURA DEL PERSONAJE (Fusionada) ---
struct Personaje {
    string nombre = "Quiahuiztli";
    int nivel = 1;
    int hp_maximo = 100;
    int hp_actual = 100;
    int magia_maxima = 20;
    int magia = 20;
    int ataque_base = 25;
    int defensa = 20;
    int xp_actual = 0;
    int xp_para_subir = 100;
    int monedas_hacha = 0; // Tu antigua variable 'hachas' (dinero)

    // Inventario de Armas
    int hachas_cobre = 1;      // Empiezas con 1
    int espadas_obsidiana = 0;
    int arcos_cazador = 0;
    int arma_equipada = 1;     // 1 = Hacha, 2 = Espada, 3 = Arco
};

// --- 2. FUNCIONES DEL SISTEMA Y GUARDADO ---
int calcularDanio(int poder_ataque, int poder_defensa) {
    int danio_final = poder_ataque - (poder_defensa / 4);
    if (danio_final < 1) { danio_final = 1; }
    return danio_final;
}

void mostrarHUD(Personaje &p, string nombreE, int hpE) {
    cout << "\n--- ESTADO DEL COMBATE ---" << endl;
    cout << p.nombre << " [HP: " << p.hp_actual << "/" << p.hp_maximo << " | Magia: " << p.magia << "]" << endl;
    cout << nombreE << " [HP: " << hpE << "]" << endl;
    cout << "-------------------------------" << endl;
}

void guardarPartida(Personaje &p) {
   ofstream archivo("partida.txt");
   if (archivo.is_open()) {
       // Se guarda toda la estructura junta
       archivo << p.nivel << " " << p.hp_actual << " " << p.hp_maximo << " "
               << p.ataque_base << " " << p.defensa << " " << p.magia << " "
               << p.magia_maxima << " " << p.xp_actual << " " << p.xp_para_subir << " "
               << p.monedas_hacha << " " << p.hachas_cobre << " " << p.espadas_obsidiana << " "
               << p.arcos_cazador << " " << p.arma_equipada;
       archivo.close();
       cout << "\n[SISTEMA] Progreso guardado automaticamente." << endl;
   }
}

void cargarPartida(Personaje &p) {
    ifstream archivo("partida.txt");
    if (archivo.is_open()) {
        archivo >> p.nivel >> p.hp_actual >> p.hp_maximo >> p.ataque_base >> p.defensa
                >> p.magia >> p.magia_maxima >> p.xp_actual >> p.xp_para_subir
                >> p.monedas_hacha >> p.hachas_cobre >> p.espadas_obsidiana
                >> p.arcos_cazador >> p.arma_equipada;
        archivo.close();
        cout << "\n[SISTEMA] ¡Partida Cargada! Bienvenido de nuevo, Guerrero." << endl;
    } else {
        cout << "\n[SISTEMA] No se encontro partida previa. Iniciando nueva aventura." << endl;
    }
}

// --- 3. FUNCIONES DE COMBATE (Conectadas a la Vida del Enemigo) ---
void ataqueRapido(Personaje &p, string enemigo, int &hpE) {
    cout << "\n⚔️ ¡" << p.nombre << " se lanza con un Ataque Rapido!" << endl;
    int dano_arma = p.ataque_base;

    if (p.arma_equipada == 1) { dano_arma += 5; cout << "Usando: Hacha de Cobre." << endl; }
    else if (p.arma_equipada == 2) { dano_arma += 15; cout << "Usando: Espada de Obsidiana." << endl; }
    else if (p.arma_equipada == 3) { dano_arma += 10; cout << "Usando: Arco de Cazador." << endl; }

    int dano_final = calcularDanio(dano_arma, 5); // Suponemos que el enemigo tiene 5 de defensa base
    hpE -= dano_final;
    cout << "-> Infliges " << dano_final << " puntos de dano a " << enemigo << ".\n";
}

void ataqueFuerte(Personaje &p, string enemigo, int &hpE) {
    cout << "\n💥 ¡" << p.nombre << " concentra su energia en un Ataque Fuerte!" << endl;
    int dano_arma = p.ataque_base * 2;
    int dano_final = calcularDanio(dano_arma, 5);
    hpE -= dano_final;
    cout << "-> ¡Golpe critico! Infliges " << dano_final << " puntos de dano a " << enemigo << ".\n";
}


// --- 4. PROGRAMA PRINCIPAL ---
int main() {
    Personaje jugador;
    srand(time(0));
    bool en_campamento = true;

    // Cargamos todo en la estructura 'jugador'
    cargarPartida(jugador);

    cout << "=============================" << endl;
    cout << "   EL DESPERTAR DEL GUERRERO " << endl;
    cout << "=============================" << endl;

    while (en_campamento && jugador.hp_actual > 0) {
        cout << "\n=============================" << endl;
        cout << "      CAMPAMENTO SEGURO      " << endl;
        cout << "      NIVEL ACTUAL: " << jugador.nivel << endl;
        cout << "=============================" << endl;
        cout << jugador.nombre << " | HP: " << jugador.hp_actual << "/" << jugador.hp_maximo << endl;
        cout << "Magia: " << jugador.magia << "/" << jugador.magia_maxima << " | Monedas Hacha: " << jugador.monedas_hacha << endl;

        // Mostrar qué arma traemos puesta
        cout << "Arma Equipada: ";
        if (jugador.arma_equipada == 1) cout << "Hacha de Cobre" << endl;
        else if (jugador.arma_equipada == 2) cout << "Espada de Obsidiana" << endl;
        else cout << "Arco de Cazador" << endl;

        cout << "\n1. Explorar la selva" << endl;
        cout << "2. Descansar en la fogata" << endl;
        cout << "3. Visitar al Mercader POCHTECATL" << endl;
        cout << "4. Inventario (Equipar Armas)" << endl;
        cout << "5. Retirarse (Salir)" << endl;
        cout << "Que deseas hacer?: ";

        int opcion_campamento;
        cin >> opcion_campamento;

        if (opcion_campamento == 1) {
            int dado = rand() % 3 + 1;
            string enemigo_nombre;
            int enemigo_hp, enemigo_ataque, xp_recompensa, hachas_recompensa;

            if (dado == 1) { enemigo_nombre = "Jaguar Salvaje"; enemigo_hp = 50; enemigo_ataque = 12; xp_recompensa = 60; hachas_recompensa = 20; }
            else if (dado == 2) { enemigo_nombre = "Serpiente Venenosa"; enemigo_hp = 30; enemigo_ataque = 18; xp_recompensa = 50; hachas_recompensa = 15; }
            else { enemigo_nombre = "Guerrero Esqueleto"; enemigo_hp = 90; enemigo_ataque = 8; xp_recompensa = 120; hachas_recompensa = 50; }

            cout << "\n¡Un " << enemigo_nombre << " aparece!" << endl;

            // --- CICLO DE COMBATE NUEVO ---
            while (jugador.hp_actual > 0 && enemigo_hp > 0) {
                mostrarHUD(jugador, enemigo_nombre, enemigo_hp);
                cout << "1. Ataque Rapido | 2. Ataque Fuerte | 3. Bloquear | 4. Magia Curativa: ";
                int accion; cin >> accion;

                bool esta_bloqueando = false;

                if (accion == 1) { ataqueRapido(jugador, enemigo_nombre, enemigo_hp); }
                else if (accion == 2) { ataqueFuerte(jugador, enemigo_nombre, enemigo_hp); }
                else if (accion == 3) {
                    cout << "\n🛡️ ¡Levantas la guardia! Tu defensa aumenta este turno." << endl;
                    esta_bloqueando = true;
                }
                else if (accion == 4 && jugador.magia >= 10) {
                    jugador.hp_actual += 30;
                    if (jugador.hp_actual > jugador.hp_maximo) jugador.hp_actual = jugador.hp_maximo;
                    jugador.magia -= 10;
                    cout << "\n✨ Usas magia y te curas 30 HP." << endl;
                } else if (accion == 4) {
                    cout << "\n❌ No tienes magia suficiente." << endl;
                }

                // Turno del enemigo
                if (enemigo_hp > 0) {
                    int defensa_temporal = jugador.defensa;
                    if (esta_bloqueando) defensa_temporal += 20; // Si elegiste bloquear, el golpe duele menos

                    int dano_recibido = calcularDanio(enemigo_ataque, defensa_temporal);
                    jugador.hp_actual -= dano_recibido;
                    cout << "💥 " << enemigo_nombre << " te ataca y te hace " << dano_recibido << " de dano." << endl;
                }
            } // Fin del combate

            if (jugador.hp_actual > 0) {
                cout << "\n¡Victoria! Ganas " << xp_recompensa << " XP y " << hachas_recompensa << " Monedas." << endl;
                jugador.xp_actual += xp_recompensa;
                jugador.monedas_hacha += hachas_recompensa;

                if (jugador.xp_actual >= jugador.xp_para_subir) {
                    jugador.nivel++;
                    jugador.xp_actual -= jugador.xp_para_subir;
                    jugador.hp_maximo += 20;
                    jugador.ataque_base += 5;
                    jugador.xp_para_subir += 50;
                    cout << "¡SUBISTE AL NIVEL " << jugador.nivel << "!" << endl;
                }
            }
        }
        else if (opcion_campamento == 2) {
            jugador.hp_actual = jugador.hp_maximo;
            jugador.magia = jugador.magia_maxima;
            cout << "\nHas descansado. Vida y Magia al maximo." << endl;
        }
        else if (opcion_campamento == 3) {
            bool en_tienda = true;
            while (en_tienda) {
                cout << "\n--- POCHTECATL (Comerciante) ---" << endl;
                cout << "Monedas: " << jugador.monedas_hacha << endl;
                cout << "1. Mejorar Filo (+10 Atq) - 100 Monedas\n2. Mejorar Jade (+5 Def) - 100 Monedas\n";
                cout << "3. Comprar Espada de Obsidiana - 200 Monedas\n4. Volver: ";
                int op_t; cin >> op_t;

                if (op_t == 1 && jugador.monedas_hacha >= 100) { jugador.monedas_hacha -= 100; jugador.ataque_base += 10; cout << "Ataque sube a " << jugador.ataque_base << endl; }
                else if (op_t == 2 && jugador.monedas_hacha >= 100) { jugador.monedas_hacha -= 100; jugador.defensa += 5; cout << "Defensa sube a " << jugador.defensa << endl; }
                else if (op_t == 3 && jugador.monedas_hacha >= 200) {
                    jugador.monedas_hacha -= 200;
                    jugador.espadas_obsidiana++;
                    cout << "¡Has comprado una Espada de Obsidiana! Ve al inventario para equiparla." << endl;
                }
                else if (op_t == 4) { en_tienda = false; }
                else { cout << "No tienes suficientes monedas o la opcion es invalida." << endl; }
            }
        }
        else if (opcion_campamento == 4) {
            cout << "\n--- INVENTARIO DE ARMAS ---" << endl;
            if (jugador.hachas_cobre > 0) cout << "1. Equipar Hacha de Cobre" << endl;
            if (jugador.espadas_obsidiana > 0) cout << "2. Equipar Espada de Obsidiana" << endl;
            if (jugador.arcos_cazador > 0) cout << "3. Equipar Arco de Cazador" << endl;
            cout << "Elige tu arma: ";
            int op_arma; cin >> op_arma;

            if (op_arma == 1 && jugador.hachas_cobre > 0) { jugador.arma_equipada = 1; cout << "¡Hacha equipada!" << endl; }
            else if (op_arma == 2 && jugador.espadas_obsidiana > 0) { jugador.arma_equipada = 2; cout << "¡Espada equipada!" << endl; }
            else if (op_arma == 3 && jugador.arcos_cazador > 0) { jugador.arma_equipada = 3; cout << "¡Arco equipado!" << endl; }
            else { cout << "No posees esa arma aun." << endl; }
        }
        else if (opcion_campamento == 5) {
            en_campamento = false;
        }

        // --- EL GUARDADO SUCEDE AQUÍ ---
        if (jugador.hp_actual > 0) {
            guardarPartida(jugador);
        }
    }

    if (jugador.hp_actual <= 0) {
        cout << "\nHas muerto. Tu partida se perdera..." << endl;
        remove("partida.txt");
    }

    cout << "\nGracias por jugar. ¡Hasta la proxima!" << endl;
    return 0;
}