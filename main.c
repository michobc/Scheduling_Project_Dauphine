// Michel BOU CHAHINE
// MODO 2025-2026

// Note: instances folder contains the instances used for testing

// Include necessary headers
#include <stdio.h>
#include <stdlib.h>

// ---------------------------------------------------------------------------
// Question 1.2 : Function to read data from an instance file
// testing the read function in test/test_read.c
// command to compile: gcc -Wall -pedantic test/test_read.c
// then ./a.out instances/instance_0005.dat or ./a.out without argument to use default file with n=5
int read(char* filename, unsigned int *n, int **d, int **f, int **p, int **h){
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 0;
    }
    
    // Read n
    if (fscanf(file, "%u", n) != 1) {
        printf("Error: Could not read n\n");
        fclose(file);
        return 0;
    }
    
    // Allocate memory for arrays
    *d = (int *)malloc(*n * sizeof(int));
    *f = (int *)malloc(*n * sizeof(int));
    *p = (int *)malloc(*n * sizeof(int));
    *h = (int *)malloc(*n * sizeof(int));
    
    if (*d == NULL || *f == NULL || *p == NULL || *h == NULL) {
        printf("Error: Memory allocation failed\n");
        fclose(file);
        return 0;
    }
    
    // Read demand values di
    for (unsigned int i = 0; i < *n; i++) {
        if (fscanf(file, "%d", &(*d)[i]) != 1) {
            printf("Error: Could not read demand values\n");
            fclose(file);
            return 0;
        }
    }
    
    // Read opening costs fi
    for (unsigned int i = 0; i < *n; i++) {
        if (fscanf(file, "%d", &(*f)[i]) != 1) {
            printf("Error: Could not read opening costs\n");
            fclose(file);
            return 0;
        }
    }
    
    // Read production costs pi
    for (unsigned int i = 0; i < *n; i++) {
        if (fscanf(file, "%d", &(*p)[i]) != 1) {
            printf("Error: Could not read production costs\n");
            fclose(file);
            return 0;
        }
    }
    
    // Read storage costs hi
    for (unsigned int i = 0; i < *n; i++) {
        if (fscanf(file, "%d", &(*h)[i]) != 1) {
            printf("Error: Could not read storage costs\n");
            fclose(file);
            return 0;
        }
    }
    
    fclose(file);
    return 1;
}

// ---------------------------------------------------------------------------
// Question 1.3 : Integer programming formulation
// 1.3.1 : First model formulation

// variables : xt and yt 
// objective : minimize sum of opening, production and storage costs
// constraints : demand satisfaction, production capacity, variable domains

