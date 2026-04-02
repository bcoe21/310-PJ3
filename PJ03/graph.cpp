//Brenna Coe
//Bsoto14
//graph.cpp

#include "graph.h"
#include <cstdlib>
#include <cstdio>
#include <cstring>

void CreateGraph(pVERTEX **V, pNODE **ADJ, int n) {
    *V = (pVERTEX *) calloc(n + 1, sizeof(pVERTEX));
    *ADJ = (pNODE *) calloc(n + 1, sizeof(pNODE));

    for (int i = 1; i <= n; i++) {
        (*V)[i] = (pVERTEX) calloc(1, sizeof(VERTEX));
        (*V)[i]->index = i;
    }
}

void BuildGraph(pVERTEX *V, pNODE *ADJ, int n, int m,
                const char *filename, const char *graphType, int flag) {
    FILE *fp = fopen(filename, "r");

    int firstLine_n, firstLine_m;
    fscanf(fp, "%d %d", &firstLine_n, &firstLine_m);

    for (int i = 0; i < m; i++) {
        int edgeIndex, u, v;
        double w;
        fscanf(fp, "%d %d %d %lf", &edgeIndex, &u, &v, &w);

        // Create node for edge (u, v)
        pNODE node1 = (pNODE) malloc(sizeof(NODE));
        node1->index = edgeIndex;
        node1->u = u;
        node1->v = v;
        node1->w = w;
        node1->next = NULL;

        if (flag == 1) {
            if (ADJ[u] == NULL) {
                ADJ[u] = node1;
            } else {
                pNODE temp = ADJ[u];
                while (temp->next != NULL) temp = temp->next;
                temp->next = node1;
            }
        } else {
            node1->next = ADJ[u];
            ADJ[u] = node1;
        }

        // For undirected graphs, also insert edge (v, u)
        if (strcmp(graphType, "UndirectedGraph") == 0) {
            pNODE node2 = (pNODE) malloc(sizeof(NODE));
            node2->index = edgeIndex;
            node2->u = v;
            node2->v = u;
            node2->w = w;
            node2->next = NULL;

            if (flag == 1) {
                if (ADJ[v] == NULL) {
                    ADJ[v] = node2;
                } else {
                    pNODE temp = ADJ[v];
                    while (temp->next != NULL) temp = temp->next;
                    temp->next = node2;
                }
            } else {
                node2->next = ADJ[v];
                ADJ[v] = node2;
            }
        }
    }

    fclose(fp); // ← outside the for loop
}

void PrintADJ(pVERTEX *V, pNODE *ADJ, int n) {
    for (int i = 1; i <= n; i++) {
        printf("ADJ[%d]:", i);
        pNODE temp = ADJ[i];
        while (temp != NULL) {
            printf("-->[%d %d: %4.2lf]", temp->u, temp->v, temp->w);
            temp = temp->next;
        }
        printf("\n");
    }
}

void InitializeSSSP(pVERTEX *V, int n, int source) {
    for (int i = 1; i <= n; i++) {
        V[i]->key = DBL_MAX;
        V[i]->pi = -1;
        V[i]->color = WHITE;
        V[i]->position = 0;
    }
}

void Dijkstra(pVERTEX *V, pNODE *ADJ, pHEAP heap, int n, int source, int dest) {
    InitializeSSSP(V, n, source);

    heap->size = 0;

    V[source]->key = 0;
    V[source]->color = GRAY;
    Insert(heap, V[source]);

    while (heap->size > 0) {
        pELEMENT u = ExtractMin(heap);

        if (u->index == dest) {
            u->color = BLACK;
            break;
        }

        pNODE edge = ADJ[u->index];
        while (edge != NULL) {
            pVERTEX v = V[edge->v];

            if (v->color == WHITE) {
                v->color = GRAY;
                v->key = u->key + edge->w;
                v->pi = u->index;
                Insert(heap, v);
            } else if (v->color == GRAY) {
                if (u->key + edge->w < v->key) {
                    v->pi = u->index;
                    DecreaseKey(heap, v, u->key + edge->w);
                }
            }

            edge = edge->next;
        }

        u->color = BLACK;
    }
}

void PrintLength(pVERTEX *V, int s, int t) {
    if (V[t]->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", s, t);
    } else {
        printf("The length of the shortest path from %d to %d is:  %7.2lf\n",
               s, t, V[t]->key);
    }
}

void PrintPath(pVERTEX *V, pSTACK stack, int s, int t) {
    if (V[t]->key == DBL_MAX) {
        printf("There is no path from %d to %d.\n", s, t);
        return;
    }

    int current = t;
    while (current != -1) {
        Push(stack, current);
        current = V[current]->pi;
    }

    printf("The shortest path from %d to %d is:\n", s, t);
    while (!IsEmpty(stack)) {
        int vertexIndex = Pop(stack);
        printf("[%d: %7.2lf]", vertexIndex, V[vertexIndex]->key);
        if (!IsEmpty(stack)) printf("-->");
    }
    printf(".\n");
}

void FreeGraph(pVERTEX *V, pNODE *ADJ, int n) {
    for (int i = 1; i <= n; i++) {
        pNODE current = ADJ[i];
        while (current != NULL) {
            pNODE next = current->next;
            free(current);
            current = next;
        }
        free(V[i]);
    }
    free(ADJ);
    free(V);
}