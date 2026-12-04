#include <stdio.h>
#include <string.h>
#include <math.h>

#define SIZE 1024

float img_in[SIZE][SIZE];
float img_out[SIZE][SIZE];
float img_v[SIZE][SIZE];
float img_h[SIZE][SIZE];

void load_pgm(const char *name, float img[SIZE][SIZE])
{
  char line[80];
  FILE *f;
  int i, j;
  int c;
  
  f = fopen(name, "r");
  
  fgets(line, 80, f);
  fgets(line, 80, f);
  fgets(line, 80, f);

  for (j = 0; j < SIZE; j++) {
    for (i = 0; i < SIZE; i++) {
      fscanf(f, " %d ", &c);
      img[j][i] = c / 255.0;
    }
  }

  fclose(f);
}

void write_pgm(const char *name, float img[SIZE][SIZE])
{
  FILE *f;
  int i, j;
  
  f = fopen(name, "w");

  fprintf(f, "P2\n%d %d\n255\n", SIZE, SIZE);

  for (j = 0; j < SIZE; j++) {
    for (i = 0; i < SIZE; i++) {
      //      printf("%f\n", img[j][i]);
      fprintf(f, "%3d ", (int) (img[j][i] * 255));

      if (i % 16 == 0) {
        fprintf(f, "\n");
      }
    }
  }

  fclose(f);
}

void convolve(float k[3][3],
              float out[SIZE][SIZE],
              float in[SIZE][SIZE])
{
  int i, j;
  float w, tmp;

  w = (k[0][0] + k[0][1] + k[0][2] +
       k[1][0] + k[1][1] + k[1][2] +
       k[2][0] + k[2][1] + k[2][2]);

  for (j = 0; j < SIZE; j++) {
    for (i = 0; i < SIZE; i++) {
      if (i == 0        || j == 0        ||
          i == SIZE - 1 || j == SIZE - 1) {
        out[j][i] = in[j][i];
      } else {
        tmp = (k[0][0] * in[j - 1][i - 1] +
               k[0][1] * in[j - 1][i    ] +
               k[0][2] * in[j - 1][i + 1] +
               k[1][0] * in[j    ][i - 1] +
               k[1][1] * in[j    ][i   ] +
               k[1][2] * in[j    ][i + 1] +
               k[2][0] * in[j + 1][i - 1] +
               k[2][1] * in[j + 1][i   ] +
               k[2][2] * in[j + 1][i + 1]);
        if (w != 0) { // In general, be careful doing comparisons
          out[j][i] = tmp / w;  // with floats!
        } else {
          out[j][i] = tmp;
        }
        if (out[j][i] > 1.0) {
          out[j][i] = 1.0;
        }
        if (out[j][i] < 0.0) {
          out[j][i] = 0.0;
        }
      }
    }
  }
}

float sharpen[3][3] = {{ 0, -1,  0 },
                       { -1, 5, -1 },
                       { 0, -1,  0}};


float blur[3][3] = {{ 1, 2, 1 },
                    { 2, 4, 2 },
                    { 1, 2, 1 }};

float sobel_h[3][3] = {{ -1, -2, -1 },
                       {  0,  0,  0 },
                       {  1,  2,  1 }};

float sobel_v[3][3] = {{  1,  0, -1 },
                       {  2,  0, -2 },
                       {  1,  0, -1 }};

int main(int argc, char *argv[])
{
  int i, j;
  
  load_pgm("bigger_digger.pgm", img_in);

  convolve(sobel_h, img_h, img_in);
  convolve(sobel_v, img_v, img_in);

  write_pgm("horizontal.pgm", img_h);
  write_pgm("vertical.pgm", img_v);

  for (j = 0; j < SIZE; j++) {
    for (i = 0; i < SIZE; i++) {
      img_out[j][i] = sqrt(img_v[j][i] * img_v[j][i] +
                           img_h[j][i] * img_h[j][i]);
      if (img_out[j][i] > 1.0) {
        img_out[j][i] = 1.0;
      }
    }
  }

  write_pgm("edge.pgm", img_out);

  return 0;
}