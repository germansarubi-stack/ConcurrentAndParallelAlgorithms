#include <iostream>
#include <thread>
#include <string>
#include <chrono>
//Agregamos la bibloteca de random
#include <random>

using namespace std;

void misaludo(string m, int demora, int veces) {
    for (int i = 1; i <= veces; i++) {
        cout << m + "\n";
        this_thread::sleep_for(chrono::milliseconds(demora));
    }
}

int main() {
    const int numProcesos = 15;
    thread P[numProcesos];

    // Generador de números aleatorios
    random_device rd; 

    //Nombre del generador
    mt19937 gen(rd()); 

    //Rango de demora en milisegundos que esperara el hilo
    uniform_int_distribution<> demoraAleatoria(100, 300); 

    //Rango de veces que se imprimira por pantalla el hilo
    uniform_int_distribution<> vecesAleatoria(1, 10); 

    for (int i = 0; i < numProcesos; i++) {
        int demora = demoraAleatoria(gen);
        int veces = vecesAleatoria(gen);
        P[i] = thread(&misaludo, "Soy el proceso " + to_string(i + 1), demora, veces);
    }

    for (int i = 0; i < numProcesos; i++) {
        P[i].join();
    }

    cout << "Fin \n";
    return 0;
}