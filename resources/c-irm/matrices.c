/*
//  matrices.c
//  
//
//  Created by Valentin Emiya on 05/03/13.
//  Copyright (c) 2013 CNRS LIF, Aix-Marseille Univ. All rights reserved.
*/

#include <stdio.h>
#include <stdlib.h>
#include "matrices.h"

double** create_matrix(int I, int J){
    int i;
    double **m;
    
    m = malloc(I*sizeof(double*));
    if (!m)
        exit(EXIT_FAILURE);
    
    for (i=0; i<I; i++) {
        m[i] = malloc(J*sizeof(double));
        if (!m[i])
            exit(EXIT_FAILURE);
    }
    return m;
}

void free_matrix(double **m, int I){
    int i;
    
    for (i=0; i<I; i++)
        free(m[i]);
    free(m);
}

void fill_matrix(double **m, int I, int J){
	int i,j,k=1;
    
    for (i=0; i<I; i++)
        for (j=0; j<J; j++)
            m[i][j] = k++;
}

void print_matrix(double **m, int I, int J){
	int i,j;
    
    for (i=0; i<I; i++){
        for (j=0; j<J; j++)
            printf("%g ", m[i][j]);
        printf("\n");
    }
}

double ** create_identity(int I){
    int i, j;
    double **p;
    
    p = create_matrix(I,I);
    for (i=0; i<I; i++)
        for (j=0; j<I; j++)
            p[i][j] = i==j;
    return p;
}

double compute_trace(double **m, int I){
	double tr = 0;
    int i;
    
    for (i=0; i<I; i++)
        tr += m[i][i];
    return tr;
}

double ** compute_product(double **m1, double **m2, int I, int J, int K){
    int i,j,k;
    double **p;
    
    p = create_matrix(I,K);
    for (i=0; i<I; i++)
        for (k=0; k<K; k++){
            p[i][k] = 0;
            for (j=0; j<J; j++)
                p[i][k] += m1[i][j]*m2[j][k];
        }
    return p;
}

double ** compute_power(double **m, int I, int n){
    int i;
    double **p;
    double **q;
    
    p = create_identity(I);
    for (i=0; i<n; i++) {
        q = compute_product(p, m, I, I, I);
        free_matrix(p, I);
        p = q;
    }
    return p;
}

int is_diagonal(double **m, int I){
    int i, j, b=1;
	for (i=0; i<I; i++) 
        for (j=0; j<I; j++) 
            if (i!=j)
                b = b && (m[i][j]==0);
    return b;
}

double ** create_diagonal(double **m, int I){
    int i, j;
    double **d;
    
    d = create_matrix(I,I);
	for (i=0; i<I; i++) 
        for (j=0; j<I; j++) 
            if (i==j)
                d[i][j] = m[i][j];
            else
                d[i][j] = 0;
    return d;
}

int is_symetric(double **m, int I){
    int i, j, b=1;
	for (i=0; i<I; i++) 
        for (j=0; j<i; j++) 
            b = b && (m[i][j]==m[j][i]);
    return b;
}

