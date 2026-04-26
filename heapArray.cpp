#include "heapArray.h"
#pragma once

using namespace std;

namespace heapLib{
    void heapArray::push(int a){ //dodaje na koniec tablicy liczbe a
        heap.push_back(a);
    }

    void heapArray::pop(){ //usuwa ostatni element tablicy
        heap.pop_back();
    }

void heapArray::heapifyDown(int a){
    while (true){
        int left = 2*a+1;
        int right = 2*a+2;

        int largest = a;

        // sprawdz lewe dziecko
        if (left < heap.size() && heap[left] > heap[largest]){
            largest = left;
        }

        // sprawdz prawe dziecko
        if (right < heap.size() && heap[right] > heap[largest]){
            largest = right;
        }

        // jesli brak zmian - koniec
        if (largest == a){
            break;
        }

        swap(heap[a], heap[largest]);
        a = largest;
    }
}

    void heapArray::build(){ //sortuje elementy w tablicy

    }


};
