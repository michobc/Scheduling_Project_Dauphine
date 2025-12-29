#include "../main.c"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s instance_file.dat\n", argv[0]);
        return 1;
    }
    unsigned int n;
    int *d=NULL, *f=NULL, *p=NULL, *h=NULL;
    if (!read(argv[1], &n, &d, &f, &p, &h)) {
        fprintf(stderr, "Error reading instance file %s\n", argv[1]);
        return 1;
    }

    /* run dynamic programming */
    double *Y=NULL, *X=NULL, *S=NULL, objval=0.0;
    if (f0(n, d, f, p, h, &Y, &X, &S, &objval) != 0) {
        fprintf(stderr, "DP solver failed\n");
        return 3;
    }

    printf("Dynamic programming solution:\n");
    printf("Objective value (DP): %.2f\n", objval);
    unsigned int i;
    printf("t: ");
    for (i = 0; i < n; ++i) printf("%u ", i);
    printf("\nY: ");
    for (i = 0; i < n; ++i) printf("%.0f ", Y[i]);
    printf("\nX: ");
    for (i = 0; i < n; ++i) printf("%.0f ", X[i]);
    printf("\nS: ");
    for (i = 0; i < n; ++i) printf("%.0f ", S[i]);
    printf("\n\n");

    /* cleanup */
    free(d); free(f); free(p); free(h);
    free(Y); free(X); free(S);

    return 0;
}
