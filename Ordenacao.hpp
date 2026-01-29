#ifndef ORDENACAO_HPP
#define ORDENACAO_HPP
#include <iostream>
#include <vector>
#include <chrono>
#include <string>
#include <algorithm>
#include <ctime>
class Ordenacao{
private:
public:
    //Ordenacao();
    //~Ordenacao();
    static void BubbleSort(int*, int);
    static void InsertionSort(int*, int);
    static void SelectionSort(int*, int);

    static void QuickSortLomuto(int*, int, int);
    static int ParticionaLomuto(int*, int, int);

    static void QuickSortHoare(int*, int, int);
    static int ParticionaHoare(int*, int, int);

    static void MergeSort(int*, int, int);
    static void Merge(int*, int, int, int);

    static void QuickSort2(int *, int);
    static void QuickSort3(int *, int);
    static void Merge2(int*, int);
    static long long medirTempo(void (*func)(int*, int), std::vector<int> original);

    long long testar10(void (*alg)(int*,int), const std::vector<int>& vbase,long long &mediaComp, long long &mediaTroca, long long &mediaMov);
    
    //geração dos dados
    std::vector<int> OrdenadoCrescente(int n);
    std::vector<int> Ordenadodecrescente(int n);
    std::vector<int> gerarAleatorio(int n);
    std::vector<int> OrdenadoMaisOuMenos(int n); //10% ordenado
    
    static int comparacoes;
    static int trocas;
    static int movimentacoes;
};
#endif // ORDENACAO_HPP