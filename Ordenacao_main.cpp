#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <algorithm>
#include <ctime>
#include "Ordenacao.hpp"

int main() {
    Ordenacao ordenacao;
    srand(time(NULL));
    std::vector<int> tamanhos = {100,1000,10000, 100000};

    for (int i = 0; i < tamanhos.size(); i++) {
        int n = tamanhos[i];
        std::cout << "O tamanho do vetor é: " << n << std::endl;

        // Vetores bases
        std::vector<int> ordenadoC = ordenacao.OrdenadoCrescente(n);
        std::vector<int> ordenadoD = ordenacao.Ordenadodecrescente(n);

        // 10 vetores aleatórios
        std::vector<std::vector<int>> aleatorio(10);
        for (int i = 0; i < 10; i++){
            aleatorio[i] = ordenacao.gerarAleatorio(n);
        }

        // 10 vetores 10% fora de ordem
        std::vector<std::vector<int>> quaseOrdenado(10);
        for (int j = 0; j < 10; j++){
            quaseOrdenado[j] = ordenacao.OrdenadoMaisOuMenos(n);
        }
        long long comp, troca, mov; // variáveis médias para cada bloco

// BUBBLE SORT
        long long tC_b = ordenacao.testar10(Ordenacao::BubbleSort, ordenadoC, comp, troca, mov);
        std::cout << "Bubble ordenado crescente: " << tC_b << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tD_b = ordenacao.testar10(Ordenacao::BubbleSort, ordenadoD, comp, troca, mov);
        std::cout << "Bubble ordenado decrescente: " << tD_b << "ms  Comparações:" << comp << " Trocas:" << troca << "Movimentações:" << mov << "\n";

        long long tA_b = 0;
        for (int i = 0; i < 10; i++)
            tA_b += ordenacao.testar10(Ordenacao::BubbleSort, aleatorio[i], comp, troca, mov);
        std::cout << "Bubble aleatório: " << tA_b / 10 << "ms  Comparações:" << comp << "Trocas:" << troca << "Movimentações:" << mov << "\n";

        long long tQ_b = 0;
        for (int i = 0; i < 10; i++)
            tQ_b += ordenacao.testar10(Ordenacao::BubbleSort, quaseOrdenado[i], comp, troca, mov);
        std::cout << "Bubble 10% fora de ordem: " << tQ_b / 10 << "ms  Comparações:" << comp << "Trocas:" << troca << "Movimentações:" << mov << "\n";


// INSERTION SORT (nao faz trocas mas eu declarei aqui porque se não ia ter que fazer outra função especialmente pro insertion e pro merge que também não faz troca)
        long long tC_i = ordenacao.testar10(Ordenacao::InsertionSort, ordenadoC, comp, troca, mov);
        std::cout << "Insertion ordenado crescente: " << tC_i << "ms  Comparações:" << comp <<" Movimentações:" << mov << "\n";

        long long tD_i = ordenacao.testar10(Ordenacao::InsertionSort, ordenadoD, comp, troca, mov);
        std::cout << "Insertion ordenado decrescente: " << tD_i << "ms  Comparações:" << comp << "Movimentações:" << mov << "\n";

        long long tA_i = 0;
        for (int i = 0; i < 10; i++)
            tA_i += ordenacao.testar10(Ordenacao::InsertionSort, aleatorio[i], comp, troca, mov);
        std::cout << "Insertion aleatório: " << tA_i / 10 << " ms  Comparações:" << comp <<" M:" << mov << "\n";

        long long tQ_i = 0;
        for (int i = 0; i < 10; i++)
            tQ_i += ordenacao.testar10(Ordenacao::InsertionSort, quaseOrdenado[i], comp, troca, mov);
        std::cout << "Insertion 10% fora de ordem: " << tQ_i / 10 << " ms  Comparações:" << comp << " Movimentações:" << mov << "\n";


// SELECTION SORT
        long long tC_s = ordenacao.testar10(Ordenacao::SelectionSort, ordenadoC, comp, troca, mov);
        std::cout << "Selection ordenado crescente: " << tC_s << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tD_s = ordenacao.testar10(Ordenacao::SelectionSort, ordenadoD, comp, troca, mov);
        std::cout << "Selection ordenado decrescente: " << tD_s << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tA_s = 0;
        for (int i = 0; i < 10; i++)
            tA_s += ordenacao.testar10(Ordenacao::SelectionSort, aleatorio[i], comp, troca, mov);
        std::cout << "Selection aleatório: " << tA_s / 10 << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tQ_s = 0;
        for (int i = 0; i < 10; i++)
            tQ_s += ordenacao.testar10(Ordenacao::SelectionSort, quaseOrdenado[i], comp, troca, mov);
        std::cout << "Selection 10% fora de ordem: " << tQ_s / 10 << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        
// QUICK SORT LOMUTO
        long long tC_qL = ordenacao.testar10(Ordenacao::QuickSort2, ordenadoC, comp, troca, mov);
        std::cout << "Quick(Lomuto) crescente: " << tC_qL << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tD_qL = ordenacao.testar10(Ordenacao::QuickSort2, ordenadoD, comp, troca, mov);
        std::cout << "Quick(Lomuto) decrescente: " << tD_qL << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tA_qL = 0;
        for (int i = 0; i < 10; i++)
            tA_qL += ordenacao.testar10(Ordenacao::QuickSort2, aleatorio[i], comp, troca, mov);
        std::cout << "Quick(Lomuto) aleatório: " << tA_qL / 10 << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tQ_qL = 0;
        for (int i = 0; i < 10; i++)
            tQ_qL += ordenacao.testar10(Ordenacao::QuickSort2, quaseOrdenado[i], comp, troca, mov);
        std::cout << "Quick(Lomuto) 10% fora de ordem: " << tQ_qL / 10 << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";


// QUICK SORT HOARE
        long long tC_qH = ordenacao.testar10(Ordenacao::QuickSort3, ordenadoC, comp, troca, mov);
        std::cout << "Quick(Hoare) crescente: " << tC_qH << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tD_qH = ordenacao.testar10(Ordenacao::QuickSort3, ordenadoD, comp, troca, mov);
        std::cout << "Quick(Hoare) decrescente: " << tD_qH << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tA_qH = 0;
        for (int i = 0; i < 10; i++)
            tA_qH += ordenacao.testar10(Ordenacao::QuickSort3, aleatorio[i], comp, troca, mov);
        std::cout << "Quick(Hoare) aleatório: " << tA_qH / 10 << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";

        long long tQ_qH = 0;
        for (int i = 0; i < 10; i++)
            tQ_qH += ordenacao.testar10(Ordenacao::QuickSort3, quaseOrdenado[i], comp, troca, mov);
        std::cout << "Quick(Hoare) 10% fora de ordem: " << tQ_qH / 10 << "ms  Comparações:" << comp << " Trocas:" << troca << " Movimentações:" << mov << "\n";


// MERGE SORT (mesmo motivo do insertion na questão das trocas)
        long long tC_m = ordenacao.testar10(Ordenacao::Merge2, ordenadoC, comp, troca, mov);
        std::cout << "Merge crescente: " << tC_m << "ms  Comparações:" << comp <<" Movimentações:" << mov << "\n";

        long long tD_m = ordenacao.testar10(Ordenacao::Merge2, ordenadoD, comp, troca, mov);
        std::cout << "Merge decrescente: " << tD_m << "ms  Comparações:" << comp << " Movimentações:" << mov << "\n";

        long long tA_m = 0;
        for (int i = 0; i < 10; i++)
            tA_m += ordenacao.testar10(Ordenacao::Merge2, aleatorio[i], comp, troca, mov);
        std::cout << "Merge aleatório: " << tA_m / 10 << "ms  Comparações:" << comp << " Movimentações:" << mov << "\n";

        long long tQ_m = 0;
        for (int i = 0; i < 10; i++)
            tQ_m += ordenacao.testar10(Ordenacao::Merge2, quaseOrdenado[i], comp, troca, mov);
        std::cout << "Merge 10% fora de ordem: " << tQ_m / 10 << "ms  Comparações:" << comp << " Movimentações:" << mov << "\n";
    }
    return 0;
}