#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cfloat>
#include <numeric>
#include <iomanip>

using namespace std;
using Image3D = vector<vector<vector<float>>>;

#include "weights.h" // Make sure this matches your model!

class MNIST_CNN {
public:
    vector<float> predict(const Image3D& input) {
        auto conv_out = depthwise_sep_conv(input);
        relu(conv_out);
        auto pooled = max_pooling(conv_out);
        auto flat = flatten(pooled);
        auto logits = dense(flat);
        return softmax(logits);
    }

private:
    Image3D depthwise_sep_conv(const Image3D& input) {
        const int pad = 3;
        auto padded = pad_input(input, pad);

        Image3D depthwise(28, vector<vector<float>>(28, vector<float>(1, 0.0f)));
        for(int y = 0; y < 28; ++y) {
            for(int x = 0; x < 28; ++x) {
                float sum = 0.0f;
                for(int dy = 0; dy < 7; ++dy) {
                    for(int dx = 0; dx < 7; ++dx) {
                        int py = y + dy - pad;
                        int px = x + dx - pad;
                        if(py >= 0 && py < 34 && px >= 0 && px < 34) {
                            sum += padded[py][px][0] * depthwise_kernel[dx][dy][0][0];
                        }
                    }
                }
                depthwise[y][x][0] = sum;
            }
        }

        Image3D output(28, vector<vector<float>>(28, vector<float>(4, 0.0f)));
        for(int y = 0; y < 28; ++y) {
            for(int x = 0; x < 28; ++x) {
                for(int oc = 0; oc < 4; ++oc) {
                    output[y][x][oc] = depthwise[y][x][0] * pointwise_kernel[0][0][0][oc] + conv_biases[oc];
                }
            }
        }
        return output;
    }

    Image3D pad_input(const Image3D& image, int pad_size) {
        int h = image.size(), w = image[0].size(), c = image[0][0].size();
        Image3D padded(h + 2*pad_size, vector<vector<float>>(w + 2*pad_size, vector<float>(c, 0.0f)));
        for(int y = 0; y < h; ++y)
            for(int x = 0; x < w; ++x)
                padded[y+pad_size][x+pad_size] = image[y][x];
        return padded;
    }

    void relu(Image3D& image) {
        for(auto& row : image)
            for(auto& col : row)
                for(auto& val : col)
                    val = max(0.0f, val);
    }

    Image3D max_pooling(const Image3D& input) {
        Image3D output(14, vector<vector<float>>(14, vector<float>(4, -FLT_MAX)));
        for(int y = 0; y < 28; ++y) {
            for(int x = 0; x < 28; ++x) {
                int out_y = y / 2;
                int out_x = x / 2;
                for(int c = 0; c < 4; ++c) {
                    output[out_y][out_x][c] = max(output[out_y][out_x][c], input[y][x][c]);
                }
            }
        }
        return output;
    }

    vector<float> flatten(const Image3D& input) {
        vector<float> output;
        output.reserve(14*14*4);
        for(const auto& row : input)
            for(const auto& col : row)
                output.insert(output.end(), col.begin(), col.end());
        return output;
    }

    vector<float> dense(const vector<float>& input) {
        vector<float> output(10, 0.0f);
        for(int i = 0; i < 10; ++i) {
            output[i] = inner_product(
                input.begin(), input.end(),
                dense_weights[i].begin(),
                dense_biases[i]
            );
        }
        return output;
    }

    vector<float> softmax(const vector<float>& input) {
        vector<float> exps(input.size());
        float max_val = *max_element(input.begin(), input.end());
        transform(input.begin(), input.end(), exps.begin(),
                  [max_val](float x) { return exp(x - max_val); });
        float sum = accumulate(exps.begin(), exps.end(), 0.0f);
        vector<float> output(input.size());
        transform(exps.begin(), exps.end(), output.begin(),
                  [sum](float x) { return x / sum; });
        return output;
    }
};

// Function to load 100 MNIST images from a .raw file
vector<Image3D> load_mnist_batch(const string& path) {
    const int num_images = 100;
    const int img_size = 28 * 28;
    ifstream file(path, ios::binary);
    if (!file) {
        cerr << "Error opening file: " << path << endl;
        exit(1);
    }
    vector<unsigned char> buffer(img_size * num_images);
    file.read(reinterpret_cast<char*>(buffer.data()), buffer.size());
    vector<Image3D> images;
    for(int i = 0; i < num_images; ++i) {
        Image3D img(28, vector<vector<float>>(28, vector<float>(1)));
        auto start = buffer.begin() + i * img_size;
        for(int y = 0; y < 28; ++y)
            for(int x = 0; x < 28; ++x)
                img[y][x][0] = start[y*28 + x] / 255.0f;
        images.push_back(img);
    }
    return images;
}

// Function to load 100 labels from a text file
vector<int> load_labels(const string& path) {
    ifstream file(path);
    vector<int> labels;
    int label;
    while(file >> label)
        labels.push_back(label);
    return labels;
}

int main() {
    MNIST_CNN cnn;
    auto images = load_mnist_batch("mnist_100.raw");
    auto labels = load_labels("mnist_100_labels.txt");

    int correct = 0;
    for(size_t i = 0; i < images.size(); ++i) {
        auto probs = cnn.predict(images[i]);
        int prediction = max_element(probs.begin(), probs.end()) - probs.begin();
        if(prediction == labels[i])
            ++correct;
        cout << "Sample " << i << ": predicted=" << prediction << ", actual=" << labels[i] << endl;
    }

    float accuracy = (correct * 100.0f) / images.size();
    cout << "====== Results ======\n";
    cout << "Correct predictions: " << correct << "/" << images.size() << endl;
    cout << "Accuracy: " << fixed << setprecision(2) << accuracy << "%\n";

    return 0;
}
