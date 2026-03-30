#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

int main() {
    // Definindo as matrizes conforme a regra do projeto
    string baralho[2][52];
    string mao[4][11];

    // 1. GERAÇÃO DAS CARTAS
    // Percorrendo os 2 baralhos
    for (int b = 0; b < 2; b++) {
        int indiceCarta = 0;
        
        // Percorrendo os 4 naipes (1 a 4)
        for (int naipe = 1; naipe <= 4; naipe++) {
            // Percorrendo os 13 números (1 a 13)
            for (int numero = 1; numero <= 13; numero++) {
                
                // Formatando o número para ter sempre 2 dígitos (ex: 01, 02... 13)
                string numStr = (numero < 10) ? "0" + to_string(numero) : to_string(numero);
                
                // Montando a string no padrão N-99-B
                // Exemplo: Naipe 1, Número 05, Baralho 2 -> "1-05-2"
                string carta = to_string(naipe) + "-" + numStr + "-" + to_string(b + 1);
                
                baralho[b][indiceCarta] = carta;
                indiceCarta++;
            }
        }
    }

    // 2. EMBARALHAMENTO
    // Para embaralhar os dois baralhos juntos, vamos colocar todas as 104 cartas em um vetor temporário
    vector<string> todasAsCartas;
    for (int b = 0; b < 2; b++) {
        for (int c = 0; c < 52; c++) {
            todasAsCartas.push_back(baralho[b][c]);
        }
    }

    // Gerando uma semente baseada no tempo atual para a aleatoriedade
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    shuffle(todasAsCartas.begin(), todasAsCartas.end(), default_random_engine(seed));

    // 3. DISTRIBUIÇÃO DAS CARTAS
    int cartaAtual = 0;
    // 4 jogadores
    for (int j = 0; j < 4; j++) {
        // 11 cartas para cada
        for (int c = 0; c < 11; c++) {
            mao[j][c] = todasAsCartas[cartaAtual];
            cartaAtual++;
        }
    }

    // 4. APRESENTAÇÃO DAS MÃOS
    cout << "==================================================" << endl;
    cout << "          PROJETO BURACO - MÃOS DISTRIBUÍDAS      " << endl;
    cout << "          Legenda: Naipe-Numero-Baralho           " << endl;
    cout << "==================================================" << endl;

    for (int j = 0; j < 4; j++) {
        cout << "\n[ Jogador " << j + 1 << " ]" << endl;
        cout << "--------------------------------------------------" << endl;
        
        for (int c = 0; c < 11; c++) {
            cout << mao[j][c] << "  ";
        }
        cout << "\n--------------------------------------------------" << endl;
    }

    return 0;
}