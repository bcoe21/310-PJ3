//Brenna Coe
//Bsoto14
//heap.h

#ifndef HEAP_H
#define HEAP_H

#include "data_structures.h"


pHEAP CreateHeap (int capacity);
void Insert(pHEAP heap, pELEMENT element);
pELEMENT ExtractMin(pHEAP heap);
void DecreaseKey(pHEAP heap, pELEMENT element, double newKey);
void HeapifyUp(pHEAP heap, int index);
void HeapifyDown(pHEAP heap, int index);
void FreeHeap(pHEAP heap);

#endif