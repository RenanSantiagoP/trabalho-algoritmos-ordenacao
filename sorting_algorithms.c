#include <stdio.h>
#include <stdlib.h>
#include <time.h>


/* Função para imprimir o array */
void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* Copia um array para outro (para comparação justa) */
void copiar(int origem[], int destino[], int n) {
    for(int i = 0; i < n; i++) {
        destino[i] = origem[i];
    }
}

/*Algoritmos*/

void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int aux = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = aux;
            }
        }
    }
}

void selectionSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int menor = i;

        for(int j = i + 1; j < n; j++) {
            if(arr[j] < arr[menor]) {
                menor = j;
            }
        }

        int aux = arr[i];
        arr[i] = arr[menor];
        arr[menor] = aux;
    }
}

void insertionSort(int arr[], int n) {
    for(int i = 1; i < n; i++) {
        int chave = arr[i];
        int j = i - 1;

        while(j >= 0 && arr[j] > chave) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = chave;
    }
}

/* Quick Sort */

/*Organiza os números menores para a esquerda*/
int partition(int arr[], int inicio, int fim) {
    int pivo = arr[fim];
    int i = inicio - 1;

    for(int j = inicio; j < fim; j++) {
        if(arr[j] < pivo) {
            i++;
            int aux = arr[i];
            arr[i] = arr[j];
            arr[j] = aux;
        }
    }

    int aux = arr[i + 1];
    arr[i + 1] = arr[fim];
    arr[fim] = aux;

    return i + 1;
}

void quickSort(int arr[], int inicio, int fim) {
    if(inicio < fim) {
        int pi = partition(arr, inicio, fim);
        quickSort(arr, inicio, pi - 1);
        quickSort(arr, pi + 1, fim);
    }
}

/* Merge Sort */

void merge(int arr[], int l, int m, int r) {

    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for(int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for(int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while(i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while(j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int arr[], int l, int r) {
    if(l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

/* MAIN */

int main() {

    /*Use o horário atual como base para gerar números aleatórios diferentes a cada execução.*/
    srand(time(NULL));

    int opcao;
    int estado;

    printf("===== MENU =====\n");
    printf("1 - Bubble Sort\n");
    printf("2 - Selection Sort\n");
    printf("3 - Insertion Sort\n");
    printf("4 - Quick Sort\n");
    printf("5 - Merge Sort\n");
    printf("6 - Rodar TODOS\n");
    printf("Escolha: ");
    scanf("%d", &opcao);

    printf("\nEstado do array:\n");
    printf("1 - Array aleatorio\n");
    printf("2 - Array ja ordenado\n");
    printf("3 - Array em ordem reversa\n");
    printf("Escolha: ");
    scanf("%d", &estado);

    int tamanhos[3] = {100, 1000, 5000};;

    for(int t = 0; t < 3; t++) {

        int n = tamanhos[t];
        int base[n];

        /* Preenchendo o array */
        for(int i = 0; i < n; i++) {
            if(estado == 1)
                base[i] = rand() % 10000;
            else if(estado == 2)
                base[i] = i + 1;
            else
                base[i] = n - i;
        }

        printf("\n---------------------------\n");
        printf("Teste com n = %d\n", n);
        printf("---------------------------\n");

        if(n == 10) {
            printf("Array antes:\n");
            printArray(base, n);
        }

        for(int alg = 1; alg <= 5; alg++) {

            if(opcao != 6 && opcao != alg)
                continue;

            int arr[n];
            copiar(base, arr, n);

            clock_t inicio = clock();

            if(alg == 1) bubbleSort(arr, n);
            if(alg == 2) selectionSort(arr, n);
            if(alg == 3) insertionSort(arr, n);
            if(alg == 4) quickSort(arr, 0, n - 1);
            if(alg == 5) mergeSort(arr, 0, n - 1);

            clock_t fim = clock();

            double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

            if(n == 10) {
                printf("Array depois:\n");
                printArray(arr, n);
            }

            printf("Tempo algoritmo %d: %f segundos\n", alg, tempo);
        }
    }

    return 0;
}