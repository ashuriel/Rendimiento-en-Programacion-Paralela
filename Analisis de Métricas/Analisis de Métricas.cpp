#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000000

int main() {

    omp_set_num_threads(16);
    int* arreglo;
    long long suma = 0;
    double inicio, fin;

    arreglo = (int*)malloc(N * sizeof(int));

    if (arreglo == NULL) {
        printf("Error al reservar memoria.\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        arreglo[i] = 1;
    }

    inicio = omp_get_wtime();

#pragma omp parallel for reduction(+:suma)
    for (int i = 0; i < N; i++) {
        suma += arreglo[i];
    }

    fin = omp_get_wtime();

    printf("Suma total: %lld\n", suma);
    printf("Tiempo de ejecucion: %f segundos\n", fin - inicio);
    printf("Numero de hilos utilizados: %d\n", omp_get_max_threads());

    free(arreglo);

    return 0;
}