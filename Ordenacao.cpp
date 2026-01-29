#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <algorithm>
#include <ctime>
#include "Ordenacao.hpp"
int Ordenacao::trocas = 0;
int Ordenacao::comparacoes = 0;
int Ordenacao::movimentacoes = 0;

void Ordenacao::BubbleSort(int* vet, int tam){
    trocas = 0;
    comparacoes = 0;
    for(int i = 0; i<tam-1; i++){ //for até a ultima posição
        comparacoes++;
        bool trocou = false;
            for(int j = 0; j< tam-i-1; j++){ // for até o ultimo elemento
                if(vet[j] > vet[j+1]){// aqui é feito o teste para saber se o primeiro elemento da comparação é maior do que o seu "sucessor"
                    int temporario = vet[j];
                    vet[j] = vet[j+1]; //aqui é feita a troca entre os dois valores
                    vet[j+1] = temporario;
                    trocou = true;
                    trocas++;
                }
        }
        if(!trocou){
            return;
        }
    }
}
void Ordenacao::InsertionSort(int* vet, int tam1){
     movimentacoes = 0;
     comparacoes = 0;
    for(int i=1; i < tam1; i++){
        int chave = vet[i];//definição da chave
        int j = i-1;
        comparacoes +=2;

        while(j >= 0 && vet[j] > chave){ //while para enquanto o indice for maior ou igual a zero e o elemento seja maior que a chave
            vet[j+1] = vet[j];
            j--;
            comparacoes++;
        }
        vet[j+1] = chave; //a chave vira o proximo elemento
        movimentacoes++;
    }
}

void Ordenacao::SelectionSort(int* vet, int tam2){
     comparacoes = 0;
     trocas = 0;
    for(int i = 0; i < tam2-1; i++){
        int menor_ele = i; //menor elemento
        for(int j = i+1; j < tam2; j++){
            comparacoes++;
            if(vet[j] < vet[menor_ele]){
                menor_ele = j;
            }
        }
        if(menor_ele != i){
            std::swap(vet[i], vet[menor_ele]);
            trocas++;
        }
    }
}
int Ordenacao::ParticionaLomuto(int* vet, int inicio_, int fim_){
    int pivo = vet[fim_]; //o pivo vai ser o ultimo elemento
    int i = inicio_-1;

    for(int j = inicio_; j<fim_; j++){
        comparacoes++;
        if(vet[j] <= pivo){
            i++; //avança pelo indice e faz a troca
            std::swap (vet[i], vet[j]);
            trocas++;
        }
    }
    std::swap(vet[i+1], vet[fim_]);
    trocas++;
    return i+1;
}

void Ordenacao::QuickSortLomuto(int* vet, int inicio_, int fim_){
    comparacoes++;
    if(inicio_ < fim_){
        int pivo = ParticionaLomuto(vet, inicio_, fim_);
        QuickSortLomuto(vet, inicio_, pivo - 1);
        QuickSortLomuto(vet, pivo + 1, fim_);
    }
}

int Ordenacao::ParticionaHoare(int* vet, int inicio, int fim) {
    int pivo = vet[(inicio + fim) / 2];  // pivô é o elemento do meio
    int i = inicio - 1;
    int j = fim + 1;

    while (true) {
        // move i para a direita até achar elemento >= pivô
        do {
            i++;
            comparacoes++;
        } while (vet[i] < pivo);

        // move j para a esquerda até achar elemento <= pivô
        do {
            j--;
            comparacoes++;
        } while (vet[j] > pivo);

        // se os ponteiros se cruzaram → particionamento acabou
        comparacoes++;
        if (i >= j)
            return j;

        // troca os elementos
        std::swap(vet[i], vet[j]);
        trocas++;
    }
}

void Ordenacao::QuickSortHoare(int* vet, int inicio, int fim) {
    comparacoes++;
    if (inicio < fim) {
        int pivo = ParticionaHoare(vet, inicio, fim);
        QuickSortHoare(vet, inicio, pivo);      // lado esquerdo
        QuickSortHoare(vet, pivo + 1, fim);     // lado direito
    }
}

void Ordenacao::QuickSort2(int* arr, int n) { //foi criado porque o medir tempo usado precisava de 1 ponteiro do tipo inteiro e mais 1 inteiro, aí pra não modificar a função do quick sort criei outra função que recebe os mesmos parametros que o medir tempo precisava e passei o quick sort tbm
    trocas = 0;
    comparacoes = 0;
    QuickSortLomuto(arr, 0, n-1);  
}
void Ordenacao::QuickSort3(int* arr, int n) { //foi criado porque o medir tempo usado precisava de 1 ponteiro do tipo inteiro e mais 1 inteiro, aí pra não modificar a função do quick sort criei outra função que recebe os mesmos parametros que o medir tempo precisava e passei o quick sort tbm
    trocas = 0;
    comparacoes = 0;
    QuickSortHoare(arr, 0, n-1);  
}

void Ordenacao::Merge(int* vet, int inicio,int meio, int fim){
    int n1 = meio - inicio +1; 
    int n2 = fim - meio;

    // vetores temporários
    int* L = new int[n1];
    int* R = new int[n2];

    // copia metade esquerda
    for (int i = 0; i < n1; i++)
        L[i] = vet[inicio + i];

    // copia metade direita
    for (int j = 0; j < n2; j++)
        R[j] = vet[meio + 1 + j];

    int i = 0, j = 0, k = inicio;

    // intercala L e R
    while (i < n1 && j < n2) {
        comparacoes++;
        if (L[i] <= R[j]) {
            vet[k] = L[i];
            i++;
        } else {
            vet[k] = R[j];
            j++;
        }
        k++;
    }

    // copia o resto
    while (i < n1) {
        vet[k] = L[i];
        movimentacoes++;
        i++; k++;
    }

    while (j < n2) {
        vet[k] = R[j];
        movimentacoes++;
        j++; k++;
    }

    delete[] L;
    delete[] R;
}

void Ordenacao::MergeSort(int* vet, int inicio, int fim){
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;
        MergeSort(vet, inicio, meio);   // esquerda
        MergeSort(vet, meio + 1, fim);  // direita
        Merge(vet, inicio, meio, fim);  // intercala
    }
}

void Ordenacao::Merge2(int* vet, int n){
    MergeSort(vet, 0, n-1);
}

std::vector<int> Ordenacao::OrdenadoCrescente(int n){
    std::vector<int> v(n);
    for(int i =0; i < n; i++){
        v[i] = i;
    }
    return v;
}

std::vector<int> Ordenacao::Ordenadodecrescente(int n){
    std::vector<int> v(n);
        for(int i =0; i < n; i++){
        v[i] = n-1-i;
    }
    return v;
}

std::vector<int> Ordenacao::gerarAleatorio(int n){
    std::vector<int> v(n);
    for(int i =0; i < n; i++){
        v[i] = rand() % (n * 10);
    }
    return v;
}

std::vector<int> Ordenacao::OrdenadoMaisOuMenos(int n){
    std::vector<int> v(n);
    for(int i =0; i <n; i++){
        v[i] = i;
    }
    int embaralhar = n*0.10; // embaralha só 10% do tamanho do vetor
    for(int i = 0; i <embaralhar; i++){ // sortea 2 números do vetor e faz a troca entre eles
        int n1 = rand() % n;
        int n2 = rand() % n;
        std::swap(v[n1], v [n2]);
    }
    return v;
}

long long Ordenacao::medirTempo(void (*func)(int*, int), std::vector<int> original) {
    Ordenacao::trocas = 0;
    Ordenacao::comparacoes = 0;
    Ordenacao::movimentacoes = 0;

    auto inicio = std::chrono::high_resolution_clock::now();
    func(original.data(), original.size());
    auto fim = std::chrono::high_resolution_clock::now();

    return std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio).count();
}

long long Ordenacao::testar10(void (*alg)(int*,int), const std::vector<int>& vbase,long long &mediaComp, long long &mediaTroca, long long &mediaMov){
    long long somaTempo = 0;
    long long somaComp = 0;
    long long somaTroca = 0;
    long long somaMov = 0;

    for (int i = 0; i < 10; i++) {
        std::vector<int> copia = vbase;

        Ordenacao::comparacoes = 0;
        Ordenacao::trocas = 0;
        Ordenacao::movimentacoes = 0;

        long long tempo = Ordenacao::medirTempo(alg, copia);

        somaTempo += tempo;
        somaComp += Ordenacao::comparacoes;
        somaTroca += Ordenacao::trocas;
        somaMov += Ordenacao::movimentacoes;
    }

    mediaComp = somaComp / 10;
    mediaTroca = somaTroca / 10;
    mediaMov = somaMov / 10;

    return somaTempo / 10;
}