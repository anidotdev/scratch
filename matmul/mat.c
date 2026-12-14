#include <stdio.h>
#include <stddef.h>
#include <assert.h>
#include "mat.h"

void mat_print(Mat m){
    for(size_t i = 0; i < m.rows; ++i){
        for(size_t j = 0; j < m.cols; ++j){
            printf(" %f", m.data[i * m.cols + j]);
        }
        printf("\n");
    }
}

void mat_mul(Mat c, Mat a, Mat b) {
  assert(a.cols == b.rows);
  assert(c.rows == a.rows && c.cols == b.cols);
  assert(c.data != a.data && c.data != b.data);

  for (size_t i = 0; i < c.rows; ++i) {
    float *c_row = &c.data[i * c.cols];
    for (size_t j = 0; j < c.cols; ++j) c_row[j] = 0.0f;

    for (size_t k = 0; k < a.cols; ++k) {
      float a_ik = a.data[i * a.cols + k];
      const float *b_row = &b.data[k * b.cols];
      for (size_t j = 0; j < c.cols; ++j) {
        c_row[j] += a_ik * b_row[j];
      }
    }
  }
}
