#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include "floresta.h"

using namespace std;

void limpar_tela() {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}

int main() {
    srand(time(NULL));

    Floresta           f;
    f.arv_queimadas  = 0;
    f.turnos         = 0;
    f.max_turnos     = 20;

    if (!ler_arquivo("floresta.txt", f.atual)) {
        return 1;
    }

    f.arv_inicial = contar_arv(f.atual);

    while (true) {
        if (f.turnos >= f.max_turnos) break;

        limpar_tela();
        
        cout << "Jogo da floresta." << endl << endl;
        printar_floresta(f.atual);
        cout << endl << endl;

        f = simular_floresta(f);
        if (!f.mudou) break;        

        system("sleep 1");
    }
    
    apagar_fogo(f.atual);
    limpar_tela();
    printar_floresta(f.atual);
    
    f.arv_queimadas = f.arv_inicial - contar_arv(f.atual);
    
    cout << fixed << setprecision(2);
    cout << endl << "O jogo acabou em " << f.turnos << " turnos.";
    cout << endl << "Houve " << f.arv_queimadas << " arvores queimadas de " << f.arv_inicial << " arvores ";
    cout << "(" << f.arv_queimadas * 100 / f.arv_inicial << "%)." << endl;

    return 0;
}