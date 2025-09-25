#include <stdio.h>
#include <stdlib.h>
#define maxx 255
#define kmax 3
#define dublaj 2
int ***flip_horizontal (int ***image, int N, int M) {
	int aux = 0;
	for (int i = 0; i < N; i++)
		for (int j = 0; j < M / dublaj; j++) {
			for (int k = 0; k < kmax; k++) {
				aux = image[i][j][k];
				image[i][j][k] = image[i][M - j - 1][k];
				image[i][M - j - 1][k] = aux;
			}
		}
	return image;
}

int ***rotate_left (int ***image, int N, int M) {
	int ***m = (int ***)malloc(M * sizeof(int **));
    for (int i = 0; i < M; i++) {
        m[i] = (int **)malloc(N * sizeof(int *));
        for (int j = 0; j < N; j++) {
            m[i][j] = (int *)malloc(kmax * sizeof(int));
        }
    }
	for (int i = 0; i < N; i++)
		for (int j = 0; j < M; j++) {
			for (int k = 0; k < kmax; k++) {
				m[j][i][k] = image[i][M - j - 1][k];
			}
		}
	for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            free(image[i][j]);
        }
		free(image[i]);
    }
	free(image);		
	return m;
}

int ***crop (int ***image, int N, int M, int x, int y, int h, int w) {
	int ***m = (int ***)malloc(N * sizeof(int **));
    for (int i = 0; i < h; i++) {
        m[i] = (int **)malloc(M * sizeof(int *));
        for (int j = 0; j < w; j++) {
            m[i][j] = (int *)malloc(kmax * sizeof(int));
        }
    }
	for (int i = y; i < (h + y) && i < N; i++) {
		for (int j = x; j < (w + x) && j < M; j++) {
			for (int k = 0; k < kmax; k++){
				m[i - y][j - x][k] = image[i][j][k];
			}	
		}
	}
	for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            free(image[i][j]);
        }
		free(image[i]);
    }
	free(image);
	return m;
}

int ***extend (int ***image, int N, int M, int rows, int cols, int new_R, int new_G, int new_B) {
	int ***m = (int ***)malloc((N + dublaj * rows) * sizeof(int **));
    for (int i = 0; i < N + dublaj * rows; i++) {
        m[i] = (int **)malloc((M + dublaj * cols) * sizeof(int *));
        for (int j = 0; j < M + dublaj * cols; j++) {
            m[i][j] = (int *)malloc(kmax * sizeof(int));
        }
    }
	for (int i = 0; i < N + dublaj * rows; i++) {
		for (int j = 0; j < M + dublaj * cols; j++) {
			m[i][j][0] = new_R;
			m[i][j][1] = new_G;
			m[i][j][2] = new_B;	
		}
	}
	for (int i = 0; i < N; i++)
		for (int j = 0; j < M; j++) {
			for (int k = 0; k < kmax; k++) {
				m[i + rows][j + cols][k] = image[i][j][k];
			}
		}
	for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            free(image[i][j]);
        }
		free(image[i]);
    }
	free(image);
	return m;
}

int ***paste (int ***image_dst, int N_dst, int M_dst, int ***image_src, int N_src, int M_src, int x, int y) {
	int ***m = (int ***)malloc(N_dst * sizeof(int **));
    for (int i = 0; i < N_dst; i++) {
        m[i] = (int **)malloc(M_dst * sizeof(int *));
        for (int j = 0; j < M_dst; j++) {
            m[i][j] = (int *)malloc(kmax * sizeof(int));
        }
    }
	for (int i = 0; i < N_dst; i++)
		for (int j = 0; j < M_dst; j++)
			for (int k = 0; k < kmax; k++) {
				m[i][j][k] = image_dst[i][j][k];
			}
	for (int i = 0; i < N_src && i + y < N_dst; i++)
		for (int j = 0; j < M_src && j + x < M_dst; j++)
			for (int k = 0; k < kmax; k++) {
				m[i + y][j + x][k] = image_src[i][j][k];
			}
	for (int i = 0; i < N_dst; i++) {
        for (int j = 0; j < M_dst; j++) {
            free(image_dst[i][j]);
        }
		free(image_dst[i]);
    }
	free(image_dst);			
	return m;
}

int ***apply_filter (int ***image, int N, int M, float **filter, int filter_size) {
	int centru = 0, coordx = 0, coordy = 0, aux = 0;
	float suma = 0;
	centru = filter_size / dublaj;
	int ***m = (int ***)malloc(N * sizeof(int **));
    for (int i = 0; i < N; i++) {
        m[i] = (int **)malloc(M * sizeof(int *));
        for (int j = 0; j < M; j++) {
            m[i][j] = (int *)malloc(kmax * sizeof(int));
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            for (int k = 0; k < kmax; k++) {
                suma = 0;
                for (int fx = 0; fx < filter_size; fx++) {
                    for (int fy = 0; fy < filter_size; fy++) {
                        coordx = i - centru + fx;
                        coordy = j - centru + fy;
                        if (coordx >= 0 && coordx < N && coordy >= 0 && coordy < M) {
                            suma += (float)image[coordx][coordy][k] * filter[fx][fy];
                        }
                    }
                }
                aux = (int)suma;
                if (aux < 0){ 
					aux = 0;
				}
				else
				if (aux > maxx){
					aux = maxx;
				}
                m[i][j][k] = aux;
            }
        }
    }
	for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            free(image[i][j]);
        }
		free(image[i]);
    }
	free(image);
    return m;
}
