#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "imageprocessing.h"
#include "bmp.h"
#define sutica 100
#define negativ -1
#define kmax 3
int main()
{
    int N = 0, M = 0;
	int nr_img = negativ;
    int nr_filtr = negativ;
    char path[sutica];
    char s[kmax];
    int index = 0;
    int indexf = 0;
    struct imagini{
        int ***imagine;
        int N;
        int M;
    };
    struct imagini v[sutica]={0};
    struct filtre{
        float **filtru;
        int sz;
    };
    struct filtre f[sutica]={0};
    do {
        scanf("%s", s);
        if (strcmp(s, "l") == 0) {
            scanf("%d%d", &N, &M);
            scanf("%s", path);
            nr_img++;
                int ***m = (int ***)malloc(N * sizeof(int **));
                for (int i = 0; i < N; i++) {
                    m[i] = (int **)malloc(M * sizeof(int *));
                    for (int j = 0; j < M; j++) {
                        m[i][j] = (int *)malloc(3 * sizeof(int));
                    }
                }
                read_from_bmp(m, N, M, path);
                v[nr_img].imagine = m;
                v[nr_img].N = N;
                v[nr_img].M = M;
        }
        if (strcmp(s, "s") == 0) {
            scanf("%d", &index);
            scanf("%s", path);
            write_to_bmp(v[index].imagine, v[index].N, v[index].M, path);
        }
        if (strcmp(s, "ah") == 0) {
            scanf("%d", &index);
            v[index].imagine = flip_horizontal(v[index].imagine, v[index].N, v[index].M);
        }
        if (strcmp(s, "ar") == 0) {
            int aux = 0;
            scanf("%d", &index);
            int ***m = (int ***)malloc(v[index].M * sizeof(int **));
                for (int i = 0; i < v[index].M; i++) {
                    m[i] = (int **)malloc(v[index].N * sizeof(int *));
                    for (int j = 0; j < v[index].N; j++) {
                        m[i][j] = (int *)malloc(3 * sizeof(int));
                    }
                }
             m = rotate_left(v[index].imagine, v[index].N, v[index].M);
             v[index].imagine = m;
             aux = v[index].N;
             v[index].N = v[index].M;
             v[index].M = aux;
        }
        if (strcmp(s, "ac") == 0) {
            int x = 0, y = 0, h = 0, w = 0;
            scanf("%d%d%d%d%d", &index, &x, &y, &w, &h);
            v[index].imagine = crop(v[index].imagine, v[index].N, v[index].M, x, y, h, w);
            v[index].N = h;
            v[index].M = w;
        } 
        if (strcmp(s, "ae") == 0) {
            int rows = 0, cols = 0, new_R = 0, new_G = 0, new_B = 0;
            scanf("%d%d%d%d%d%d", &index, &rows, &cols, &new_R, &new_G, &new_B);
            v[index].imagine = extend(v[index].imagine, v[index].N, v[index].M, rows, cols, new_R, new_G, new_B);
            v[index].N = v[index].N + 2 * rows;
            v[index].M = v[index].M + 2 * cols;
        }
        if (strcmp(s, "ap") == 0) {
            int d1 = 0, d2 = 0, index2 = 0;
            scanf("%d", &index);
            scanf("%d%d%d", &index2, &d1, &d2);
            v[index].imagine = paste(v[index].imagine, v[index].N, v[index].M, v[index2].imagine, v[index2].N, v[index2].M, d1, d2);
        }
        if (strcmp(s, "cf") == 0) {
            int size = 0;
            scanf("%d", &size);
            float **m = (float **)malloc(size * sizeof(float *));
                for (int i = 0; i < size; i++) {
                    m[i] = (float *)malloc(size * sizeof(float));
                }
            for(int i = 0; i < size; i++) {
                for(int j = 0; j < size; j++) {
                    scanf("%f", &m[i][j]);
                    }
                } 
            nr_filtr++;  
            f[nr_filtr].filtru = m;
            f[nr_filtr].sz = size;
        }
        if (strcmp(s, "af") == 0) {
            scanf("%d", &index);
            scanf("%d", &indexf);
            v[index].imagine = apply_filter(v[index].imagine, v[index].N, v[index].M, f[indexf].filtru, f[indexf].sz);
        }
        if (strcmp(s, "df") == 0) {
            int indexf = 0;
            scanf("%d", &indexf);
            if(nr_filtr >= 0) {
            for (int i = 0; i < f[indexf].sz; i++) {
		        free(f[indexf].filtru[i]);
            }
	        free(f[indexf].filtru);
            for(int i = indexf; i < nr_filtr; i++) {
                f[i] = f[i + 1];
            }
            nr_filtr--;
            }
        }
        if (strcmp(s, "di") == 0) {
            scanf("%d", &index);
            if (nr_img >= 0) {
            for (int i = 0; i < v[index].N; i++) {
                for (int j = 0; j < v[index].M; j++) {
                    free(v[index].imagine[i][j]);
                }
		        free(v[index].imagine[i]);
            }
	        free(v[index].imagine);
            for (int i = index; i < nr_img; i++) {
                v[i] = v[i + 1];
            }
            nr_img--;
            }
        }
    } while(strcmp(s, "e") != 0);

    for (int fil = 0; fil <= nr_filtr; fil++) {
        for (int i = 0; i < f[fil].sz; i++) {
		        free(f[fil].filtru[i]);
            }
	        free(f[fil].filtru);
        f[fil].sz = 0;
    }
    for (int imgss = 0; imgss <= nr_img; imgss++) {
        for (int i = 0; i < v[imgss].N; i++) {
                for (int j = 0; j < v[imgss].M; j++) {
                    free(v[imgss].imagine[i][j]);
                }
		        free(v[imgss].imagine[i]);
            }
	        free(v[imgss].imagine);
        v[imgss].N = 0;
        v[imgss].M = 0;
    }
    return 0;
}
