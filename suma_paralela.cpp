#include <iostream>
#include <vector>
#include <omp.h>   // Esta es la librería de openmp
#include <cstdlib> // Para numeros aleatorios
#include <ctime>

using namespace std;

int main() {
    // 1. Definir el tamaño de los arreglos (1000 elementos)
    srand(time(0));
    const int N = 1000;
    
    // Usamos vector para manejo dinaamico
    vector<int> A(N);
    vector<int> B(N);
    vector<int> R(N);

    // 2. Llenar arreglos A y B con valores aleatorios
    for(int i = 0; i < N; i++) {
        A[i] = rand() % 100; // Números entre 0 y 99
        B[i] = rand() % 100;
    }

    // 3. Esta línea le dice al compilador-> "Divide el siguiente run entre los cores del cpu"
    #pragma omp parallel for
    for(int i = 0; i < N; i++) {
        R[i] = A[i] + B[i];
        
        
        printf("Hilo %d calculando row %d\n", omp_get_thread_num(), i);
    }

    // 4. Imprimir resultados para verificar 
    cout << "Verificando los primeros 20 resultados:" << endl;
    for(int i = 0; i < 20; i++) {
        cout << "Indice " << i << ": " << A[i] << " + " << B[i] << " = " << R[i] << endl;
    }

    return 0;
}