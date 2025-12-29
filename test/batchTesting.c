#include <stdio.h>
#include <sys/timeb.h>
#include <time.h>
#include "../main.c"

int main(int argc, char **argv) {
    // Run on multiple instances
    printf("\n=============================\n");
    printf("Batch testing of DP algorithm\n");
    printf("=============================\n\n");
    
    char *instances[] = {
        "instances/instance_0005.dat",
        "instances/instance_0100.dat",
        "instances/instance_0500.dat",
        "instances/instance_1000.dat",
        "instances/instance_2000.dat",
    };
    
    int num_instances = sizeof(instances) / sizeof(instances[0]);
    
    // Create a results table header
    printf("┌──────────────────────────────┬────────────┬────────────────┬────────────────┐\n");
    printf("│ Instance                     │     n      │ Optimal Value  │  CPU Time (s)  │\n");
    printf("├──────────────────────────────┼────────────┼────────────────┼────────────────┤\n");
    
    for (int i = 0; i < num_instances; i++) {
        char *filename = instances[i];
        
        unsigned int n;
        int *d = NULL, *f = NULL, *p = NULL, *h = NULL;
        
        if (!read(filename, &n, &d, &f, &p, &h)) {
            printf("│ %-7s │ Failed to read instance │\n", filename);
            continue;
        }
        
        double *Y = NULL, *X = NULL, *S = NULL;
        double objval = 0.0;
        
        // Start timing
        struct timeb t0, t1;
        float cpu_time = 0.0;
        ftime(&t0);
        
        // Run the DP algorithm
        int result = f0(n, d, f, p, h, &Y, &X, &S, &objval);
        
        // End timing
        ftime(&t1);
        cpu_time = (float)(t1.time - t0.time) + (float)(t1.millitm - t0.millitm)/1000.0;
        
        if (result < 0) {
            printf(" │ %-7s   │ %10u   │ %12s     │ %12s  │\n", 
                   filename, n, "FAILED", "N/A");
        } else {
            // Verify the solution
            double total_cost = 0.0;
            for (unsigned int t = 0; t < n; t++) {
                if (Y[t] > 0.5) total_cost += f[t];
                total_cost += p[t] * X[t];
                total_cost += h[t] * S[t];
            }
            
            // Check if verification passes
            char verification = (fabs(total_cost - objval) < 1e-6) ? 'v' : 'x';
            
            printf("│ %-7s  │ %10u │ %12.2f   │ %12.3f   │ %c\n", 
                   filename, n, objval, cpu_time, verification);
        }
        
        // Cleanup
        free(d); free(f); free(p); free(h);
        if (Y) free(Y);
        if (X) free(X);
        if (S) free(S);
    }
    
    printf("└──────────────────────────────└────────────└────────────────└────────────────┘\n");
    return 0;
}
