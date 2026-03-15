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

#define NUM 987698679679678967
#define MAXTHREADS 16

int i, j;
mutex lock_x;

void thr_func(long long n, long long start, long long end, vector<long long>& divisors, mutex& mtx)
{
    for (long long i = start; i <= end; i++)
    {
        if (n % i == 0)
        {
            lock_guard<mutex> lock(mtx);
            divisors.push_back(i);
            if (i != n / i)
                divisors.push_back(n / i);
        }
    }
}

int main() {
    long long n = NUM;
    long long limit = sqrt(n);

    for (int h = 1; h <= MAXTHREADS; h++) {
        vector<long long> divisors;
        mutex mtx;
        vector<thread> threads;

        long long chunk = limit / h;

        auto czstart = high_resolution_clock::now();

        for (int t = 0; t < h; t++) {
            long long start = t * chunk + 1;
            long long end = (t == h - 1) ? limit : (t + 1) * chunk;

            threads.emplace_back(thr_func, n, start, end, ref(divisors), ref(mtx));
        }

        for (auto& t : threads) t.join();

        auto czstop = high_resolution_clock::now();
        auto czas = duration_cast<milliseconds>(czstop - czstart);
        cout << "Liczba watkow: " << h << ", czas wykonania: " << czas.count() << " ms" << endl;
    }

    return 0;
}