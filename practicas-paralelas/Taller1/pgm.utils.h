/*
 * PGM_UTILS.H
 *
 * This is our main toolkit for handling PGM images.
 * load 'em, save 'em, free 'em, and apply cool filters.
 *
 * The actual work (the "how") is in a separate .c file.
 */

#ifndef PGM_UTILS_H
#define PGM_UTILS_H

#include <stdio.h>   // For file stuff (fopen, fclose, etc.)
#include <stdlib.h>  // For memory handling (malloc, free)
#include <string.h>  // For fast memory copying (memcpy)
#include <math.h>    // For math functions (like roundf in equalization)

/**
 * @struct PGMImage
 * @brief Our main "box" for holding an image in RAM.
 */
typedef struct {
    int width;    // How wide is it?
    int height;   // How tall is it?
    int max_val;  // The "whitest" value (usually 255)
    unsigned char* data; // The most important part! A pointer to the raw pixel data.
} PGMImage;


//  Core Management Functions 

/**
 * @brief Reads a PGM file from disk and "inflates" it into our struct.
 * @return A pointer to the new image. (CRITICAL: Returns NULL if it fails!)
 */
PGMImage* readPGM(const char* filename);

/**
 * @brief The "Save" button. Takes an image from memory and writes it to a file.
 */
void writePGM(const char* filename, const PGMImage* image);

/**
 * @brief Our garbage collector! 
 * Call this to free all memory used by an image (both the data and the struct).
 * VITAL to prevent memory leaks!
 */
void freePGM(PGMImage* image);

/**
 * @brief The "Clone" button. Creates an exact deep copy of an image.
 * @return A pointer to the new, separate copy.
 */
PGMImage* copyPGM(const PGMImage* img);


//  Image Enhancement Algorithms 

/**
 * @brief Counts all the pixels (0s, 1s, 2s... 255s) in an image.
 * @param histogram A 256-long array YOU provide, which this function will fill up.
 */
void getHistogram(const PGMImage* img, unsigned long* histogram);

/**
 * @brief The "Brightness" slider. Makes the image lighter or darker.
 * @param shift_value Value to add (can be negative) to every single pixel.
 * @return A pointer to a BRAND NEW image with the shift applied.
 */
PGMImage* applyShift(const PGMImage* img, int shift_value);

/**
 * @brief "Stretches" the contrast to make washed-out images pop.
 * @param min_out The new target "black" (e.g., 0).
 * @param max_out The new target "white" (e.g., 255).
 * @return A pointer to a BRAND NEW image with the contrast stretched.
 */
PGMImage* applyContrastStretch(const PGMImage* img, int min_out, int max_out);

/**
 * @brief The "Auto-Fix" magic. Redistributes pixel values to reveal hidden details.
 * This is great for images that are too dark or too bright.
 * @return A pointer to a BRAND NEW, equalized image.
 */
PGMImage* applyHistogramEqualization(const PGMImage* img);

#endif //PGM_UTILS_H