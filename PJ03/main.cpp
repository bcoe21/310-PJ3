//Brenna Coe
//Bsoto14
//main.cpp

#include "main.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

int main(int argc, char *argv[]) {
    if (!ValidateArgs(argc, argv)) return 1;

    int flag = atoi(argv[3]);
    const char *graphType = argv[2];
    const char *filename = argv[1];

    FILE *fp = fopen(filename, "r");
    int n, m;
    fscanf(fp, "%d %d", &n, &m);
    fclose(fp);

    //build the graph
    pVERTEX *V = NULL;
    pNODE *ADJ = NULL;
    CreateGraph(&V, &ADJ, n);
    BuildGraph(V, ADJ, n, m, filename, graphType, flag);
    
    //initialize heap and stack
    pHEAP heap = CreateHeap(n);
    pSTACK stack = CreateStack(n);

    int lastSource = -1;
    int lastDest = -1;
    int lastWasSingleSource = 0;

    //main loop
    char instruction[256];
    while (ReadInstruction(instruction)) {
        if(strcmp(instruction, "PrintADJ") == 0) {
            PrintADJ(V, ADJ, n);
        } else if (strcmp(instruction, "SinglePair") == 0) {
            int s, t;
            scanf("%d %d", &s, &t);
            lastSource = s;
            lastDest = t;
            lastWasSingleSource = 0;
            Dijkstra(V, ADJ, heap, n, s, t);
        } else if (strcmp(instruction, "SingleSource") == 0) {
            int s;
            scanf("%d", &s);
            lastSource = s;
            lastDest = -1;
            lastWasSingleSource = 1;
            Dijkstra(V, ADJ, heap, n, s, -1);
        } else if (strcmp(instruction, "PrintLength") == 0) {
            int s, t;
            scanf("%d %d", &s, &t);
            if (s == lastSource && (lastWasSingleSource || t == lastDest)) {
                PrintLength(V, s, t);
            } else {
                fprintf(stderr, "Error: Invalid instruction.\n");
            } 
        } else if (strcmp(instruction, "PrintPath") == 0) {
            int s, t;
            scanf("%d %d", &s, &t);
            if (s == lastSource && (lastWasSingleSource || t == lastDest)) {
                PrintPath(V, stack, s, t);
            } else {
                fprintf(stderr, "Error: Invalid instruction.\n");
            }

        } else if (strcmp(instruction, "Stop") == 0) {
            break;
        } else {
            fprintf(stderr, "Invalid instruction.\n");
        }
        
    }

    FreeHeap(heap);
    FreeStack(stack);
    FreeGraph(V, ADJ, n);

    return 0;

}