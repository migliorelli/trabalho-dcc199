TEMA: 8 - INCÊNDIO NA FLORESTA

INTEGRANTES:
202676011  - MATHEUS SILVA PEREIRA
202676012  - MIGUEL MIGLIORELLI BRINGHENTI
202665521B - MAURICE ROUSSEAU BUSENI


==================================================
1. INSTRUÇÕES DE COMPILAÇÃO E EXECUÇÃO
==================================================

REQUISITOS:
- Compilador C++
- Arquivo floresta.txt no diretório do arquivo binário.

COMPILAÇÃO (LINUX):

g++ src/*.cpp -o floresta

EXECUÇÃO (LINUX):

./floresta

COMPILAÇÃO (WINDOWS):

g++ src/*.cpp -o floresta.exe

EXECUÇÃO (WINDOWS):

.\floresta.exe

IMPORTANTE:
O arquivo "floresta.txt" precisa estar no mesmo 
diretório do arquivo binário floresta/floresta.exe


==================================================
2. FUNCIONALIDADES IMPLEMENTADAS
==================================================

- Leitura da configuração inicial da floresta através do arquivo floresta.txt.
- Representação da floresta por meio de uma matriz de caracteres de até 10 linhas por 10 colunas.
- Identificação dos seguintes elementos:
  T - Árvore
  F - Fogo
  . - Terreno vazio
  A - Área protegida por água.
- Propagação do fogo considerando as oito posições vizinhas de cada célula, incluindo diagonais.
- Utilização de duas matrizes, uma para a floresta atual e outra para a próxima geração, 
    garantindo que as alterações de uma rodada não interfiram nos cálculos da mesma rodada.
- Probabilidade de 75% de propagação do fogo para cada árvore vizinha.
- Transformação das árvores em chamas em terreno vazio na rodada seguinte.
- Impedimento da propagação do fogo através de áreas protegidas por água.
- Exibição da floresta atualizada a cada rodada.
- Limite máximo de 20 rodadas por simulação.
- Encerramento antecipado quando não houver mais propagação do fogo.
- Apresentação da quantidade de árvores queimadas e do percentual 
    de árvores perdidas em relação à quantidade inicial.

A execução utiliza sorteio aleatório para determinar a propagação do fogo.


==================================================
3. ORGANIZAÇÃO DO CÓDIGO
==================================================

main.cpp:
    Responsável pela inicialização da simulação, configuração dos parâmetros, 
    execução das rodadas e apresentação dos resultados finais.

floresta.h:
    Contém a definição da estrutura Floresta e 
    as declarações das funções utilizadas no projeto.

floresta.cpp:
    Contém as funções responsáveis pela manipulação da matriz,
    leitura do arquivo, contagem de árvores, propagação do fogo e exibição da floresta.
        

==================================================
4. FORMATO DO ARQUIVO DE ENTRADA
==================================================

O arquivo floresta.txt deve conter a representação inicial da floresta.

Cada caractere representa uma posição da matriz:

T - Árvore
F - Fogo
. - Terreno vazio
A - Área protegida por água

Cada linha do arquivo representa uma linha da matriz.

O programa suporta até 10 linhas e 10 colunas. 
Linhas menores são completadas automaticamente com terreno vazio.
Espaços e tabulações são ignorados.

Exemplo:

T T T T T T T T T T
T T T . T T T T T T
T T T T T T T T T T
T T T T A T T T T T
T T T T F T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T


==================================================
5. LIMITAÇÕES E DECISÕES DE IMPLEMENTAÇÃO
==================================================

- A dimensão máxima da floresta é fixa em 10x10.
- O número máximo de rodadas é definido como 20.
- A probabilidade de propagação do fogo é fixa em 75%.
- A simulação utiliza números aleatórios inicializados no início da execução.
- A execução não possui interação com o usuário durante a simulação.
- O arquivo de entrada deve respeitar o limite de dimensões da matriz.
- O programa utiliza comandos de terminal específicos do sistema operacional para limpar a tela.


==================================================
6. TESTES REALIZADOS
==================================================

Os testes abaixo devem ser executados e seus resultados reais registrados antes da entrega.

TESTE 1 - CASO USUAL

Entrada:

T T T . T T A A T T
T F T . T A A T T T
T T T . A A T T T T
. . . . A T T . . .
T T T A A T T . T T
T T A A . . . . T T
T A A . T T T T T T
A A . . T T T F T T
A . T T T T T T T T
. T T T T T T T T T

Verificação:
- Leitura correta do arquivo.
- Propagação do fogo para árvores vizinhas.
- Atualização da matriz a cada rodada.
- Apresentação dos resultados finais.

Resultado observado:

. . . . T T A A T T 
. . . . T A A T T T 
T . . . A A T T T T 
. . . . A T T . . . 
T T T A A T T . . T 
T T A A . . . . . . 
T A A . . . . . . . 
A A . . . . . . . . 
A . . . . . . . . . 
. . . . . . . . . . 

O jogo acabou em 7 turnos.
Houve 38 arvores queimadas de 62 arvores (61.29%).
Houve 24 arvores preservadas de 62 arvores (38.71%).

TESTE 2 - SITUAÇÃO EXCEPCIONAL

Entrada:
Executar o programa sem disponibilizar o arquivo floresta.txt.

Verificação:
O programa deve informar que não foi possível abrir o arquivo e encerrar a execução sem continuar a simulação.

Resultado observado:

Nao foi possivel abrir o arquivo "floresta.txt".

TESTE 3 - CASO DE FRONTEIRA

Entrada:

F T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T
T T T T T T T T T T

Resultado observado:

Uma floresta contendo fogo em uma posição da borda da matriz e árvores nas posições vizinhas.

Verificação:
- O programa deve respeitar os limites da matriz.
- Nenhuma posição fora da floresta deve ser acessada.
- A simulação deve continuar sem erros.

. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 
. . . . . . . . . . 

O jogo acabou em 14 turnos.
Houve 99 arvores queimadas de 99 arvores (100.00%).
Houve 0 arvores preservadas de 99 arvores (0.00%).

==================================================
7. OBSERVAÇÕES
==================================================

A probabilidade de propagação do fogo foi adicionada como uma extensão 
do modelo determinístico apresentado na proposta original.

O percentual de árvores queimadas e preservadas deve utilizar como referência 
a quantidade inicial de árvores da floresta.