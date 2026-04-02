//Brenna Coe
//Bsoto14
//heap.cpp

#include "heap.h"
#include <cstdlib>

pHEAP CreateHeap(int capacity) {
    pHEAP heap = (pHEAP) malloc(sizeof(HEAP));
    heap->capacity = capacity;
    heap->size = 0;
    heap->H = (pELEMENT *) calloc(capacity + 1, sizeof(pELEMENT));
    return heap;
}

void HeapifyUp(pHEAP heap, int index) {
    while (index > 1 && heap->H[index]->key < heap->H[index / 2]->key) {
        pELEMENT temp = heap ->H[index];
        heap->H[index] = heap->H[index / 2];
        heap->H[index / 2] = temp;

        heap->H[index]->position = index;
        heap->H[index / 2]->position = index / 2;

        index = index / 2;
    }
}

void HeapifyDown(pHEAP heap, int index) {
    int smallest = index;
    int left = 2 * index;
    int right = 2 * index + 1;

    if (left <= heap->size && heap->H[left]->key < heap->H[smallest]->key)
        smallest = left;

    if (right <= heap->size && heap->H[right]->key < heap->H[smallest]->key)
        smallest = right;

    if (smallest != index) {
        pELEMENT temp = heap->H[index];
        heap->H[index] = heap->H[smallest];
        heap->H[smallest] = temp;

        heap->H[index]->position = index;
        heap->H[smallest]->position = smallest;

        HeapifyDown(heap, smallest);
    }
}

void Insert(pHEAP heap, pELEMENT element) {
    heap->size++;
    heap->H[heap->size] = element;
    element->position = heap->size;
    HeapifyUp(heap, heap->size);
}

pELEMENT ExtractMin(pHEAP heap) {
    if (heap->size == 0) return NULL;

    pELEMENT min = heap->H[1];
    heap->H[1] = heap->H[heap->size];
    heap->H[1]->position = 1;
    heap->size--;
    HeapifyDown(heap, 1);

    min->position = 0;
    return min;
}

void DecreaseKey(pHEAP heap, pELEMENT element, double newKey) {
    element->key = newKey;
    HeapifyUp(heap, element->position);
}

void FreeHeap(pHEAP heap) {
    free(heap->H);
    free(heap);
}