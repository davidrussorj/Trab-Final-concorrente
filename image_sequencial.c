// src/image_sequencial.c
// gcc src/image_sequencial.c -o image_sequencial -O3 -Wall -Wextra
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

long long g_contador_global = 0;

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

void versao_sequencial(Image *img) {
    long long local = 0;
    for (int y = 0; y < img->height; y++) {
        int off = y * img->width;
        for (int x = 0; x < img->width; x++) {
            if (pixel_match(img->data[off + x])) local++;
        }
    }
    g_contador_global = local;
}

double diff_time_ms(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 +
           (end.tv_usec - start.tv_usec) / 1000.0;
}

int main(int argc, char **argv) {
    srand(1234);
    int W = 10000, H = 10000;
    if (argc > 1) { int v = atoi(argv[1]); if (v > 0) W = v; }
    if (argc > 2) { int v = atoi(argv[2]); if (v > 0) H = v; }

    Image *img = carregar_imagem_fake(W, H);
    g_contador_global = 0;

    printf("=== VERSAO: SEQUENCIAL (SEM BLOCO) ===\n");
    printf("Imagem %dx%d\n", W, H);

    struct timeval t1, t2;
    gettimeofday(&t1, NULL);
    versao_sequencial(img);
    gettimeofday(&t2, NULL);

    double ms = diff_time_ms(t1, t2);
    printf("[SEQUENCIAL] Contador final = %lld\n", g_contador_global);
    printf("[SEQUENCIAL] Tempo total: %.3f ms (%.6f s)\n", ms, ms/1000.0);

    free(img->data); free(img);
    return 0;
}
