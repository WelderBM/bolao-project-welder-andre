#include <iostream>
#include <string>
#include <random>
#include <utility>

using namespace std;

// 1. Gera gols aleatórios
int gerarGolsAleatorios(mt19937 &gerador, int max_gols)
{
    uniform_int_distribution<> distrib_gols(0, max_gols);
    return distrib_gols(gerador);
}

// 2. Lê a entrada bruta do teclado
int lerGols(const string &time)
{
    int gols;
    cout << "Digite os gols do " << time << ": ";
    cin >> gols;
    return gols;
}

// 3. Valida se o número está entre 0 e o máximo permitido
bool validarGols(int gols, int max_gols)
{
    return gols >= 0 && gols <= max_gols;
}

// 4. Loop que garante que o jogador digite um valor válido
int lerGolsValidos(const string &time, int max_gols)
{
    int gols;
    do
    {
        gols = lerGols(time);
        if (!validarGols(gols, max_gols))
        {
            cout << "Gols invalidos. Digite um numero entre 0 e " << max_gols << "." << endl;
        }
    } while (!validarGols(gols, max_gols));
    return gols;
}

// 5. Processa o confronto completo e retorna os dois placares empacotados
pair<int, int> processarJogo(const string &timeA, const string &timeB, int max_gols)
{
    cout << "JOGO " << timeA << " VS " << timeB << endl;
    int golsA = lerGolsValidos(timeA, max_gols);
    int golsB = lerGolsValidos(timeB, max_gols);
    cout << "------------------------------" << endl;

    return {golsA, golsB};
}

// 6. Verifica quem fez mais pontos e exibe na tela
void verificarVencedor(int p1, int p2, int p3, int totalJogadores)
{
    cout << "\n=================================" << endl;
    cout << "     RESULTADO FINAL DO BOLÃO    " << endl;
    cout << "=================================" << endl;
    cout << "Jogador 1: " << p1 << " pontos" << endl;
    if (totalJogadores >= 2) cout << "Jogador 2: " << p2 << " pontos" << endl;
    if (totalJogadores == 3) cout << "Jogador 3: " << p3 << " pontos" << endl;
    cout << "---------------------------------" << endl;

    // Se só houver 1 jogador, ele ganha por padrão se fizer pontos
    if (totalJogadores == 1) {
        cout << "PARABÉNS! O JOGADOR 1 JOGOU SOZINHO E VENCEU! 🏆" << endl;
        cout << "=================================\n" << endl;
        return;
    }

    // Lógica para 2 ou 3 jogadores
    if (p1 > p2 && (totalJogadores < 3 || p1 > p3)) {
        cout << "PARABÉNS! O JOGADOR 1 É O VENCEDOR! 🏆" << endl;
    }
    else if (p2 > p1 && (totalJogadores < 3 || p2 > p3)) {
        cout << "PARABÉNS! O JOGADOR 2 É O VENCEDOR! 🏆" << endl;
    }
    else if (totalJogadores == 3 && p3 > p1 && p3 > p2) {
        cout << "PARABÉNS! O JOGADOR 3 É O VENCEDOR! 🏆" << endl;
    }
    else if (totalJogadores == 3 && p1 == p2 && p2 == p3) {
        cout << "EMPATE TRIPLO! Todos os jogadores dividem o prêmio! 🤝" << endl;
    }
    else if (p1 == p2) {
        cout << "EMPATE! Jogador 1 e Jogador 2 empataram! 🤝" << endl;
    }
    else if (totalJogadores == 3 && p1 == p3) {
        cout << "EMPATE! Jogador 1 e Jogador 3 empataram! 🤝" << endl;
    }
    else {
        cout << "EMPATE! Jogador 2 e Jogador 3 empataram! 🤝" << endl;
    }
    cout << "=================================\n" << endl;
}

int main()
{
    random_device rd;
    mt19937 gerador(rd());
    const int max_gols = 5;

    // Correção: Inicializar com 0 evita lixo de memória caso o loop não rode para todos
    int pontosJogador1 = 0;
    int pontosJogador2 = 0;
    int pontosJogador3 = 0;

    // Gerando placares REAIS e INDEPENDENTES para cada um dos 4 jogos
    int realBRA = gerarGolsAleatorios(gerador, max_gols), realEGT = gerarGolsAleatorios(gerador, max_gols);
    int realRSA = gerarGolsAleatorios(gerador, max_gols), realMAR = gerarGolsAleatorios(gerador, max_gols);
    int realFRA = gerarGolsAleatorios(gerador, max_gols), realARG = gerarGolsAleatorios(gerador, max_gols);
    int realGER = gerarGolsAleatorios(gerador, max_gols), realCOS = gerarGolsAleatorios(gerador, max_gols);

    int totalJogadores;

    do
    {
        cout << "Quantos jogadores participarão do bolão? (1 ate 3): ";
        cin >> totalJogadores;

        if (totalJogadores < 1 || totalJogadores > 3)
        {
            cout << "Opcao invalida! Digite apenas 1, 2 ou 3.\n" << endl;
        }

    } while (totalJogadores < 1 || totalJogadores > 3);

    // Função interna lambda para calcular pontuações individuais
    auto calcularPontos = [](int golsJogadorA, int golsJogadorB, int golsReaisA, int golsReaisB) -> int
    {
        if (golsJogadorA == golsReaisA && golsJogadorB == golsReaisB)
        {
            return 4; // placar exato
        }
        else if ((golsJogadorA > golsJogadorB && golsReaisA > golsReaisB) || (golsJogadorA < golsJogadorB && golsReaisA < golsReaisB))
        {
            return 3; // acerta o vencedor
        }
        else if (golsJogadorA == golsJogadorB && golsReaisA == golsReaisB)
        {
            return 2; // acerta o empate
        }
        else
        {
            return 0; // erra o resultado
        }
    };

    // Loop de rodadas dos jogadores participantes
    for (int jogador = 0; jogador < totalJogadores; jogador++)
    {
        cout << "\n===============================" << endl;
        cout << "          JOGADOR " << jogador + 1 << endl;
        cout << "===============================" << endl;
        
        int inputBRA, inputEGT, inputRSA, inputMAR, inputFRA, inputARG, inputGER, inputCOS;

        // Executa a leitura inteligente e simplificada usando a função externa
        tie(inputBRA, inputEGT) = processarJogo("BRA", "EGT", max_gols);
        tie(inputRSA, inputMAR) = processarJogo("RSA", "MAR", max_gols);
        tie(inputFRA, inputARG) = processarJogo("FRA", "ARG", max_gols);
        tie(inputGER, inputCOS) = processarJogo("GER", "COS", max_gols);

        // Calcula e acumula os pontos cruzando com os placares reais corretos de cada jogo
        int pontosDestaRodada = 0;
        pontosDestaRodada += calcularPontos(inputBRA, inputEGT, realBRA, realEGT); 
        pontosDestaRodada += calcularPontos(inputRSA, inputMAR, realRSA, realMAR); 
        pontosDestaRodada += calcularPontos(inputFRA, inputARG, realFRA, realARG); 
        pontosDestaRodada += calcularPontos(inputGER, inputCOS, realGER, realCOS); 

        // Salva o placar final no contador individual
        if (jogador == 0)
        {
            pontosJogador1 = pontosDestaRodada;
        }
        else if (jogador == 1)
        {
            pontosJogador2 = pontosDestaRodada;
        }
        else if (jogador == 2)
        {
            pontosJogador3 = pontosDestaRodada;
        }
    }

    // Exibe os gabaritos dos sorteados antes do resultado final por curiosidade
    cout << "\n>>> GABARITO DOS JOGOS REAIS <<<" << endl;
    cout << "BRA " << realBRA << " X " << realEGT << " EGT" << endl;
    cout << "RSA " << realRSA << " X " << realMAR << " MAR" << endl;
    cout << "FRA " << realFRA << " X " << realARG << " ARG" << endl;
    cout << "GER " << realGER << " X " << realCOS << " COS" << endl;

    // Avalia o ranking
    verificarVencedor(pontosJogador1, pontosJogador2, pontosJogador3, totalJogadores);
    
    return 0;
}