#include <iostream>
#include <thread>
#include <string>
#include <chrono>

using namespace std;

//clase Proceso encapsula el comportamiento del proceso, 
//y cada instancia de esta clase puede ser ejecutada en un thread independiente.
class Hilo {
private:
    string mensaje;
    int demora;
    int veces;

public:
    //Constructor para inicializar los atributos del hilo
    Hilo(string m, int d, int v) : mensaje(m), demora(d), veces(v) {}

    //Método que contiene la lógica de los hilos
    void misaludo() {
        for (int i = 1; i <= veces; i++) {
            cout << mensaje + "\n";
            this_thread::sleep_for(chrono::milliseconds(demora));
        }
    }
};

int main() {
    //Crear instancias de objeto de la clase hilo
    Hilo hilo1("Soy A", 100, 10);
    Hilo hilo2("\t\tSoy B", 150, 15);
    Hilo hilo3("\t\t\tSoy C", 300, 5);

    //Crear threads para ejecutar cada hilo
    thread th_1(&Hilo::misaludo, &hilo1);
    thread th_2(&Hilo::misaludo, &hilo2);
    thread th_3(&Hilo::misaludo, &hilo3);

    //Esperar a que todos los threads terminen
    th_1.join();
    th_2.join();
    th_3.join();

    cout << "Fin \n";

    return 0;
}