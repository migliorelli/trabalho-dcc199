#include <iostream>
#include "floresta.h"

using namespace std;

 struct floresta {
        char atual[MAX_LINHAS][MAX_COLUNAS];
        char prox[MAX_LINHAS][MAX_COLUNAS];
    };
    
int main() {

   floresta f;
    

    if (!ler_arquivo("floresta.txt", f.atual)) {
        return 1;
    }

    int turnos = 0;
    while (true) {
        cout << "Jogo da floresta." << endl << endl;
        printar_floresta(f.atual);
        
        bool mudou = simular_floresta(f.atual, f.prox);
        turnos++;

        if (!mudou) break;        

        system("sleep 1");
        system("clear");
    }
    
    apagar_fogo(f.atual);
    
    system("clear");
    printar_floresta(f.atual);

    cout << endl << "O jogo acabou em " << turnos << " turnos.";

    return 0;
}