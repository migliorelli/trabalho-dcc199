#include <iostream>
#include <fstream>
// #include <random>

#define MAX_LINHAS  10
#define MAX_COLUNAS 10

using namespace std;

struct Floresta {
    char atual[MAX_LINHAS][MAX_COLUNAS];
    char prox[MAX_LINHAS][MAX_COLUNAS];
    int arv_atual;
    int arv_inicial;
    int arv_queimadas;
    int max_turnos;
    int turnos;
    bool mudou;
};

void copiar_floresta(
    char origem[MAX_LINHAS][MAX_COLUNAS], 
    char alvo[MAX_LINHAS][MAX_COLUNAS]
) {
    for (int lin = 0; lin < MAX_LINHAS; lin++) {    
        for (int col = 0; col < MAX_COLUNAS; col++) {
            alvo[lin][col] = origem[lin][col];
        }
    } 
}


int contar_arv(char floresta[MAX_LINHAS][MAX_COLUNAS]) {
    int num = 0;

    for (int lin = 0; lin < MAX_LINHAS; lin++) 
        for (int col = 0; col < MAX_COLUNAS; col++)
            if (floresta[lin][col] == 'T')
                num++;

    return num;
}


bool verif_pos(char floresta[MAX_LINHAS][MAX_COLUNAS], int lin, int col) {
    return lin >= 0 && lin < MAX_LINHAS &&
           col >= 0 && col < MAX_COLUNAS &&
           floresta[lin][col] == 'T';
}

void apagar_fogo(char floresta[MAX_LINHAS][MAX_COLUNAS]) {
    for (int lin = 0; lin < MAX_LINHAS; lin++) {
        for (int col = 0; col < MAX_COLUNAS; col++) {
            if (floresta[lin][col] == 'F') {
                floresta[lin][col] = '.';
            }
        }
    }
}

Floresta simular_floresta(Floresta f) {
    copiar_floresta(f.atual, f.prox);

    f.mudou = false;

    for (int lin = 0; lin < MAX_LINHAS; lin++) {    
        for (int col = 0; col < MAX_COLUNAS; col++) {
            // se não for fogo, ir pro proximo
            if (f.atual[lin][col] != 'F') continue;

            /*
            (i,  j) = item atual (o do meio)

            (i-1, j-1)  (i-1, j) (i-1, j+1)
            (i  , j-1)  (i,   j) (i  , j+1)
            (i+1, j-1)  (i+1, j) (i+1, j+1)

            o for verifica cada posicao da tabela acima, 
            menos a do meio (o proprio fogo)
            */

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) continue; // não checar o proprio fogo

                    if (verif_pos(f.atual, lin + i, col + j)) {
                        if (rand() % 100 < 50) { // 50% de chance de queimar
                            f.prox[lin + i][col + j] = 'F'; // queima a árvore
                            f.mudou = true;
                        }
                    }
                }
            }

            f.prox[lin][col] = '.'; // substitui o fogo por terreno
        }
    }

    if (f.mudou) f.turnos++;
    copiar_floresta(f.prox, f.atual);
    
    return f;
}

void printar_floresta(char floresta[MAX_LINHAS][MAX_COLUNAS]) {
    for (int lin = 0; lin < MAX_LINHAS; lin++) {    
        for (int col = 0; col < MAX_COLUNAS; col++) {
            cout << floresta[lin][col] << " ";
        }
        cout << endl;
    }
}

void preenche_linha(char vetor[], char caractere) {
    for (int i = 0; i < MAX_COLUNAS; i++) {
        vetor[i] = caractere;
    }
}

bool ler_arquivo(string nome_arquivo, char matriz[MAX_LINHAS][MAX_COLUNAS]) {
    ifstream arquivo(nome_arquivo);

    if (!arquivo.is_open()) {
        cout << "Nao foi possível abrir o arquivo \""
             << nome_arquivo << "\"." << endl;
        return false;
    }

    string linha;
    int num_linhas = 0;

    while (getline(arquivo, linha)) {

        if (num_linhas >= MAX_LINHAS) {
            cout << "Maximo de linhas excedido. Maximo: "
                 << MAX_LINHAS << endl;
            return false;
        }

        int col = 0;

        // percorre a linha ignorando espaços e tabulações
        for (int i = 0; i < (int)linha.size(); i++) {
            char c = linha[i];

            if (isspace(c)) continue;

            // só aceita os caracteres usados na floresta
            if (c != 'T' && c != 'F' && c != '.' && c != 'A') {
                cout << "caractere invalido encontrado: "
                     << c << endl;
                return false;
            }

            if (col >= MAX_COLUNAS) {
                cout << "Maximo de colunas excedido. Maximo: "
                     << MAX_COLUNAS << endl;
                return false;
            }

            matriz[num_linhas][col] = c;
            col++;
        }

        // ignora linhas vazias
        if (col == 0) continue;

        // completa o restante da linha com terreno vazio
        for (int i = col; i < MAX_COLUNAS; i++) {
            matriz[num_linhas][i] = '.';
        }

        num_linhas++;
    }

    // verifica se o arquivo tem algum dado
    if (num_linhas == 0) {
        cout << "O arquivo está vazio ou não possui dados validos."
             << endl;
        return false;
    }

    // completa as linhas que sobraram
    for (int i = num_linhas; i < MAX_LINHAS; i++) {
        preenche_linha(matriz[i], '.');
    }

    return true;
}
