#include <iostream>
#include <vector>
#include <thread>
#include <mutex>

#define seed 1234
#define rozmiar 8

using namespace std;

mutex lock_x;
int global_j = 0;

int get(int* A, int n, int i, int j) {
    return A[i * n + j];
}

void buildMinor(int* A, int* minor, int n, int skipRow, int skipCol) {
    int r = 0, c = 0;

    for (int i = 0; i < n; i++) {
        if (i == skipRow) continue;

        c = 0;
        for (int j = 0; j < n; j++) {
            if (j == skipCol) continue;

            minor[r * (n - 1) + c] = get(A, n, i, j);
            c++;
        }
        r++;
    }
}

int det(int* A, int n) {

    if (n == 1) return A[0];

    if (n == 2)
        return A[0] * A[3] - A[1] * A[2];

    int result = 0;

    for (int j = 0; j < n; j++) {

        int* minor = new int[(n - 1) * (n - 1)];

        buildMinor(A, minor, n, 0, j);

        int sign = (j % 2 == 0) ? 1 : -1;

        result += sign * A[j] * det(minor, n - 1);

        delete[] minor;
    }

    return result;
}

struct thread_data {
    int tid;
    int* A;
    int* results;
    int n;
};

void thr_func(thread_data* data) {

    while (true) {

        lock_x.lock();

        if (global_j >= data->n) {
            lock_x.unlock();
            break;
        }

        int j = global_j;
        global_j++;

        lock_x.unlock();

        int* minor = new int[(data->n - 1) * (data->n - 1)];

        buildMinor(data->A, minor, data->n, 0, j);

        int sign;
        if (j % 2 == 0) {
            sign = 1;
        }
        else {
            sign = -1;
        }

        data->results[j] =
            sign * get(data->A, data->n, 0, j) * det(minor, data->n - 1);

        delete[] minor;
    }
}

int main() {

    srand(seed);
    int n = rozmiar;
    int NThreads = n;

    int* A = new int[n * n];

    for (int i = 0; i < n * n; i++) {
        A[i] = rand() % 5 + 1;
    }

    vector<thread> threads;
    vector<thread_data> data(NThreads);
    vector<int> results(n, 0);

    global_j = 0;

    for (int t = 0; t < NThreads; t++) {
        data[t].tid = t;
        data[t].A = A;
        data[t].n = n;
        data[t].results = results.data();

        threads.emplace_back(thr_func, &data[t]);
    }

    for (auto& th : threads) {
        th.join();
    }

    int detA = 0;
    for (int j = 0; j < n; j++) {
        detA += results[j];
    }

    cout << "Wyznacznik: " << detA << endl;

    delete[] A;

    return 0;
}