#include <stdio.h>

void bubbleSort(int arr, int n) {
    int i, j, temp;
    // Ciclo externo para las pasadas
    for (i = 0; i < n-1; i++) {
        // Ciclo interno para comparar ySwapping
        for (j = 0; j < n-i-1; j++) {
            // Comparar elementos adyacentes
            if (arr[j] > arr[j+1]) {
                // Intercambiar si están en orden incorrecto
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void imprimirArreglo(int arr, int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr)/sizeof(arr);
    printf("Arreglo original: \n");
    imprimirArreglo(arr, n);

    bubbleSort(arr, n);

    printf("Arreglo ordenado: \n");
    imprimirArreglo(arr, n);
    return 0;
}