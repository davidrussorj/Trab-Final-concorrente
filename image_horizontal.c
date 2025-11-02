// src/image_horizontal.c
// gcc src/image_horizontal.c -o image_horizontal -lpthread -O3 -Wall -Wextra
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define THRESHOLD 128

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

static long long g_contador_global = 0;
static pthread_mutex_t g_mutex_global = PTHREAD_MUTEX_INITIALIZER;

static inline int pixel_match(unsigned char p) { return p > THRESHOLD; }

static Image *carregar_imagem_fake(int w, int h) {
    Image *img = malloc(sizeof(Image));
    img->width = w;
    img->height = h;
    img->data = malloc((size_t)w * h);
    for (long long i = 0; i < (long long)w * h; i++)
        img->data[i] = (unsigned char)(rand() % 256);
    return img;
}

typedef struct {
    int id;
    Image *img;
    int y_start;
    int y_end;
} ThreadArgsH;

static void *thread_func_h(void *arg) {
    ThreadArgsH *a = arg;
    Image *img = a->img;
    long long local = 0;
    for (int y = a->y_start; y < a->y_end; y++) {
        int off = y * img->width;
        for (int x = 0; x < img->width; x++) {
            if (pixel_match(img->data[off + x])) local++;
        }
    }
    pthread_mutex_lock(&g_mutex_global);
    g_contador_global += local;
    pthread_mutex_unlock(&g_mutex_global);
    return NULL;
}

static double diff_time_ms(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 +
           (end.tv_usec - start.tv_usec) / 1000.0;
}

int main(int argc, char **argv) {
    srand(1234);
    int threads = 4;
    int W = 10000, H = 10000;
    if (argc > 1) { int v = atoi(argv[1]); if (v > 0) threads = v; }

    Image *img = carregar_imagem_fake(W, H);
    g_contador_global = 0;

    printf("=== VERSAO: CONCORRENTE – FATIAS HORIZONTAIS ===\n");
    printf("Imagem %dx%d | threads=%d\n", W, H, threads);

    pthread_t *ths = malloc((size_t)threads * sizeof(pthread_t));
    ThreadArgsH *args = malloc((size_t)threads * sizeof(ThreadArgsH));

    int linhas_base = H / threads;
    int resto = H % threads;
    int y = 0;

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);

    for (int i = 0; i < threads; i++) {
        int ini = y;
        int fim = ini + linhas_base + (i == threads - 1 ? resto : 0);
        args[i].id = i;
        args[i].img = img;
        args[i].y_start = ini;
        args[i].y_end = fim;
        pthread_create(&ths[i], NULL, thread_func_h, &args[i]);
        y = fim;
    }

    for (int i = 0; i < threads; i++)
        pthread_join(ths[i], NULL);

    gettimeofday(&t2, NULL);
    double ms = diff_time_ms(t1, t2);

    printf("[HORIZONTAL] Contador final = %lld\n", g_contador_global);
    printf("[HORIZONTAL] Tempo total: %.3f ms (%.6f s)\n", ms, ms/1000.0);

    free(ths); free(args); free(img->data); free(img);
    return 0;
}
