#include <stdio.h>
#include <stdlib.h>
#include "../main.c"

// defining the read function prototype
int read(char* filename, unsigned int *n, int **d, int **f, int **p, int **h);

int main(int argc, char *argv[]) {
    const char *filename = (argc > 1) ? argv[1] : "instances/instance_0005.dat";

    unsigned int n = 0;
    int *d = NULL, *f = NULL, *p = NULL, *h = NULL;

    int ok = read((char*)filename, &n, &d, &f, &p, &h);
    if (!ok) {
        fprintf(stderr, "Error: read() failed for file %s\n", filename);
        return 1;
    }

    /* print read data */
    printf("n = %u\n", n);

    printf("d: ");
    for (unsigned int i = 0; i < n; ++i) printf("%d ", d[i]);
    printf("\n");

    printf("f: ");
    for (unsigned int i = 0; i < n; ++i) printf("%d ", f[i]);
    printf("\n");

    printf("p: ");
    for (unsigned int i = 0; i < n; ++i) printf("%d ", p[i]);
    printf("\n");

    printf("h: ");
    for (unsigned int i = 0; i < n; ++i) printf("%d ", h[i]);
    printf("\n");

    /* free the memory allocated inside read */
    free(d);
    free(f);
    free(p);
    free(h);

    return 0;
}
