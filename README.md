# Processamento de imagens com pthreads – 5 versões

Este repositório mostra **5 abordagens** diferentes para o MESMO problema: contar pixels > 128 em uma imagem sintética.

1. `image_sequencial.c` – baseline
2. `image_horizontal.c` – divisão em fatias horizontais
3. `image_vertical.c` – divisão em fatias verticais
4. `image_tiling_static.c` – divisão em blocos 2D com **atribuição estática**
5. `image_tiling_dynamic.c` – divisão em blocos 2D com **atribuição dinâmica** (pool de threads)

Todas usam `srand(1234);` para gerar a MESMA imagem, permitindo comparar tempos e contadores.

## Compilar

```bash
gcc src/image_sequencial.c     -o image_sequencial     -O3 -Wall -Wextra
gcc src/image_horizontal.c     -o image_horizontal     -lpthread -O3 -Wall -Wextra
gcc src/image_vertical.c       -o image_vertical       -lpthread -O3 -Wall -Wextra
gcc src/image_tiling_static.c  -o image_tiling_static  -lpthread -O3 -Wall -Wextra
gcc src/image_tiling_dynamic.c -o image_tiling_dynamic -lpthread -O3 -Wall -Wextra
```

## Rodar

```bash
./image_sequencial

./image_horizontal 4
./image_vertical 4

./image_tiling_static 4 64 64
./image_tiling_dynamic 4 64 64
```

- 1º argumento = número de threads
- 2º e 3º argumentos (tiling) = tamanho do bloco

## O que cada uma demonstra

- **Horizontal / Vertical**: particionamento 1D (linhas vs colunas)
- **Tiling estático**: particionamento 2D com distribuição fixa → menos overhead
- **Tiling dinâmico**: particionamento 2D com distribuição dinâmica → melhor balanceamento

Gerado em 2025-11-02T20:42:55
