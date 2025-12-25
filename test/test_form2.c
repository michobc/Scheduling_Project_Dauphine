#include "../main.c"

int main(int argc, char **argv) {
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

    printf("Instance read: n=%u\n", n);
    printf("Demands: ");
    for (unsigned int i=0;i<n;i++) printf("%d ", d[i]);
    printf("\n");
    
    printf("\n=== Solving with Formulation 2 ===\n");
    int ok = solve_uls_form2(n, d, f, p, h);

    free(d); free(f); free(p); free(h);
    return ok ? 0 : 2;
}
