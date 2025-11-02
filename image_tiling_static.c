// src/image_tiling_static.c
// gcc src/image_tiling_static.c -o image_tiling_static -lpthread -O3 -Wall -Wextra
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

long long g_contador_global = 0;
pthread_mutex_t g_mutex_global = PTHREAD_MUTEX_INITIALIZER;

int pixel_match(unsigned char px) { return px > 128; }

Image *carregar_imagem_fake(int w, int h) {
    Image *img = malloc(sizeof(Image));
    img->width = w;
    img->height = h;
    img->data = malloc((size_t)w * h);
    for (int i = 0; i < w * h; i++)
        img->data[i] = rand() % 256;
    return img;
}

/* processa 1 bloco */
void processar_bloco(Image *img, int bx, int by, int bw, int bh, int n_blocos_x, long long *local) {
    (void)n_blocos_x;
    int x_ini = bx * bw, y_ini = by * bh;
    int x_fim = x_ini + bw, y_fim = y_ini + bh;
    if (x_fim > img->width)  x_fim = img->width;
    if (y_fim > img->height) y_fim = img->height;
    for (int y = y_ini; y < y_fim; y++) {
        int off = y * img->width;
        for (int x = x_ini; x < x_fim; x++)
            if (pixel_match(img->data[off + x])) (*local)++;
    }
}

typedef struct {
    int thread_id;
    Image *img;
    int bloco_ini, bloco_fim;
    int bw, bh, n_blocos_x;
} ThreadArgsStatic;

void *thread_func_static(void *arg) {
    ThreadArgsStatic *a = arg;
    long long local = 0;
    for (int b = a->bloco_ini; b < a->bloco_fim; b++) {
        int by = b / a->n_blocos_x;
        int bx = b % a->n_blocos_x;
        processar_bloco(a->img, bx, by, a->bw, a->bh, a->n_blocos_x, &local);
    }
    pthread_mutex_lock(&g_mutex_global);
    g_contador_global += local;
    pthread_mutex_unlock(&g_mutex_global);
    return NULL;
}

double diff_time(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 +
           (end.tv_usec - start.tv_usec) / 1000.0;
}

int main(int argc, char **argv) {
    srand(1234);

    int n_threads = 4, bw = 64, bh = 64;
    int W = 10000, H = 10000;

    if (argc > 1) n_threads = atoi(argv[1]);
    if (argc > 2) bw = atoi(argv[2]);
    if (argc > 3) bh = atoi(argv[3]);

    Image *img = carregar_imagem_fake(W, H);
    g_contador_global = 0;

    int nbx = (img->width + bw - 1) / bw;
    int nby = (img->height + bh - 1) / bh;
    int total_blocos = nbx * nby;

    printf("=== VERSAO: TILING ESTATICO (BLOCOS FIXOS) ===\n");
    printf("Imagem %dx%d | threads=%d | bloco=%dx%d | total_blocos=%d\n",
           W, H, n_threads, bw, bh, total_blocos);

    pthread_t ths[n_threads];
    ThreadArgsStatic args[n_threads];

    int base = total_blocos / n_threads;
    int resto = total_blocos % n_threads;
    int cur = 0;

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);

    for (int i = 0; i < n_threads; i++) {
        int ini = cur;
        int fim = ini + base + (i == n_threads - 1 ? resto : 0);
        args[i].thread_id = i;
        args[i].img = img;
        args[i].bloco_ini = ini;
        args[i].bloco_fim = fim;
        args[i].bw = bw;
        args[i].bh = bh;
        args[i].n_blocos_x = nbx;
        pthread_create(&ths[i], NULL, thread_func_static, &args[i]);
        cur = fim;
    }

    for (int i = 0; i < n_threads; i++)
        pthread_join(ths[i], NULL);

    gettimeofday(&t2, NULL);
    double ms = diff_time(t1, t2);

    printf("[TILING ESTATICO] Contador final = %lld\n", g_contador_global);
    printf("[TILING ESTATICO] Tempo total: %.3f ms (%.6f s)\n", ms, ms/1000.0);

    free(img->data); free(img);
    return 0;
}
