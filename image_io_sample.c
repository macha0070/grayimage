/*
 * image_io_sample.c
 * 
 * Original Author: Mei KODAMA (2020.6.19)
 * Refactored for readability
 * 
 * Description:
 * This program reads a raw YUV image (UYVY format), converts it to planar YUV (4:2:2),
 * performs simple operations (copying), and writes it back to a file.
 * 
 * Specifications:
 * - Resolution: 800x400 (SX x SY)
 * - Input Format: Packed UYVY (Macroscopical pixel: [U Y V Y])
 * - Internal Format: Planar Y, U, V
 * - Output Format: Packed UYVY
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Image Dimensions
#define WIDTH  800
#define HEIGHT 400

// Planar Image Data
// rimage[0]: Y plane, rimage[1]: U (Cb) plane, rimage[2]: V (Cr) plane
// Same for oimage (output image)
unsigned char ***input_image; 
unsigned char ***output_image;

// Function Prototypes
void ReadFile8(char *filename, unsigned char ***image);
void WriteFile8(char *filename, unsigned char ***image);
unsigned char ***AllocateImage(int width, int height);

int main(int argc, char *argv[]) {
    int i, j;
    char input_filename[256];
    char output_filename[256];

    // --- Argument Check ---
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_yuv_file> <output_yuv_file>\n", argv[0]);
        fprintf(stderr, "Example: %s input.yuv output.yuv\n", argv[0]);
        exit(1);
    }

    strcpy(input_filename, argv[1]);
    strcpy(output_filename, argv[2]);

    printf("# ReadFile:  %s\n", input_filename);
    printf("# WriteFile: %s\n", output_filename);

    // --- Memory Allocation ---
    input_image  = AllocateImage(WIDTH, HEIGHT);
    output_image = AllocateImage(WIDTH, HEIGHT);

    // --- Read Image ---
    // Reads UYVY packed data and stores it as planar YUV in input_image
    ReadFile8(input_filename, input_image);

    // --- Processing Loop ---
    
    // 1. Process Luminance (Y)
    // currently just copies input to output
    for (j = 0; j < HEIGHT; j++) {
        for (i = 0; i < WIDTH; i++) {
            /* 
             * Example Thresholding Logic:
             * int threshold = 128;
             * if (input_image[0][j][i] < threshold) {
             *     output_image[0][j][i] = 0;
             * } else {
             *     output_image[0][j][i] = 255;
             * }
             */
             
            // Default: Copy pixel value
            output_image[0][j][i] = input_image[0][j][i];
        }
    }

    // 2. Process Chrominance (U/Cb and V/Cr)
    // Subsampled horizontally (4:2:2 means width is halved for chroma)
    for (j = 0; j < HEIGHT; j++) {
        for (i = 0; i < WIDTH / 2; i++) {
            // Copy U (Cb)
            output_image[1][j][i] = input_image[1][j][i];
            
            // Copy V (Cr)
            output_image[2][j][i] = input_image[2][j][i];

            /*
             * To make the image black and white (remove color), set chroma to 128 (neutral gray).
             * output_image[1][j][i] = 128;
             * output_image[2][j][i] = 128;
             */
        }
    }

    /*
     * --- Student Exercise Area: Statistics ---
     * 
     * Task 1: Calculate Average
     * Task 2: Calculate Variance
     * Task 3: Calculate Histogram
     * 
     * HINT: Iterate over the image using nested loops like above.
     * Use arrays to store sums or histograms.
     */

    // --- Write Image ---
    // Writes planar YUV data back to packed UYVY format
    WriteFile8(output_filename, output_image);

    // Free memory (optional in this simple program as OS reclaims it, but good practice)
    // (Omitted for brevity to keep it simple as per original sample)

    return 0;
}

/*
 * AllocateImage
 * Allocates a 3-plane image structure (Y, U, V).
 */
unsigned char ***AllocateImage(int width, int height) {
    int i, j;
    unsigned char ***image = (unsigned char***)malloc(sizeof(unsigned char**) * 3);
    if (image == NULL) {
        fprintf(stderr, "Memory allocation failed for image planes.\n");
        exit(1);
    }

    for (i = 0; i < 3; i++) {
        image[i] = (unsigned char**)malloc(sizeof(unsigned char*) * height);
        for (j = 0; j < height; j++) {
            image[i][j] = (unsigned char*)malloc(sizeof(unsigned char) * width);
        }
    }
    return image;
}

/*
 * ReadFile8
 * Reads 'len' bytes from 'filename' and unpacks UYVY to planar YUV.
 * Note: Assumes 800x400 image size.
 */
void ReadFile8(char *filename, unsigned char ***image) {
    FILE *fp;
    unsigned char buffer[8]; // Buffer for 4 pixels (UYVY UYVY)
    int x = 0, y = 0;
    int total_blocks = WIDTH * HEIGHT * 2 / 8; // Total 8-byte blocks to read
    int i;

    if ((fp = fopen(filename, "rb")) == NULL) {
        fprintf(stderr, "%s: no such file or directory\n", filename);
        exit(1);
    }

    // Read the file in chunks of 8 bytes (representing 4 pixels)
    for (i = 0; i < total_blocks; i++) {
        if (fread(buffer, 1, 8, fp) != 8) {
            fprintf(stderr, "read error or unexpected end of file!\n");
            exit(1);
        }

        // Unpack UYVY to Planar
        // buffer: [U0, Y0, V0, Y1, U2, Y2, V2, Y3]
        
        // Y Plane (Luminance)
        image[0][y][x]     = buffer[1]; // Y0
        image[0][y][x+1]   = buffer[3]; // Y1
        image[0][y][x+2]   = buffer[5]; // Y2
        image[0][y][x+3]   = buffer[7]; // Y3

        // U Plane (Chrominance Blue) - Subsampled
        image[1][y][x/2]   = buffer[0]; // U0
        image[1][y][x/2+1] = buffer[4]; // U2

        // V Plane (Chrominance Red) - Subsampled
        image[2][y][x/2]   = buffer[2]; // V0
        image[2][y][x/2+1] = buffer[6]; // V2

        // Update coordinates
        x += 4;
        if (x >= WIDTH) {
            x = 0;
            y++;
        }
    }

    fclose(fp);
}

/*
 * WriteFile8
 * Packs planar YUV into UYVY and writes to 'filename'.
 */
void WriteFile8(char *filename, unsigned char ***image) {
    FILE *fp;
    unsigned char buffer[8];
    int x = 0, y = 0;
    int total_blocks = WIDTH * HEIGHT * 2 / 8;
    int i;

    if ((fp = fopen(filename, "wb")) == NULL) {
        fprintf(stderr, "%s: cannot create file\n", filename);
        exit(1);
    }

    for (i = 0; i < total_blocks; i++) {
        // Pack Planar to UYVY
        
        // U0, Y0, V0, Y1
        buffer[0] = image[1][y][x/2];   // U0
        buffer[1] = image[0][y][x];     // Y0
        buffer[2] = image[2][y][x/2];   // V0
        buffer[3] = image[0][y][x+1];   // Y1
        
        // U2, Y2, V2, Y3
        buffer[4] = image[1][y][x/2+1]; // U2
        buffer[5] = image[0][y][x+2];   // Y2
        buffer[6] = image[2][y][x/2+1]; // V2
        buffer[7] = image[0][y][x+3];   // Y3

        if (fwrite(buffer, 1, 8, fp) != 8) {
            fprintf(stderr, "Write error!\n");
            exit(1);
        }

        // Update coordinates
        x += 4;
        if (x >= WIDTH) {
            x = 0;
            y++;
        }
    }

    fclose(fp);
}
