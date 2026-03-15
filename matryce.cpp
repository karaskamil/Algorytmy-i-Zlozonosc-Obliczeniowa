#include <stdio.h>
#include <stdlib.h>
#include <thread>
#include <vector>
#include <mutex>
#include <string>
#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

#define MAX 10
#define MM 2000
#define NN 3000
#define KK 3000

typedef struct thread_data_t {
    int tid;
    int** A, ** B, ** C;
    int m, n, k;
} thread_data_t;

int i, j;
mutex lock_x;

void print(int** A, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d, ", A[i][j]);
        }
        printf("\n");
    }
}

int** randMatrix(int m, int n) {
    int** A = new int* [m];
    for (int i = 0; i < m; i++) {
        A[i] = new int[n];
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % MAX;
        }
    }
    return A;
}

void del(int** A, int m) {
    for (int i = 0; i < m; i++) {
        delete[] A[i];
    }
    delete[] A;
}

void thr_func(thread_data_t* data) {

    int wi;

    while (true) {

        lock_x.lock();

        if (i >= data->m) {
            lock_x.unlock();
            break;
        }

        wi = i;
        i++;

        lock_x.unlock();

        for (int j = 0; j < data->n; j++) {
            data->C[wi][j] = 0;
            for (int kk = 0; kk < data->k; kk++) {
                data->C[wi][j] += data->A[wi][kk] * data->B[kk][j];
            }
        }
    }
}

int main(int argc, char** argv) {

    for (int h = 1; h <= 16; h++) {
        auto start = high_resolution_clock::now();

        int NThreads = h;

        if (argc > 1) {
            NThreads = stoi(argv[1]);
        }

        printf("Liczba watkow to %d\n", NThreads);

        vector<thread> threads;
        vector<thread_data_t> thr_data(NThreads);

        i = 0;
        j = 0;

        int** A = randMatrix(MM, KK);
        int** B = randMatrix(KK, NN);
        int** C = randMatrix(MM, NN);

        for (int t = 0; t < NThreads; t++) {

            thr_data[t].tid = t;
            thr_data[t].m = MM;
            thr_data[t].n = NN;
            thr_data[t].k = KK;
            thr_data[t].A = A;
            thr_data[t].B = B;
            thr_data[t].C = C;

            threads.emplace_back(thr_func, &thr_data[t]);
        }

        for (auto& t : threads) {
            t.join();
        }

        auto stop = high_resolution_clock::now();
        auto czas = duration_cast<milliseconds>(stop - start);
        cout << "Czas wykonania to: " << czas << endl << "------------" << endl;

        del(A, MM);
        del(B, KK);
        del(C, MM);
    }
}