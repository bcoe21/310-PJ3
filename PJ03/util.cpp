//Brenna Coe
//Bsoto14
//util.cpp

#include "util.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

int ValidateArgs(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: ./PJ3 <InputFile> <GraphType> <Flag>\n");
        return 0;
    }

    if (strcmp(argv[2], "DirectedGraph") != 0 &&
        strcmp(argv[2], "UndirectedGraph") != 0) {
        fprintf(stderr, "Usage: ./PJ3 <InputFile> <GraphType> <Flag>\n");
        return 0;
    }

    if (strcmp(argv[3], "0") != 0 && strcmp(argv[3], "1") != 0) {
        fprintf(stderr, "Usage: ./PJ3 <InputFile> <GraphType> <Flag>\n");
        return 0;
    }

    return 1;
}

int ReadInstruction(char *buffer) {
    return scanf("%s", buffer) == 1;
}