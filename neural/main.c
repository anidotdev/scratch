#include "../matmul/mat.h"
#include <math.h>
#include <stdio.h>

float sigmoid(float x) {
    float result = 1.0f / (1.0f + expf(-x));

    printf("%f\n", result);

    return result;
}

int main(void){

    float xs[] = {0,0,0,1,1,0,1,1};
    float ys[] = {0,1,1,0};
    Mat X = {4, 2, xs};
    Mat Y = {4, 1, ys};

    mat_print(X);
    mat_print(Y);
    sigmoid(-2.0f);
    sigmoid(0.0f);
    sigmoid(2.0f);
}
