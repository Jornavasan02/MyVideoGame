#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

// --- FUNCIONES ---
int calcularDanio(int poder_ataque, int poder_defensa) {
    int danio_final = poder_ataque - (poder_defensa / 4);
    if (danio_final < 1) { danio_final = 1; }
    return danio_final;
}

void mostrarHUD(string nombreH, int hpH, int magiaH, string nombreE, int hpE) {
    cout << "\n--- ESTADO DEL COMBATE ---" << endl;
    cout << nombreH << " [HP: " << hpH << " | Magia: " << magiaH << "]" << endl;
    cout << nombreE << " [HP: " << hpE << "]" << endl;
    cout << "-------------------------------" << endl;
}

void guardarPartida(int nv, int hp, int hpm, int atq, int def, int mag, int magm, int xp, int xps, int hachas) {
   ofstream archivo("partida.txt");
   if (archivo.is_open()) {
       archivo << nv << " " << hp << " " << hpm << " " << atq << " " << def << " "
               << mag << " " << magm << " " << xp << " " << xps << " " << hachas;
       archivo.close();
       cout << "\n[SISTEMA] Progreso guardado automaticamente." << endl;
   }
}

void cargarPartida(int &nv, int &hp, int &hpm, int &atq, int &def, int &mag, int &magm, int &xp, int &xps, int &hachas) {
    ifstream archivo("partida.txt");
    if (archivo.is_open()) {
        archivo >> nv >> hp >> hpm >> atq >> def >> mag >> magm >> xp >> xps >> hachas;
        archivo.close();
        cout << "\n[SISTEMA] ¡Partida Cargada! Bienvenido de nuevo, Guerrero." << endl;
    } else {
        cout << "\n[SISTEMA] No se encontro partida previa. Iniciando nueva aventura." << endl;
    }
}

// --- PROGRAMA PRINCIPAL ---
int main() {
    // Variables iniciales (valores por defecto)
    string nombre = "Quiahuiztli";
    string arma = "Macuahuitl";
    int hp = 100, hp_maximo = 100, ataque = 25, defensa = 20;
    int magia = 20, magia_maxima = 20, nivel = 1, xp_actual = 0, xp_para_subir = 100, hachas = 0;

    srand(time(0));
    bool en_campamento = true;

    // --- ¡PASO CLAVE!: CARGAR AL INICIAR ---
    cargarPartida(nivel, hp, hp_maximo, ataque, defensa, magia, magia_maxima, xp_actual, xp_para_subir, hachas);

    cout << "=============================" << endl;
    cout << "   EL DESPERTAR DEL GUERRERO " << endl;
    cout << "=============================" << endl;

    while (en_campamento && hp > 0) {
        // Mostramos el NIVEL claramente en la terminal
        cout << "\n=============================" << endl;
        cout << "      CAMPAMENTO SEGURO      " << endl;
        cout << "      NIVEL ACTUAL: " << nivel << endl; // <--- Pedido concedido
        cout << "=============================" << endl;
        cout << nombre << " | HP: " << hp << "/" << hp_maximo << endl;
        cout << "Magia: " << magia << "/" << magia_maxima << " | Hachas: " << hachas << endl;
        cout << "1. Explorar la selva" << endl;
        cout << "2. Descansar en la fogata" << endl;
        cout << "3. Retirarse (Salir)" << endl;
        cout << "4. Visitar al Mercader POCHTECATL" << endl;
        cout << "Que deseas hacer?: ";

        int opcion_campamento;
        cin >> opcion_campamento;

        if (opcion_campamento == 1) {
            // --- Lógica de Combate ---
            int dado = rand() % 3 + 1;
            string enemigo_nombre;
            int enemigo_hp, enemigo_ataque, xp_recompensa, hachas_recompensa;

            if (dado == 1) { enemigo_nombre = "Jaguar Salvaje"; enemigo_hp = 50; enemigo_ataque = 12; xp_recompensa = 60; hachas_recompensa = 20; }
            else if (dado == 2) { enemigo_nombre = "Serpiente Venenosa"; enemigo_hp = 30; enemigo_ataque = 18; xp_recompensa = 50; hachas_recompensa = 15; }
            else { enemigo_nombre = "Guerrero Esqueleto"; enemigo_hp = 90; enemigo_ataque = 8; xp_recompensa = 120; hachas_recompensa = 50; }

            cout << "\n¡Un " << enemigo_nombre << " aparece!" << endl;

            while (hp > 0 && enemigo_hp > 0) {
                mostrarHUD(nombre, hp, magia, enemigo_nombre, enemigo_hp);
                cout << "1. Ataque | 2. Magia | 3. Pocion: ";
                int accion; cin >> accion;

                if (accion == 1) { enemigo_hp -= calcularDanio(ataque, 5); }
                else if (accion == 2 && magia >= 10) { enemigo_hp -= 35; magia -= 10; }
                else if (accion == 3 && hp < hp_maximo) { hp += 30; if (hp > hp_maximo) hp = hp_maximo; }

                if (enemigo_hp > 0) { hp -= calcularDanio(enemigo_ataque, defensa); }
            }

            if (hp > 0) {
                cout << "\n¡Victoria! Ganas " << xp_recompensa << " XP y " << hachas_recompensa << " hachas." << endl;
                xp_actual += xp_recompensa; hachas += hachas_recompensa;
                if (xp_actual >= xp_para_subir) {
                    nivel++; xp_actual -= xp_para_subir; hp_maximo += 20; ataque += 5; xp_para_subir += 50;
                    cout << "¡SUBISTE AL NIVEL " << nivel << "!" << endl;
                }
            }
        }
        else if (opcion_campamento == 2) {
            hp = hp_maximo; magia = magia_maxima;
            cout << "\nHas descansado. Vida y Magia al maximo." << endl;
        }
        else if (opcion_campamento == 3) {
            en_campamento = false;
        }
        else if (opcion_campamento == 4) {
            bool en_tienda = true;
            while (en_tienda) {
                cout << "\n--- POCHTECATL (Comerciante) ---" << endl;
                cout << "Hachas: " << hachas << " | 1. Filo (+10 Atq) - 100 | 2. Jade (+5 Def) - 100 | 3. Volver: ";
                int op_t; cin >> op_t;
                if (op_t == 1 && hachas >= 100) { hachas -= 100; ataque += 10; cout << "Ataque sube a " << ataque << endl; }
                else if (op_t == 2 && hachas >= 100) { hachas -= 100; defensa += 5; cout << "Defensa sube a " << defensa << endl; }
                else { en_tienda = false; }
            }
        }

        // --- EL TRUCO: GUARDADO AUTOMÁTICO AL FINAL DEL CICLO ---
        if (hp > 0) {
            guardarPartida(nivel, hp, hp_maximo, ataque, defensa, magia, magia_maxima, xp_actual, xp_para_subir, hachas);
        }
    }

    if (hp <= 0) {
        cout << "\nHas muerto. Tu partida se perdera..." << endl;
        remove("partida.txt"); // Opcional: Borrar archivo al morir (Hardcore)
    }

    cout << "\nGracias por jugar. ¡Hasta la proxima!" << endl;
    return 0;
}