#include <iostream>
#include <cstdlib>
using namespace std;
class BatallaNaval {
private:
    int tablero[4][4];          
    string tableroVisible[4][4];  
    int barcosRestantes;
    int intentos;
public:
    BatallaNaval() {
        barcosRestantes = 3;
        intentos = 0;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                tablero[i][j] = 0;
                tableroVisible[i][j] = " ";
            }
        }
        
        int barcosColocados = 0;
        while (barcosColocados < 3) {
            int f = rand() % 4;
            int c = rand() % 4;
            
            if (tablero[f][c] == 0) {
                tablero[f][c] = 1;
                barcosColocados++;
            }
        }
    }
    void mostrarTablero(bool mostrarBarcos = false) {
        cout << "  0 1 2 3     " << endl;

        for (int i = 0; i < 4; i++) {
            cout << i << " "; 
            for (int j = 0; j < 4; j++) {
                if (tableroVisible[i][j] == " " && mostrarBarcos && tablero[i][j] == 1) {
                    cout << "B "; 
                    continue; 
                }

                cout << tableroVisible[i][j] << " ";
            }
            cout << endl; 
        }
        cout << "   " << endl;
    }
    bool disparar(int fila, int columna) {
        intentos++;
        
        if (tablero[fila][columna] == 1) {
            tableroVisible[fila][columna] = "H"; 
            tablero[fila][columna] = 0; 
            barcosRestantes--;
            return true;
        } else {
            tableroVisible[fila][columna] = "A"; 
            return false;
        }

    }
    bool juegoTerminado() {
        if (barcosRestantes == 0) {
            return true;  
        } else {
            return false; 
        }
    }

    int getIntentos() {
        return intentos;
    }

    void reiniciar() {
        barcosRestantes = 3;
        intentos = 0;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                tablero[i][j] = 0;
                tableroVisible[i][j] = " "; 
            }
        }

        int barcosColocados = 0;
        while (barcosColocados < 3) {
            int f = rand() % 4;
            int c = rand() % 4;
            if (tablero[f][c] == 0) {
                tablero[f][c] = 1;
                barcosColocados++;
            }
        }
    }
};
void actualizarPuntaje(int* ptrPuntaje, int puntos) {
    if (ptrPuntaje != nullptr) {
        *ptrPuntaje += puntos;
    }
}

int main(){
    BatallaNaval juego;
    int puntajeJugador = 0; 
    int* ptrPuntaje = &puntajeJugador;
    int opcion = 0;

    while (opcion != 3) {
        cout << "--- MENU BATALLA NAVAL ---"<<endl;
        cout << "1. Jugar"<<endl;
        cout << "2. Ver puntaje"<<endl;
        cout << "3. Salir"<<endl;
        cout << "Elija una opcion: ";
        cin >> opcion;
        if (opcion == 1) {
            juego.reiniciar();
            cout << "Comienza la batalla" << endl;
            while (!juego.juegoTerminado()) {
                juego.mostrarTablero(false); 
                int fila, columna;
                cout << "Introduce Fila (0-3): ";
                cin >> fila;
                cout << "Introduce Columna (0-3): ";
                cin >> columna;

                if (fila < 0 || fila > 3 || columna < 0 || columna > 3) {
                    cout << "Error: Posicion fuera de rango (0-3)"<< endl;
                    continue;
                }

                if (juego.disparar(fila, columna)) {
                    cout << "Se hundio"<< endl;
                    actualizarPuntaje(ptrPuntaje, 10);
                } else {
                    cout << "Agua "<< endl;
                    actualizarPuntaje(ptrPuntaje, -1);
                }
            }

            cout << "Ganaste en " << juego.getIntentos() << " intentos!"<<endl;
            juego.mostrarTablero(false);
        }
        else if (opcion == 2) {
            cout << "Puntaje actual: " << *ptrPuntaje << " puntos"<<endl;
        } else if (opcion == 3) {
            cout << "Juego terminado"<<endl;
        } else {
            cout << "Opcion no valida. Intente de nuevo."<<endl;
        }
    }

    return 0;
}






