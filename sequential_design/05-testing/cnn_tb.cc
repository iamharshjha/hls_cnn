#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cnn.hh"

// =============================================================================
// Configuration
// =============================================================================
#define N 5  // Number of test images
#define DEBUG_LAYERS 1  // Set to 1 for layer debugging

// Absolute paths to data files (MODIFY THESE)
#define IMAGE_FILE "/media/harsh/b35f7a95-fe78-4299-b41d-20977c45f88a/Disk_D/new_proj/sequential_design/02-Data/in.dat"  // Full path to your in.dat
#define LABEL_FILE "/media/harsh/b35f7a95-fe78-4299-b41d-20977c45f88a/Disk_D/new_proj/sequential_design/02-Data/out.dat" // Full path to your out.dat

// =============================================================================
// Tensor Printing Utilities (Keep unchanged)
// =============================================================================
void print_3d_tensor(const char* name, data_t* tensor,
                    int rows, int cols, int chans) { /* ... */ }

void print_1d_array(const char* name, data_t* arr, int size) { /* ... */ }

// =============================================================================
// File Reading Functions (HLS-compatible)
// =============================================================================
void read_image(FILE* file, data_t img[IMG_ROWS][IMG_COLS]) {
    float pixel;
    for(int i = 0; i < IMG_ROWS; i++) {
        for(int j = 0; j < IMG_COLS; j++) {
            if(fscanf(file, "%f", &pixel) != 1) {
                printf("Error reading image data\n");
                exit(1);
            }
            img[i][j] = data_t(pixel);
        }
    }
}

int read_label(FILE* file) {
    int label;
    if(fscanf(file, "%d", &label) != 1) {
        printf("Error reading label\n");
        exit(1);
    }
    return label;
}

// =============================================================================
// Main Testbench
// =============================================================================
int main() {
    // Open data files with absolute paths
    FILE* img_file = fopen(IMAGE_FILE, "r");
    FILE* lbl_file = fopen(LABEL_FILE, "r");

    if(!img_file || !lbl_file) {
        printf("ERROR: Failed to open data files:\n");
        printf("  Image file: %s\n", IMAGE_FILE);
        printf("  Label file: %s\n", LABEL_FILE);
        printf("  Current directory: ");
        system("pwd");
        return 1;
    }

    int correct = 0;

    for(int idx = 0; idx < N; idx++) {
        data_t img[IMG_ROWS][IMG_COLS];
        data_t prediction[DIGITS];
        int expected_label;

        // Read data
        read_image(img_file, img);
        expected_label = read_label(lbl_file);

        // Run CNN
        cnn(img, prediction);

        // Get prediction
        int predicted_label = 0;
        for(int i = 1; i < DIGITS; i++) {
            if(prediction[i] > prediction[predicted_label]) {
                predicted_label = i;
            }
        }

        // Check accuracy
        if(predicted_label == expected_label) correct++;

        #if DEBUG_LAYERS
        if(idx == 0) {  // Debug first sample
            print_3d_tensor("First Image", &img[0][0], IMG_ROWS, IMG_COLS, 1);
            print_1d_array("Predictions", prediction, DIGITS);
        }
        #endif
    }

    fclose(img_file);
    fclose(lbl_file);

    printf("\nTest Results:\n");
    printf("  Correct: %d/%d\n", correct, N);
    printf("  Accuracy: %.2f%%\n", 100.0 * correct / N);

    return 0;  // Must return 0 for HLS co-sim
}
