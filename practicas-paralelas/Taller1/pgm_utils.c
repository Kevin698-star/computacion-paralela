#include "pgm.utils.h"

// Helper function to skip comments and whitespace in the PGM header
void ignoreComments(FILE* fp) {
    int ch;
    char line[1024];
    
    // Ignore whitespace (spaces, tabs, newlines)
    while ((ch = fgetc(fp)) != EOF && (ch == '\n' || ch == '\r' || ch == ' ' || ch == '\t')) {}
    
    if (ch == '#') {
        fgets(line, sizeof(line), fp); // Read and discard the comment line
        ignoreComments(fp); // Recursively call to handle multiple comment lines
    } else {
        ungetc(ch, fp); // Put the non-comment character back
    }
}

// --- Utility Functions Implementation ---

PGMImage* readPGM(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) { return NULL; } // File opening failed

    PGMImage* img = (PGMImage*)malloc(sizeof(PGMImage));
    char magic[3];
    fgets(magic, 3, fp); // Read the magic number (should be "P2")

    if (strcmp(magic, "P2") != 0) {
        fprintf(stderr, "Error: Not a P2 PGM file: %s\n", filename);
        fclose(fp); free(img); return NULL;
    }

    ignoreComments(fp);
    fscanf(fp, "%d %d", &img->width, &img->height);
    ignoreComments(fp);
    fscanf(fp, "%d", &img->max_val);
    ignoreComments(fp);

    int size = img->width * img->height;
    img->data = (unsigned char*)malloc(size * sizeof(unsigned char));

    // Read pixel data
    for (int i = 0; i < size; i++) {
        int pixel_val;
        if (fscanf(fp, "%d", &pixel_val) != 1) {
             fprintf(stderr, "Error: Corrupted PGM file: %s\n", filename);
             fclose(fp); freePGM(img); return NULL;
        }
        img->data[i] = (unsigned char)pixel_val;
    }
    fclose(fp);
    return img;
}

void writePGM(const char* filename, const PGMImage* image) {
    FILE* fp = fopen(filename, "w");
    if (!fp) { return; }

    // Write PGM header
    fprintf(fp, "P2\n# Created by C + OpenMP Project\n%d %d\n%d\n", 
            image->width, image->height, image->max_val);
            
    int size = image->width * image->height;
    // Write pixel data
    for (int i = 0; i < size; i++) {
        fprintf(fp, "%d ", image->data[i]);
        if ((i + 1) % 17 == 0) { fprintf(fp, "\n"); } // Format for readability
    }
    fprintf(fp, "\n");
    fclose(fp);
}

void freePGM(PGMImage* image) {
    if (image) {
        if (image->data) free(image->data); // Free the large pixel array
        free(image); // Free the container struct itself
    }
}

PGMImage* copyPGM(const PGMImage* img) {
    PGMImage* new_img = (PGMImage*)malloc(sizeof(PGMImage));
    *new_img = *img; // Copy metadata (width, height, max_val)
    int size = img->width * img->height;
    new_img->data = (unsigned char*)malloc(size * sizeof(unsigned char));
    memcpy(new_img->data, img->data, size * sizeof(unsigned char)); // Copy all pixels
    return new_img;
}

// --- Algorithm Implementation ---

/**
 * (Subtopic 1)
 * Loops through all pixels and uses the pixel's value (0-255)
 * as an index to increment a counter in the histogram array.
 */
void getHistogram(const PGMImage* img, unsigned long* histogram) {
    int size = img->width * img->height;
    // Reset histogram array to all zeros
    memset(histogram, 0, 256 * sizeof(unsigned long));
    
    for (int i = 0; i < size; i++) {
        histogram[img->data[i]]++; // Increment the counter for that gray level
    }
}

/**
 * (Subtopic 2)
 * Loops through all pixels, adds the shift value, and "clamps"
 * the result between 0 and 255 to prevent overflow/underflow.
 */
PGMImage* applyShift(const PGMImage* img, int shift_value) {
    PGMImage* new_img = copyPGM(img);
    int size = new_img->width * new_img->height;
    
    for (int i = 0; i < size; i++) {
        int new_value = (int)img->data[i] + shift_value;
        // Clamping logic
        if (new_value > 255) new_value = 255;
        if (new_value < 0) new_value = 0;
        new_img->data[i] = (unsigned char)new_value;
    }
    return new_img;
}

/**
 * (Subtopic 3)
 * 1. Finds the darkest (min_in) and brightest (max_in) pixels.
 * 2. Applies a linear formula to "stretch" the range (min_in..max_in)
 * to the new target range (min_out..max_out).
 */
PGMImage* applyContrastStretch(const PGMImage* img, int min_out, int max_out) {
    PGMImage* new_img = copyPGM(img);
    int size = new_img->width * new_img->height;
    unsigned char min_in = 255, max_in = 0;

    // 1. Find min and max
    for (int i = 0; i < size; i++) {
        if (img->data[i] < min_in) min_in = img->data[i];
        if (img->data[i] > max_in) max_in = img->data[i];
    }
    
    int range_in = max_in - min_in;
    int range_out = max_out - min_out;

    if (range_in == 0) return new_img; // Avoid division by zero (solid color image)

    // 2. Apply stretch formula to all pixels
    for (int i = 0; i < size; i++) {
        // Formula: p_out = (p_in - min_in) * (range_out / range_in) + min_out
        int p_out = (int)(((float)(img->data[i] - min_in) / range_in) * range_out + min_out);
        
        if (p_out > 255) p_out = 255;
        if (p_out < 0) p_out = 0;
        new_img->data[i] = (unsigned char)p_out;
    }
    return new_img;
}

/**
 * (Subtopic 4)
 * 1. Calculate Histogram (counts).
 * 2. Calculate Cumulative Distribution Function (CDF) (running total).
 * 3. Create a Look-Up Table (LUT) using the equalization formula.
 * 4. Map all pixels to their new values using the LUT.
 */
PGMImage* applyHistogramEqualization(const PGMImage* img) {
    PGMImage* new_img = copyPGM(img);
    int size = new_img->width * new_img->height;

    // Step 1: Calculate Histogram
    unsigned long histogram[256];
    getHistogram(img, histogram);

    // Step 2: Calculate CDF (Cumulative Distribution Function)
    unsigned long cdf[256];
    cdf[0] = histogram[0];
    for (int i = 1; i < 256; i++) {
        cdf[i] = cdf[i - 1] + histogram[i];
    }

    // Find the first non-zero CDF value (cdf_min)
    unsigned long cdf_min = 0;
    for (int i = 0; i < 256; i++) {
        if (cdf[i] > 0) {
            cdf_min = cdf[i];
            break;
        }
    }
    
    // Denominator for the formula
    float denominator = (float)(size - cdf_min);
    if(denominator == 0) return new_img; // Avoid division by zero

    // Step 3: Create Look-Up Table (LUT)
    unsigned char lut[256];
    for (int i = 0; i < 256; i++) {
        // Equalization formula
        float num = (float)(cdf[i] - cdf_min);
        int new_val = (int)roundf((num / denominator) * 255.0f);
        lut[i] = (unsigned char)new_val;
    }

    // Step 4: Map the image using the LUT
    for (int i = 0; i < size; i++) {
        new_img->data[i] = lut[img->data[i]]; // Each pixel is replaced by its value in the LUT
    }
    return new_img;
}