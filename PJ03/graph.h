//Brenna Coe
//Bsoto14
//graph.h

#ifndef GRAPH_H
#define GRAPH_H

#include "data_structures.h"
#include "heap.h"
#include "stack.h"

void CreateGraph(pVERTEX **V, pNODE **ADJ, int n);
void BuildGraph(pVERTEX *V, pNODE *ADJ, int n, int m, const char *filename, const char *graphType, int flag);
void PrintADJ(pVERTEX *V, pNODE *ADJ, int n);
void InitializeSSSP(pVERTEX *V, int n, int source);
void Dijkstra(pVERTEX *V, pNODE *ADJ, pHEAP heap, int n, int source, int dest);
void PrintLength(pVERTEX *V, int s, int t);
void PrintPath(pVERTEX *V, pSTACK stack, int s, int t);
void FreeGraph(pVERTEX *V, pNODE *ADJ, int n);

#endif