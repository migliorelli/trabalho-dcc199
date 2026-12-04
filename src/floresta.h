#ifndef FLORESTA_H
#define FLORESTA_H

#include <string>

#define MAX_LINHAS  10
#define MAX_COLUNAS 10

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

int contar_arv(char floresta[MAX_LINHAS][MAX_COLUNAS]);

void apagar_fogo(char floresta[MAX_LINHAS][MAX_COLUNAS]);

Floresta simular_floresta(Floresta f);

void printar_floresta(char floresta[MAX_LINHAS][MAX_COLUNAS]);

void preenche_linha(char vetor[], char caractere);

bool ler_arquivo(std::string nome_arquivo, char matriz[MAX_LINHAS][MAX_COLUNAS]);

#endif