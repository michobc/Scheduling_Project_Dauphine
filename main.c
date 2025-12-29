// Michel BOU CHAHINE
// MODO 2025-2026

// Note: instances folder contains the instances used for testing

// Include necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <glpk.h>
#include <float.h>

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


// ---------------------------------------------------------------------------
// Question 1.3.2 : (Formulation 2 of ULS) using GLPK C API
//      - vars: z_ik (>=0) for 0 <= i <= k <= n-1
//      - vars: y_i (binary) for i=0..n-1
//      - demand constraints: for each period k, sum_{i=0}^{k} z_ik = d_k
//      - linking constraints: for each period i, sum_{k=i}^{n-1} z_ik <= M_i * y_i
//          where M_i = sum_{k=i}^{n-1} d_k
//      - objective: sum_i f_i*y_i + sum_i sum_{k>=i} (p_i + sum_{t=i}^{k-1} h_t) * z_ik

int solve_uls_form2(unsigned int n, int *d, int *f, int *p, int *h) {
    if (n == 0) {
        printf("Empty instance (n==0)\n");
        return 0;
    }

    glp_prob *m = glp_create_prob();
    glp_set_prob_name(m, "ULS_form2");
    glp_set_obj_dir(m, GLP_MIN);

    // CALCULATE NUMBER OF VARIABLES AND CONSTRAINTS
    
    // Variables:
    // - y_i for i=0..n-1: n binary variables
    // - z_ik for 0 <= i <= k <= n-1: n*(n+1)/2 continuous variables
    unsigned int n_y = n;
    unsigned int n_z = n * (n + 1) / 2;
    unsigned int total_vars = n_y + n_z;
    
    // Constraints:
    // - Demand constraints: n constraints (one per period k)
    // - Linking constraints: n constraints (one per period i)
    unsigned int n_demand_constr = n;
    unsigned int n_linking_constr = n;
    unsigned int total_constr = n_demand_constr + n_linking_constr;
    
    printf("Creating model with %u variables and %u constraints\n", 
           total_vars, total_constr);
    
    // CREATE ROWS (CONSTRAINTS)
    glp_add_rows(m, total_constr);
    
    // Demand constraints: for each k, sum_{i=0}^k z_ik = d_k
    for (unsigned int k = 0; k < n; k++) {
        int row = (int)k + 1; // 1-based indexing
        char name[32];
        snprintf(name, sizeof(name), "demand_%u", k);
        glp_set_row_name(m, row, name);
        glp_set_row_bnds(m, row, GLP_FX, (double)d[k], (double)d[k]);
    }
    
    // Linking constraints: for each i, sum_{k=i}^{n-1} z_ik <= M_i * y_i
    for (unsigned int i = 0; i < n; i++) {
        int row = (int)n + (int)i + 1; // After demand constraints
        char name[32];
        snprintf(name, sizeof(name), "link_%u", i);
        glp_set_row_name(m, row, name);
        glp_set_row_bnds(m, row, GLP_UP, 0.0, 0.0); // <= 0
    }
    
    // CREATE COLUMNS (VARIABLES)
    glp_add_cols(m, total_vars);
    
    // y_i variables (binary, indices 0..n-1)
    for (unsigned int i = 0; i < n; i++) {
        int col = (int)i + 1; // 1-based indexing
        char name[32];
        snprintf(name, sizeof(name), "y_%u", i);
        glp_set_col_name(m, col, name);
        glp_set_col_kind(m, col, GLP_BV); // Binary variable
        glp_set_obj_coef(m, col, (double)f[i]); // Objective coefficient = f_i
        // No need to set bounds for binary variables (GLP_BV implies 0..1)
    }
    
    // z_ik variables (continuous, indices n..total_vars-1)
    // We need a mapping from (i,k) pair to column index
    unsigned int z_index = n; // Start after y variables
    for (unsigned int i = 0; i < n; i++) {
        for (unsigned int k = i; k < n; k++) {
            int col = (int)z_index + 1; // 1-based indexing
            char name[32];
            snprintf(name, sizeof(name), "z_%u_%u", i, k);
            glp_set_col_name(m, col, name);
            glp_set_col_bnds(m, col, GLP_LO, 0.0, 0.0); // >= 0
            glp_set_col_kind(m, col, GLP_CV); // Continuous variable
            
            // Calculate objective coefficient: p_i + sum_{t=i}^{k-1} h_t
            double coeff = (double)p[i];
            for (unsigned int t = i; t < k; t++) {
                coeff += (double)h[t];
            }
            glp_set_obj_coef(m, col, coeff);
            
            z_index++;
        }
    }
    
    // BUILD CONSTRAINT MATRIX
    
    // Calculate total non-zero elements:
    // - Demand constraints: each constraint for period k has (k+1) non-zero coefficients
    //   (one for each z_ik with i=0..k)
    // - Linking constraints: each constraint for period i has (n-i) non-zero coefficients
    //   (one for each z_ik with k=i..n-1) plus 1 for y_i
    int total_nz = 0;
    for (unsigned int k = 0; k < n; k++) {
        total_nz += (k + 1); // Demand constraints
    }
    for (unsigned int i = 0; i < n; i++) {
        total_nz += (n - i) + 1; // Linking constraints
    }
    
    // Allocate matrix arrays (1-based indexing)
    int *ia = (int*)malloc((total_nz + 1) * sizeof(int));
    int *ja = (int*)malloc((total_nz + 1) * sizeof(int));
    double *ar = (double*)malloc((total_nz + 1) * sizeof(double));
    if (!ia || !ja || !ar) {
        fprintf(stderr, "Memory allocation failed for matrix storage\n");
        glp_delete_prob(m);
        free(ia); free(ja); free(ar);
        return 0;
    }
    
    int idx = 1; // Current position in matrix arrays (1-based)
    
    // Add demand constraints: sum_{i=0}^k z_ik = d_k
    for (unsigned int k = 0; k < n; k++) {
        int row = (int)k + 1; // 1-based row index for demand constraint k
        
        // For each i from 0 to k, add coefficient for z_ik
        for (unsigned int i = 0; i <= k; i++) {
            // Find column index for z_ik
            unsigned int col_index = n; // Start after y variables
            
            // Count z variables before z_ik
            for (unsigned int ii = 0; ii < i; ii++) {
                col_index += (n - ii); // Add all z_{ii,k} for ii < i
            }
            // Add offset for k within block for this i
            col_index += (k - i);
            
            ia[idx] = row;
            ja[idx] = (int)col_index + 1; // Convert to 1-based
            ar[idx] = 1.0; // Coefficient = 1
            idx++;
        }
    }
    
    // Add linking constraints: sum_{k=i}^{n-1} z_ik - M_i*y_i <= 0
    for (unsigned int i = 0; i < n; i++) {
        int row = (int)n + (int)i + 1; // 1-based row index for linking constraint i
        
        // Calculate M_i = sum_{k=i}^{n-1} d_k
        double M_i = 0.0;
        for (unsigned int k = i; k < n; k++) {
            M_i += (double)d[k];
        }
        
        // Add coefficients for z_ik (k = i..n-1)
        for (unsigned int k = i; k < n; k++) {
            // Find column index for z_ik
            unsigned int col_index = n; // Start after y variables
            
            // Count z variables before z_ik
            for (unsigned int ii = 0; ii < i; ii++) {
                col_index += (n - ii); // Add all z_{ii,k} for ii < i
            }
            // Add offset for k within block for this i
            col_index += (k - i);
            
            ia[idx] = row;
            ja[idx] = (int)col_index + 1; // Convert to 1-based
            ar[idx] = 1.0; // Coefficient = 1 for z_ik
            idx++;
        }
        
        // Add coefficient for y_i (negative M_i)
        int col_y = (int)i + 1; // 1-based column index for y_i
        ia[idx] = row;
        ja[idx] = col_y;
        ar[idx] = -M_i; // Coefficient = -M_i for y_i
        idx++;
    }
    
    
    // LOAD MATRIX AND SOLVE
    int nnz_used = idx - 1;
    glp_load_matrix(m, nnz_used, ia, ja, ar);
    
    // Write LP to file for debugging
    glp_write_lp(m, NULL, "debug_model_form2.lp");
    
    // Set up MIP parameters and solve
    glp_iocp parm;
    glp_init_iocp(&parm);
    parm.presolve = GLP_ON;
    parm.msg_lev = GLP_MSG_ON;
    // parm.tm_lim = 0; // No time limit
    
    int err = glp_intopt(m, &parm);
    if (err != 0) {
        fprintf(stderr, "glp_intopt returned error %d\n", err);
        glp_delete_prob(m);
        free(ia); free(ja); free(ar);
        return 0;
    }
    
    // RETRIEVE AND DISPLAY SOLUTION
    double obj = glp_mip_obj_val(m);
    printf("Optimal objective (Formulation 2) = %.6f\n", obj);
    
    // Display y_i values
    printf("Setup variables (y_i):\n");
    for (unsigned int i = 0; i < n; i++) {
        int col = (int)i + 1;
        double yv = glp_mip_col_val(m, col);
        printf("  y_%u = %.0f\n", i, round(yv));
    }
    
    // Display z_ik values (only non-zero ones)
    printf("\nProduction variables (z_ik) with non-zero values:\n");
    unsigned int z_index_display = n;
    for (unsigned int i = 0; i < n; i++) {
        for (unsigned int k = i; k < n; k++) {
            int col = (int)z_index_display + 1;
            double zv = glp_mip_col_val(m, col);
            if (zv > 1e-6) { // Show non-zero values
                printf("  z_%u_%u = %.6f\n", i, k, zv);
            }
            z_index_display++;
        }
    }
    
    // CLEANUP
    glp_delete_prob(m);
    free(ia); free(ja); free(ar);
    return 1;
}

// ---------------------------------------------------------------------------
// Dynamic programming approach for ULS (Question 1.4)

int f0(unsigned int n, int* d, int* f, int* p, int* h, double **Y, double **X, double **S, double *objval) {
    
    if (n == 0) return -1;
    
    // Allocate DP tables
    // G[t] = minimum cost from period t to the end (t = 0..n)
    // G[n] = 0 (no periods left)
    double *G = (double*)malloc((n+1) * sizeof(double));
    
    // next[t] = the period after the last one covered by production at t
    // if we produce at t to cover t..(next[t]-1)
    int *next = (int*)malloc(n * sizeof(int));
    
    if (!G || !next) {
        fprintf(stderr, "malloc fail\n");
        free(G); free(next);
        return -2;
    }
    
    // Precompute prefix sums for efficient calculation
    // prefD[k] = sum_{i=0}^{k-1} d[i] (so prefD[0]=0, prefD[1]=d[0], etc.)
    // prefH is similar for holding costs
    long *prefD = (long*)malloc((n+1) * sizeof(long));
    long *prefH = (long*)malloc((n+1) * sizeof(long));
    
    if (!prefD || !prefH) {
        fprintf(stderr, "malloc fail\n");
        free(G); free(next); free(prefD); free(prefH);
        return -3;
    }
    
    prefD[0] = 0;
    prefH[0] = 0;
    for (unsigned int i = 1; i <= n; ++i) {
        prefD[i] = prefD[i-1] + d[i-1];  // Note: d[i-1] because d is 0-based
        prefH[i] = prefH[i-1] + h[i-1];  // Note: h[i-1] because h is 0-based
    }
    
    // DP backward recursion
    G[n] = 0.0;  // Base case: no periods left
    
    for (int t = n-1; t >= 0; t--) {  // t from n-1 down to 0
        double best = DBL_MAX;
        int best_j = t;  // By default, produce only for period t
        
        for (unsigned int j = t; j < n; ++j) {
            // Production at t covers demands from t to j
            
            // Quantity to produce: sum of demands from t to j
            long Q = prefD[j+1] - prefD[t];  // demands[t] + ... + demands[j]
            
            // Setup cost (if we produce)
            double setup_cost = (Q > 0) ? (double)f[t] : 0.0;
            
            // Production cost
            double prod_cost = (double)p[t] * (double)Q;
            
            // Holding storage cost calculation:
            // For each period k from t to j, demand d[k] is produced at t
            // and held for (k-t) periods
            double hold_cost = 0.0;
            for (unsigned int k = t; k <= j; ++k) {
                // Holding cost for demand of period k:
                // d[k] * (sum of h from t to k-1)
                if (k > t) {
                    long hold_periods = prefH[k] - prefH[t];  // h[t] + ... + h[k-1]
                    hold_cost += (double)d[k] * (double)hold_periods;
                }
                // If k == t, no holding cost (used immediately)
            }
            
            // Total cost if we produce at t for periods t..j
            double total = setup_cost + prod_cost + hold_cost + G[j+1];
            
            if (total < best) {
                best = total;
                best_j = j;
            }
        }
        
        G[t] = best;
        next[t] = best_j + 1;  // Next period to consider
    }
    
    // Allocate output arrays (0-based, size n)
    *Y = (double*)calloc(n, sizeof(double));
    *X = (double*)calloc(n, sizeof(double));
    *S = (double*)calloc(n, sizeof(double));
    
    if (!(*Y) || !(*X) || !(*S)) {
        fprintf(stderr, "calloc fail\n");
        free(G); free(next); free(prefD); free(prefH);
        return -4;
    }
    
    // Reconstruct solution
    unsigned int t = 0;
    double inventory = 0.0;
    
    while (t < n) {
        int j = next[t] - 1;  // Last period covered by production at t
        
        if (j >= (int)t) {  // We produce at t
            (*Y)[t] = 1.0;
            
            // Calculate production quantity
            long Q = prefD[j+1] - prefD[t];
            (*X)[t] = (double)Q;
            
            // Update inventory for each period covered
            double current_production = (double)Q;
            for (unsigned int k = t; k <= (unsigned int)j; ++k) {
                // Satisfy demand for period k
                current_production -= d[k];
                inventory = current_production;
                (*S)[k] = inventory;
            }
            
            t = j + 1;  // Jump to next uncovered period
        } else {
            // No production at t (shouldn't happen in optimal solution)
            (*Y)[t] = 0.0;
            (*X)[t] = 0.0;
            
            // Carry over inventory
            if (t > 0) {
                inventory = (*S)[t-1] - d[t];
                if (inventory < 0) inventory = 0.0;
                (*S)[t] = inventory;
            }
            
            t++;
        }
    }
    
    // Calculate objective value from the solution
    *objval = 0.0;
    for (unsigned int i = 0; i < n; ++i) {
        if ((*Y)[i] > 0.5) {  // Setup cost if we produce
            *objval += (double)f[i];
        }
        *objval += (double)p[i] * (*X)[i];  // Production cost
        *objval += (double)h[i] * (*S)[i];  // Storage cost
    }
    
    // Free temporary arrays
    free(G);
    free(next);
    free(prefD);
    free(prefH);
    
    return 0;
}
