#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h> 
#include <omp.h>      // <-- This is the OpenMP library!
#include "pgm.utils.h" 

//  Global Configuration
#define MAX_FILENAMES 2000   // Max images our program can handle
#define MAX_FILENAME_LEN 512 // Max length of a file path
char filenames[MAX_FILENAMES][MAX_FILENAME_LEN];
int num_images = 0; // Total images loaded

/**
 * @brief Loads the file paths from our index file into the global 'filenames' array.
 */
void load_file_list(const char* list_filename) {
    FILE* fp = fopen(list_filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Fatal Error: Could not open %s\n", list_filename);
        exit(1);
    }
    // Read each line from the file
    while (num_images < MAX_FILENAMES && 
           fgets(filenames[num_images], MAX_FILENAME_LEN, fp)) {
        
        // Remove the newline character ('\n') from the end of the string
        filenames[num_images][strcspn(filenames[num_images], "\r\n")] = 0;
        
        if (strlen(filenames[num_images]) > 0) { // Ignore empty lines
            num_images++;
        }
    }
    fclose(fp);
    printf("Info: Loaded %d PGM filenames.\n", num_images);
}

//  MAIN PROGRAM 
int main() {
    
    //  Load all filenames from our index
    load_file_list("lista_de_archivos.txt");
    if (num_images == 0) {
        printf("Error: No images found. Did you run Phase 2?\n");
        return 1;
    }

    //  Create output directories (system() calls a terminal command)
    system("mkdir salida_secuencial");
    system("mkdir salida_paralela");

    printf("\n===================================================\n");
    printf("   OpenMP Speed Test: Sequential vs. Parallel\n");
    printf("   Processing %d images from the dataset\n", num_images);
    printf("===================================================\n\n");

    
    // SEQUENTIAL TEST (One core)
   
    printf("Starting SEQUENTIAL test...\n");
    double start_sec = omp_get_wtime(); // Get start time

    for (int i = 0; i < num_images; i++) {
        PGMImage* img = readPGM(filenames[i]); 
        if (img == NULL) { continue; } // Skip if image fails to read

        //  SELECT THE ALGORITHM TO TEST 
        // (Comment out the one you are not using)
        
        PGMImage* img_out = applyHistogramEqualization(img); 
        // PGMImage* img_out = applyContrastStretch(img, 0, 255);

        // Save the result
        char output_name_sec[MAX_FILENAME_LEN + 30];
        sprintf(output_name_sec, "salida_secuencial/sec_%04d.pgm", i);
        writePGM(output_name_sec, img_out);

        // Free memory for this loop
        freePGM(img);
        freePGM(img_out);
    }
    
    double end_sec = omp_get_wtime(); // Get end time
    double tiempo_secuencial = end_sec - start_sec;
    printf("SEQUENTIAL test finished! Time: %f seconds\n", tiempo_secuencial);

   
    //      PARALLEL TEST (All cores)
    
    printf("\nStarting PARALLEL test (with OpenMP)...\n");
    double start_par = omp_get_wtime(); // Get start time

    // ¡¡THE MAGIC LINE!!
    // This pragma tells OpenMP to split the 'for' loop
    // tasks among all available CPU cores.
    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < num_images; i++) {
        
        // Note: All variables declared *inside* this loop
        // are "private" to each thread, which is safe.
        
        PGMImage* img_par = readPGM(filenames[i]); 
        if (img_par != NULL) {
            
            // --- Run the same algorithm ---
            PGMImage* img_out_par = applyHistogramEqualization(img_par);
            // PGMImage* img_out_par = applyContrastStretch(img_par, 0, 255);

            // Save the result
            char output_name_par[MAX_FILENAME_LEN + 30];
            sprintf(output_name_par, "salida_paralela/par_%04d.pgm", i);
            writePGM(output_name_par, img_out_par);

            // Free memory for this thread's loop
            freePGM(img_par);
            freePGM(img_out_par);
        }
    }
    
    double end_par = omp_get_wtime(); // Get end time
    double tiempo_paralelo = end_par - start_par;
    printf("PARALLEL test finished! Time: %f seconds\n", tiempo_paralelo);

   
    //     FINAL RESULTS
 
    printf("\n--- Final Results ---\n");
    printf("Sequential Time: %f sec\n", tiempo_secuencial);
    printf("Parallel Time:   %f sec\n", tiempo_paralelo);
    printf("\nSpeedup: %.2fx faster!\n", (tiempo_secuencial / tiempo_paralelo));

    return 0;
}