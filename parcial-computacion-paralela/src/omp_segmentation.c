#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
typedef struct {
    unsigned char r, g, b;
} Pixel;

void read_ppm_file(const char *filename, Pixel **imagen, int *width, int *height) {
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Error: No se pudo abrir el archivo %s\n", filename);
        exit(1);
    }
    char format[3];
    fscanf(fp, "%2s", format);
    
    if (format[0] != 'P' || (format[1] != '3' && format[1] != '6')) {
        printf("Error: Formato no soportado. Use PPM P3 o P6\n");
        printf("Formato detectado: %s\n", format);
        fclose(fp);
        exit(1);
    }

    int es_binario = (format[1] == '6');
    
    // Leer dimensiones y valor máximo
    char ch;
    while ((ch = fgetc(fp)) == '#') {
        while (fgetc(fp) != '\n');  // Saltar comentarios
    }
    ungetc(ch, fp);
    
    fscanf(fp, "%d %d", width, height);
    
    int max_val;
    fscanf(fp, "%d", &max_val);
    fgetc(fp);  // Consumir el último salto de línea
    
    *imagen = (Pixel *)malloc((*width) * (*height) * sizeof(Pixel));
    
    if (es_binario) {
        // Lectura binaria (P6)
        fread(*imagen, sizeof(Pixel), (*width) * (*height), fp);
    } else {
        // Lectura ASCII (P3)
        for (int i = 0; i < (*width) * (*height); i++) {
            int r, g, b;
            fscanf(fp, "%d %d %d", &r, &g, &b);
            (*imagen)[i].r = (unsigned char)r;
            (*imagen)[i].g = (unsigned char)g;
            (*imagen)[i].b = (unsigned char)b;
        }
    }
    
    fclose(fp);
    printf("  Formato: P%c (%s)\n", format[1], es_binario ? "Binario" : "ASCII");
}

void save_ppm_file(const char *filename, Pixel *imagen, int width, int height) {
    FILE *fp = fopen(filename, "wb");  // Modo binario
    if (!fp) {
        printf("Error: No se pudo crear el archivo %s\n", filename);
        exit(1);
    }
    
    // Escribir en formato P6 (binario) - más eficiente
    fprintf(fp, "P6\n");
    fprintf(fp, "%d %d\n", width, height);
    fprintf(fp, "255\n");
    
    fwrite(imagen, sizeof(Pixel), width * height, fp);
    
    fclose(fp);
}

void convert_to_gray_scale_parallel(Pixel *imagen, int width, int height) {
    // INSTRUCCIONES:
    // 1. Calcular el total de pixeles
    // 2. Usar #pragma omp parallel for para paralelizar el bucle
    // 3. Para cada pixel, calcular el promedio: (R + G + B) / 3
    // FORMULA: gris = (imagen[i].r + imagen[i].g + imagen[i].b) / 3
    // 4. Asignar ese promedio a R, G y B del pixel
    int total_pixel=(width * height);
    #pragma omp parallel for
    for(int i = 0; i <total_pixel; i++){
        char gris = (imagen[i].r + imagen[i].g + imagen[i].b) / 3;
        imagen[i].r = gris;
        imagen[i].g = gris;
        imagen[i].b = gris;
    }  
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Uso: %s <imagen_entrada.ppm> <imagen_salida.ppm>\n", argv[0]);
        return 1;
    }
    
    Pixel *imagen = NULL;
    int width, height;
    
    printf("=== PROCESAMIENTO DE IMAGEN CON OPENMP ===\n\n");
    
    // Leer imagen
    printf("Leyendo imagen: %s\n", argv[1]);
    read_ppm_file(argv[1], &imagen, &width, &height);
    printf("  Dimensiones: %dx%d pixeles\n", width, height);
    printf("  Total pixeles: %d\n\n", width * height);
    
    // Convertir a escala de grises con medición de tiempo
    printf("Convirtiendo a escala de grises...\n");
    double inicio = omp_get_wtime();
    convert_to_gray_scale_parallel(imagen, width, height);
    double fin = omp_get_wtime();
    printf("  Tiempo de ejecucion: %.6f segundos\n\n", fin - inicio);
    
    // Guardar resultado
    printf("Guardando imagen procesada: %s\n", argv[2]);
    save_ppm_file(argv[2], imagen, width, height);
    
    free(imagen);
    printf("\nProcesamiento completado exitosamente!\n");
    
    return 0;
}

