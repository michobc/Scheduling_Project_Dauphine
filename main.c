// Michel BOU CHAHINE
// MODO 2025-2026

// Note: instances folder contains the instances used for testing

// Include necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <glpk.h>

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

// 1.3.1 : (Formulation 1 of ULS) using GLPK C API
//      - vars: x_1..x_n (>=0), s_1..s_n (>=0), y_1..y_n (binary)
//      - flow constraints:
//         t>=1: s_{t-1} + x_t - s_t = d_t
//      - big-M: x_t - M_t * y_t <= 0   with M_t = sum_{k=t..n-1} d_k
//      - objective: sum_t ( f_t*y_t + p_t*x_t + h_t*s_t )

// testing the solve_uls_form1 function in test/test_uls_form1.c
// command to compile: gcc -Wall -pedantic -lglpk test/test_uls_form1.c
// then ./a.out instances/instance_0005.dat
int solve_uls_form1(unsigned int n, int *d, int *f, int *p, int *h) {
    if (n == 0) {
        printf("Empty instance (n==0)\n");
        return 0;
    }

    glp_prob *m = glp_create_prob();
    glp_set_prob_name(m, "ULS_form1");
    glp_set_obj_dir(m, GLP_MIN);

    /* number of rows: flow constraints (n) + big-M constraints (n) = 2n */
    int total_rows = 2 * (int)n;
    glp_add_rows(m, total_rows);

    /* Set row bounds:
       rows 1..n  : flow equality -> GLP_FX and = d[t]
       rows n+1..2n : big-M upper bounds -> GLP_UP with (<=0)
    */
    for (unsigned int t = 0; t < n; ++t) {
        int row_flow = (int)t + 1; /* 1-based */
        char name[32];
        snprintf(name, sizeof(name), "flow%d", t);
        glp_set_row_name(m, row_flow, name);
        glp_set_row_bnds(m, row_flow, GLP_FX, (double)d[t], (double)d[t]);
    }
    for (unsigned int t = 0; t < n; ++t) {
        int row_cap = (int)n + (int)t + 1; /* ranges n+1 .. 2n */
        char name[32];
        snprintf(name, sizeof(name), "cap%d", t);
        glp_set_row_name(m, row_cap, name);
        glp_set_row_bnds(m, row_cap, GLP_UP, 0.0, 0.0);
    }

    /* Columns: 3*n  (x_t, s_t, y_t for t=0..n-1)
       We'll add them all, set bounds/kind and objective coefficients.
    */
    int total_cols = 3 * (int)n;
    glp_add_cols(m, total_cols);

    for (unsigned int t = 0; t < n; ++t) {
        int col_x = (int)t * 3 + 1; /* 1-based */
        int col_s = col_x + 1;
        int col_y = col_x + 2;

        /* x_t >= 0, continuous */
        char name_x[32]; snprintf(name_x, sizeof(name_x), "x_%u", t);
        glp_set_col_name(m, col_x, name_x);
        glp_set_col_bnds(m, col_x, GLP_LO, 0.0, 0.0);
        glp_set_obj_coef(m, col_x, (double)p[t]);
        glp_set_col_kind(m, col_x, GLP_CV);

        /* s_t >= 0, continuous */
        char name_s[32]; snprintf(name_s, sizeof(name_s), "s_%u", t);
        glp_set_col_name(m, col_s, name_s);
        glp_set_col_bnds(m, col_s, GLP_LO, 0.0, 0.0);
        glp_set_obj_coef(m, col_s, (double)h[t]);
        glp_set_col_kind(m, col_s, GLP_CV);

        /* y_t binary */
        char name_y[32]; snprintf(name_y, sizeof(name_y), "y_%u", t);
        glp_set_col_name(m, col_y, name_y);
        glp_set_col_kind(m, col_y, GLP_BV);
        glp_set_obj_coef(m, col_y, (double)f[t]);
    }


    /* Construct the constraint matrix */
    /* Non-zero entries: 
       - Flow constraints: 
           t=0: x_0 - s_0 (2 entries)
           t>=1: s_{t-1} + x_t - s_t (3 entries each)
           Total: 2 + 3*(n-1) = 3n - 1
       - Big-M constraints: x_t - M*y_t (2 entries each)
           Total: 2n
       Overall: 5n - 1
    */
    int approx_nnz = 5 * (int)n + 10;
    int *ia = (int*)malloc((approx_nnz + 1) * sizeof(int));
    int *ja = (int*)malloc((approx_nnz + 1) * sizeof(int));
    double *ar = (double*)malloc((approx_nnz + 1) * sizeof(double));

    /* Flow constraints with s0 = 0 and s_{t-1} + x_t - s_t = d_t for t=1..n */
    /* row indices: 1..n */
    int idx = 1; /* position in ia/ja/ar arrays (1-based) */

    /* Flow constraints with s_{-1} = 0 */
    /* t = 0: x_0 - s_0 = d_0 */
    {
        int row = 1;                 /* flow0 */
        int col_x0 = 1;              /* x_0 at column 1 */
        int col_s0 = 2;              /* s_0 at column 2 */
        ia[idx] = row; ja[idx] = col_x0; ar[idx] =  1.0; idx++;
        ia[idx] = row; ja[idx] = col_s0; ar[idx] = -1.0; idx++;
    }

    /* t = 1..n-1: s_{t-1} + x_t - s_t = d_t */
    for (unsigned int t = 1; t < n; ++t) {
        int row = (int)t + 1; /* flow1, flow2, ... */
        int col_s_prev = (int)(t-1)*3 + 2; /* s_{t-1} */
        int col_x = (int)t*3 + 1;          /* x_t */
        int col_s = col_x + 1;             /* s_t */
        ia[idx] = row; ja[idx] = col_s_prev; ar[idx] = 1.0; idx++;
        ia[idx] = row; ja[idx] = col_x;       ar[idx] = 1.0; idx++;
        ia[idx] = row; ja[idx] = col_s;       ar[idx] = -1.0; idx++;
    }


    /* Cap constraints (big-M) */
    for (unsigned int t = 0; t < n; ++t) {
        int row = (int)n + (int)t + 1; /* cap0, cap1, ... */
        int col_x = (int)t * 3 + 1;
        int col_y = col_x + 2;
        /* M_t = sum_{k=t}^{n-1} d_k */
        long M = 0;
        for (unsigned int k = t; k < n; ++k) {
            M += d[k];
        }
        /* x_t - M*y_t <= 0 */
        ia[idx] = row; ja[idx] = col_x; ar[idx] = 1.0; idx++;
        ia[idx] = row; ja[idx] = col_y; ar[idx] = -(double)M; idx++;
    }

    int nnz_used = idx - 1;
    /* load matrix (GLPK expects arrays 1..nnz) */
    glp_load_matrix(m, nnz_used, ia, ja, ar);

    glp_write_lp(m, NULL, "debug_model.lp");   /* dumps LP in readable .lp format */

    /* Set up MIP parameters and solve */
    glp_iocp parm;
    glp_init_iocp(&parm);
    parm.presolve = GLP_ON;
    parm.msg_lev = GLP_MSG_ON; /* set to GLP_MSG_OFF to silence solver messages */

    int err = glp_intopt(m, &parm);
    if (err != 0) {
        fprintf(stderr, "glp_intopt returned error %d\n", err);
        glp_delete_prob(m);
        free(ia); free(ja); free(ar);
        return 0;
    }

    /* Retrieve solution */
    double obj = glp_mip_obj_val(m);
    printf("Optimal objective = %.6f\n", obj);

    for (unsigned int t = 0; t < n; ++t) {
        int col_x = (int)t * 3 + 1;
        int col_s = col_x + 1;
        int col_y = col_x + 2;
        double xv = glp_mip_col_val(m, col_x);
        double sv = glp_mip_col_val(m, col_s);
        double yv = glp_mip_col_val(m, col_y);
        /* yv should be 0 or 1 (binary), but print with rounding */
        printf("t=%u : y=%.0f x=%.6f s=%.6f\n", t, round(yv), xv, sv);
    }

    /* cleanup */
    glp_delete_prob(m);
    free(ia); free(ja); free(ar);
    return 1;
}
