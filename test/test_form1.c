#include "../main.c"
#include <time.h>
#include <sys/timeb.h>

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
    printf("d: ");
    for (unsigned int i=0;i<n;i++) printf("%d ", d[i]);
    printf("\n");

    // Start timing
    struct timeb t0, t1;
    float cpu_time = 0.0;
    ftime(&t0);
    // Run solver
    int ok = solve_uls_form1(n, d, f, p, h);
    // End timing
    ftime(&t1);
    cpu_time = (float)(t1.time - t0.time) + (float)(t1.millitm - t0.millitm)/1000.0;

    printf("solve_uls_form1 completed in %.3f seconds.\n", cpu_time);

    free(d); free(f); free(p); free(h);
    return ok ? 0 : 2;
}
