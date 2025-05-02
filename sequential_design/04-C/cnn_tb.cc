#include <stdio.h>
#include <stdlib.h>
#include "cnn.hh"

#define N 10

// Function to read the i-th image from a dataset file
void read_image(const char* filename, int index, data_t img[IMG_ROWS][IMG_COLS]) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file '%s'. Ensure it exists.\n", filename);
        exit(1);
    }

    float pixel;
    int skip = index * IMG_ROWS * IMG_COLS;
    for (int i = 0; i < skip; i++) fscanf(file, "%f", &pixel); // Skip previous images

    for (int i = 0; i < IMG_ROWS; i++) {
        for (int j = 0; j < IMG_COLS; j++) {
            if (fscanf(file, "%f", &pixel) != 1) {
                fclose(file);
                printf("Error: '%s' must contain %d floats per image (%dx%d)\n",
                       filename, IMG_ROWS * IMG_COLS, IMG_ROWS, IMG_COLS);
                exit(1);
            }
            img[i][j] = data_t(pixel);
        }
    }

    fclose(file);
}

// Function to read the i-th label from a dataset file
int read_label(const char* filename, int index) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file '%s'. Ensure it exists.\n", filename);
        exit(1);
    }

    int label;
    for (int i = 0; i <= index; i++) {
        if (fscanf(file, "%d", &label) != 1) {
            fclose(file);
            printf("Error: '%s' must contain at least %d integer labels\n", filename, index + 1);
            exit(1);
        }
    }

    fclose(file);
    return label;
}

int main(int argc, char* argv[]) {
    const char* image_file;
    const char* label_file;

    if (argc != 3) {
        image_file = "/media/harsh/b35f7a95-fe78-4299-b41d-20977c45f88a/Disk_D/new_proj/sequential_design/02-Data/in.dat";
        label_file = "/media/harsh/b35f7a95-fe78-4299-b41d-20977c45f88a/Disk_D/new_proj/sequential_design/02-Data/out.dat";
        printf("No command-line arguments provided. Using default:\n");
        printf("Image file: %s\nLabel file: %s\n", image_file, label_file);
    } else {
        image_file = argv[1];
        label_file = argv[2];
    }

    int correct = 0;

    for (int idx = 0; idx < N; idx++) {
        data_t img[IMG_ROWS][IMG_COLS];
        data_t prediction[DIGITS];

        read_image(image_file, idx, img);
        int expected = read_label(label_file, idx);

        cnn(img, prediction);

        float float_pred[DIGITS];
        for (int i = 0; i < DIGITS; i++) {
            float_pred[i] = prediction[i].to_float();
        }

        int predicted = 0;
        for (int i = 1; i < DIGITS; i++) {
            if (float_pred[i] > float_pred[predicted]) predicted = i;
        }

        printf("Image %d --> Expected: %d | Predicted: %d (Confidence: %.4f)\n",
               idx, expected, predicted, float_pred[predicted]);

        if (predicted == expected) correct++;
    }

    printf("\nCorrect predictions: %d / %d (%.2f%%)\n", correct, N, (correct * 100.0) / N);

    return 0;
}
