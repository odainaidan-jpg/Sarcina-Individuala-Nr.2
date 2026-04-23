#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <stdbool.h>

#define FIB_BASE 1000000000
#define MAX_LIMBS 25000 

void afisare_tablou(int* arr, int n) {
    printf("Tablou: ");
    for(int i = 0; i < n && i < 100; i++) printf("%d ", arr[i]);
    if(n > 100) printf("... (afisare trunchiata)");
    printf("\n");
}

void genereaza_aleator(int* arr, int n) {
    for(int i = 0; i < n; i++) arr[i] = rand() % 100000;
}

void selection_sort(int* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int partition(int* arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
        }
    }
    int temp = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = temp;
    return (i + 1);
}

void quick_sort_rec(int* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_rec(arr, low, pi - 1);
        quick_sort_rec(arr, pi + 1, high);
    }
}

void quick_sort(int* arr, int n) {
    quick_sort_rec(arr, 0, n - 1);
}

int linear_search(int* arr, int n, int x) {
    for (int i = 0; i < n; i++)
        if (arr[i] == x) return i;
    return -1;
}

int binary_search(int* arr, int n, int x) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (arr[m] == x) return m;
        if (arr[m] < x) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

void calcul_fibonacci(int n) {
    if (n == 0) { printf("Fibonacci(0) = 0\n"); return; }
    if (n == 1) { printf("Fibonacci(1) = 1\n"); return; }

    uint32_t* a = (uint32_t*)calloc(MAX_LIMBS, sizeof(uint32_t));
    uint32_t* b = (uint32_t*)calloc(MAX_LIMBS, sizeof(uint32_t));
    uint32_t* c = (uint32_t*)calloc(MAX_LIMBS, sizeof(uint32_t));
    
    a[0] = 0; b[0] = 1;
    int limbs = 1;

    clock_t start = clock();
    for (int i = 2; i <= n; i++) {
        uint32_t carry = 0;
        for (int j = 0; j < limbs; j++) {
            uint64_t sum = (uint64_t)a[j] + b[j] + carry;
            c[j] = sum % FIB_BASE;
            carry = sum / FIB_BASE;
        }
        if (carry > 0) {
            c[limbs] = carry;
            limbs++;
        }
        uint32_t* temp = a; a = b; b = c; c = temp;
    }
    clock_t end = clock();
    
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTimp executie: %f secunde\n", time_spent);

    if (n <= 1000) {
        printf("Fibonacci(%d) = %u", n, b[limbs - 1]);
        for (int j = limbs - 2; j >= 0; j--) {
            printf("%09u", b[j]);
        }
        printf("\n");
    } else {
        printf("Numarul contine aproximativ %d cifre (afisare omisa pentru eficienta).\n", (limbs - 1) * 9 + 9);
    }

    free(a); free(b); free(c);
}

void genereaza_analiza_empirica() {
    int N_sortare[] = {100, 1000, 10000, 100000};
    int N_fib[] = {50, 100, 1000, 10000, 100000, 1000000};
    clock_t start, end;
    
    printf("\n--- TABEL 1.2: TIMP SORTARE (secunde) ---\n");
    printf("| N | 100 | 1000 | 10000 | 100000 |\n");
    printf("|---|---|---|---|---|\n");
    
    printf("| Selection Sort | ");
    for(int i=0; i<4; i++) {
        int n = N_sortare[i];
        int* arr = (int*)malloc(n * sizeof(int));
        genereaza_aleator(arr, n);
        start = clock(); selection_sort(arr, n); end = clock();
        printf("%.4f | ", (double)(end - start)/CLOCKS_PER_SEC);
        free(arr);
    }
    
    printf("\n| Quick Sort | ");
    for(int i=0; i<4; i++) {
        int n = N_sortare[i];
        int* arr = (int*)malloc(n * sizeof(int));
        genereaza_aleator(arr, n);
        start = clock(); quick_sort(arr, n); end = clock();
        printf("%.4f | ", (double)(end - start)/CLOCKS_PER_SEC);
        free(arr);
    }
    
    printf("\n\n--- TABEL 2.2: TIMP CAUTARE (10000 cautari) ---\n");
    printf("| N | 100 | 1000 | 10000 | 100000 |\n");
    printf("|---|---|---|---|---|\n");
    
    printf("| Linear Search | ");
    for(int i=0; i<4; i++) {
        int n = N_sortare[i];
        int* arr = (int*)malloc(n * sizeof(int));
        genereaza_aleator(arr, n);
        start = clock();
        for(int j=0; j<10000; j++) linear_search(arr, n, rand()%100000);
        end = clock();
        printf("%.4f | ", (double)(end - start)/CLOCKS_PER_SEC);
        free(arr);
    }

    printf("\n| Binary Search | ");
    for(int i=0; i<4; i++) {
        int n = N_sortare[i];
        int* arr = (int*)malloc(n * sizeof(int));
        genereaza_aleator(arr, n);
        quick_sort(arr, n); 
        start = clock();
        for(int j=0; j<10000; j++) binary_search(arr, n, rand()%100000);
        end = clock();
        printf("%.4f | ", (double)(end - start)/CLOCKS_PER_SEC);
        free(arr);
    }

    printf("\n\n--- TABEL 3.2: TIMP FIBONACCI (secunde) ---\n");
    printf("| N | 50 | 100 | 1000 | 10000 | 100000 | 1000000 |\n");
    printf("|---|---|---|---|---|---|---|\n");
    printf("| Fibonacci | ");
    
    for(int k=0; k<6; k++) {
        int n = N_fib[k];
        uint32_t* a = (uint32_t*)calloc(MAX_LIMBS, sizeof(uint32_t));
        uint32_t* b = (uint32_t*)calloc(MAX_LIMBS, sizeof(uint32_t));
        uint32_t* c = (uint32_t*)calloc(MAX_LIMBS, sizeof(uint32_t));
        a[0] = 0; b[0] = 1; int limbs = 1;
        start = clock();
        for (int i = 2; i <= n; i++) {
            uint32_t carry = 0;
            for (int j = 0; j < limbs; j++) {
                uint64_t sum = (uint64_t)a[j] + b[j] + carry;
                c[j] = sum % FIB_BASE; carry = sum / FIB_BASE;
            }
            if (carry > 0) { c[limbs] = carry; limbs++; }
            uint32_t* temp = a; a = b; b = c; c = temp;
        }
        end = clock();
        printf("%.4f | ", (double)(end - start)/CLOCKS_PER_SEC);
        free(a); free(b); free(c);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int optiune;
    int* arr = NULL;
    int n = 0;

    do {
        printf("\n======= MENIU PRINCIPAL =======\n");
        printf("1. Testare Manuala Sortare (Prob 1.1)\n");
        printf("2. Testare Manuala Cautare (Prob 2.1)\n");
        printf("3. Testare Fibonacci (Prob 3.1)\n");
        printf("4. Genereaza Tabele Analiza Empirica (1.2, 2.2, 3.2)\n");
        printf("0. Iesire\n");
        printf("Alege optiunea: ");
        scanf("%d", &optiune);

        if (optiune == 1 || optiune == 2) {
            printf("Introdu dimensiunea tabloului (N): ");
            scanf("%d", &n);
            if (arr != NULL) free(arr);
            arr = (int*)malloc(n * sizeof(int));
            genereaza_aleator(arr, n);
            printf("Tablou initializat cu %d elemente aleatorii.\n", n);
            afisare_tablou(arr, n);
            
            if (optiune == 1) {
                int* arr_copy = (int*)malloc(n * sizeof(int));
                for(int i=0; i<n; i++) arr_copy[i] = arr[i];
                
                clock_t start = clock(); selection_sort(arr_copy, n); clock_t end = clock();
                printf("Timp Selection Sort: %f secunde\n", (double)(end - start)/CLOCKS_PER_SEC);
                
                for(int i=0; i<n; i++) arr_copy[i] = arr[i];
                start = clock(); quick_sort(arr_copy, n); end = clock();
                printf("Timp Quick Sort: %f secunde\n", (double)(end - start)/CLOCKS_PER_SEC);
                free(arr_copy);
            } else {
                int target;
                printf("Introdu numarul cautat: ");
                scanf("%d", &target);
                
                clock_t start = clock(); 
                int idx = linear_search(arr, n, target); 
                clock_t end = clock();
                printf("L-Search a gasit valoarea la index %d in %f sec.\n", idx, (double)(end - start)/CLOCKS_PER_SEC);
                
                quick_sort(arr, n); 
                start = clock(); 
                idx = binary_search(arr, n, target); 
                end = clock();
                printf("B-Search (dupa sortare) a gasit valoarea la index %d in %f sec.\n", idx, (double)(end - start)/CLOCKS_PER_SEC);
            }
        } 
        else if (optiune == 3) {
            int fib_n;
            printf("Introdu pozitia N pentru Fibonacci: ");
            scanf("%d", &fib_n);
            calcul_fibonacci(fib_n);
        }
        else if (optiune == 4) {
            printf("\nSe genereaza tabelele empirice... Va dura cateva momente.\n");
            genereaza_analiza_empirica();
        }

    } while (optiune != 0);

    if (arr != NULL) free(arr);
    return 0;
}