// ===============================================================
// filtrado_dataset.c
// Filtrado en el dominio de la frecuencia con dataset (versión paralela)
// Autor: Kevin
// ===============================================================

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>


#define WIDTH 512
#define HEIGHT 512
#define D0 60

typedef struct {
    unsigned char r, g, b;
} Pixel;

void filtro_paso_bajo(Pixel **img, Pixel **out) {
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;
    #pragma omp parallel for collapse(2)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double dist = sqrt(pow(x - cx, 2) + pow(y - cy, 2));
            double H = (dist <= D0) ? 1.0 : 0.0;
            out[y][x].r = img[y][x].r * H;
            out[y][x].g = img[y][x].g * H;
            out[y][x].b = img[y][x].b * H;
        }
    }
}

void filtro_paso_alto(Pixel **img, Pixel **out) {
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;
    #pragma omp parallel for collapse(2)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double dist = sqrt(pow(x - cx, 2) + pow(y - cy, 2));
            double H = (dist > D0) ? 1.0 : 0.0;
            out[y][x].r = img[y][x].r * H;
            out[y][x].g = img[y][x].g * H;
            out[y][x].b = img[y][x].b * H;
        }
    }
}

int main() {
    FILE *f = fopen("salida.txt", "w");
    if (!f) {
        printf("Error al crear salida.txt\n");
        return 1;
    }

    //Simulación: procesar N imágenes
    int num_imagenes = 10;
    fprintf(f, "=== FILTRADO EN EL DOMINIO DE LA FRECUENCIA (DATASET) ===\n");
    fprintf(f, "Número de imágenes: %d\n", num_imagenes);
    fprintf(f, "Tamaño: %dx%d px\n\n", WIDTH, HEIGHT);

    double tiempo_total_bajo = 0.0, tiempo_total_alto = 0.0;

    for (int i = 1; i <= num_imagenes; i++) {
        Pixel **img = malloc(HEIGHT * sizeof(Pixel *));
        Pixel **out_low = malloc(HEIGHT * sizeof(Pixel *));
        Pixel **out_high = malloc(HEIGHT * sizeof(Pixel *));
        for (int j = 0; j < HEIGHT; j++) {
            img[j] = malloc(WIDTH * sizeof(Pixel));
            out_low[j] = malloc(WIDTH * sizeof(Pixel));
            out_high[j] = malloc(WIDTH * sizeof(Pixel));
        }

        // Rellenar con datos simulados
        for (int y = 0; y < HEIGHT; y++)
            for (int x = 0; x < WIDTH; x++) {
                img[y][x].r = rand() % 256;
                img[y][x].g = rand() % 256;
                img[y][x].b = rand() % 256;
            }

        double t1 = omp_get_wtime();
        filtro_paso_bajo(img, out_low);
        double t2 = omp_get_wtime();
        filtro_paso_alto(img, out_high);
        double t3 = omp_get_wtime();

        tiempo_total_bajo += (t2 - t1);
        tiempo_total_alto += (t3 - t2);

        fprintf(f, "Imagen %d: Paso Bajo %.6f s | Paso Alto %.6f s\n",
                i, (t2 - t1), (t3 - t2));

        for (int j = 0; j < HEIGHT; j++) {
            free(img[j]);
            free(out_low[j]);
            free(out_high[j]);
        }
        free(img);
        free(out_low);
        free(out_high);
    }

    fprintf(f, "\nTiempo promedio Paso Bajo: %.6f s\n", tiempo_total_bajo / num_imagenes);
    fprintf(f, "Tiempo promedio Paso Alto: %.6f s\n", tiempo_total_alto / num_imagenes);
    fprintf(f, "Procesamiento total: %.6f s\n", tiempo_total_bajo + tiempo_total_alto);

    fclose(f);
    printf("Procesamiento del dataset completado.\nResultados guardados en salida.txt\n");
    return 0;
}
