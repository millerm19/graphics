#include <stdio.h>

unsigned char mipmap00[1024][1024][3];
unsigned char mipmap01[ 512][ 512][3];
unsigned char mipmap02[ 256][ 256][3];
unsigned char mipmap03[ 128][ 128][3];
unsigned char mipmap04[  64][  64][3];
unsigned char mipmap05[  32][  32][3];
unsigned char mipmap06[  16][  16][3];
unsigned char mipmap07[   8][   8][3];
unsigned char mipmap08[   4][   4][3];
unsigned char mipmap09[   2][   2][3];
unsigned char mipmap10[   1][   1][3];

void load_texture(void)
{
  FILE *f;
  char s[80];

  f = fopen("texture.ppm", "r");

  fgets(s, 80, f); // P6
  fgets(s, 80, f); // 1024 1024
  fgets(s, 80, f); // 255

  fread(mipmap00, 3, 1024 * 1024, f);
  
  fclose(f);
}

void build_mipmap(void)
{
  int i, j;

  for (j = 0; j < 512; j++) {
    for (i = 0; i < 512; i++) {
      mipmap01[j][i][0] = (mipmap00[2 * j    ][2 * i    ][0] +
                           mipmap00[2 * j    ][2 * i + 1][0] + 
                           mipmap00[2 * j + 1][2 * i    ][0] +
                           mipmap00[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap01[j][i][1] = (mipmap00[2 * j    ][2 * i    ][1] +
                           mipmap00[2 * j    ][2 * i + 1][1] + 
                           mipmap00[2 * j + 1][2 * i    ][1] +
                           mipmap00[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap01[j][i][2] = (mipmap00[2 * j    ][2 * i    ][2] +
                           mipmap00[2 * j    ][2 * i + 1][2] + 
                           mipmap00[2 * j + 1][2 * i    ][2] +
                           mipmap00[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 256; j++) {
    for (i = 0; i < 256; i++) {
      mipmap02[j][i][0] = (mipmap01[2 * j    ][2 * i    ][0] +
                           mipmap01[2 * j    ][2 * i + 1][0] + 
                           mipmap01[2 * j + 1][2 * i    ][0] +
                           mipmap01[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap02[j][i][1] = (mipmap01[2 * j    ][2 * i    ][1] +
                           mipmap01[2 * j    ][2 * i + 1][1] + 
                           mipmap01[2 * j + 1][2 * i    ][1] +
                           mipmap01[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap02[j][i][2] = (mipmap01[2 * j    ][2 * i    ][2] +
                           mipmap01[2 * j    ][2 * i + 1][2] + 
                           mipmap01[2 * j + 1][2 * i    ][2] +
                           mipmap01[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 128; j++) {
    for (i = 0; i < 128; i++) {
      mipmap03[j][i][0] = (mipmap02[2 * j    ][2 * i    ][0] +
                           mipmap02[2 * j    ][2 * i + 1][0] + 
                           mipmap02[2 * j + 1][2 * i    ][0] +
                           mipmap02[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap03[j][i][1] = (mipmap02[2 * j    ][2 * i    ][1] +
                           mipmap02[2 * j    ][2 * i + 1][1] + 
                           mipmap02[2 * j + 1][2 * i    ][1] +
                           mipmap02[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap03[j][i][2] = (mipmap02[2 * j    ][2 * i    ][2] +
                           mipmap02[2 * j    ][2 * i + 1][2] + 
                           mipmap02[2 * j + 1][2 * i    ][2] +
                           mipmap02[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 64; j++) {
    for (i = 0; i < 64; i++) {
      mipmap04[j][i][0] = (mipmap03[2 * j    ][2 * i    ][0] +
                           mipmap03[2 * j    ][2 * i + 1][0] + 
                           mipmap03[2 * j + 1][2 * i    ][0] +
                           mipmap03[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap04[j][i][1] = (mipmap03[2 * j    ][2 * i    ][1] +
                           mipmap03[2 * j    ][2 * i + 1][1] + 
                           mipmap03[2 * j + 1][2 * i    ][1] +
                           mipmap03[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap04[j][i][2] = (mipmap03[2 * j    ][2 * i    ][2] +
                           mipmap03[2 * j    ][2 * i + 1][2] + 
                           mipmap03[2 * j + 1][2 * i    ][2] +
                           mipmap03[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 32; j++) {
    for (i = 0; i < 32; i++) {
      mipmap05[j][i][0] = (mipmap04[2 * j    ][2 * i    ][0] +
                           mipmap04[2 * j    ][2 * i + 1][0] + 
                           mipmap04[2 * j + 1][2 * i    ][0] +
                           mipmap04[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap05[j][i][1] = (mipmap04[2 * j    ][2 * i    ][1] +
                           mipmap04[2 * j    ][2 * i + 1][1] + 
                           mipmap04[2 * j + 1][2 * i    ][1] +
                           mipmap04[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap05[j][i][2] = (mipmap04[2 * j    ][2 * i    ][2] +
                           mipmap04[2 * j    ][2 * i + 1][2] + 
                           mipmap04[2 * j + 1][2 * i    ][2] +
                           mipmap04[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 16; j++) {
    for (i = 0; i < 16; i++) {
      mipmap06[j][i][0] = (mipmap05[2 * j    ][2 * i    ][0] +
                           mipmap05[2 * j    ][2 * i + 1][0] + 
                           mipmap05[2 * j + 1][2 * i    ][0] +
                           mipmap05[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap06[j][i][1] = (mipmap05[2 * j    ][2 * i    ][1] +
                           mipmap05[2 * j    ][2 * i + 1][1] + 
                           mipmap05[2 * j + 1][2 * i    ][1] +
                           mipmap05[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap06[j][i][2] = (mipmap05[2 * j    ][2 * i    ][2] +
                           mipmap05[2 * j    ][2 * i + 1][2] + 
                           mipmap05[2 * j + 1][2 * i    ][2] +
                           mipmap05[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 8; j++) {
    for (i = 0; i < 8; i++) {
      mipmap07[j][i][0] = (mipmap06[2 * j    ][2 * i    ][0] +
                           mipmap06[2 * j    ][2 * i + 1][0] + 
                           mipmap06[2 * j + 1][2 * i    ][0] +
                           mipmap06[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap07[j][i][1] = (mipmap06[2 * j    ][2 * i    ][1] +
                           mipmap06[2 * j    ][2 * i + 1][1] + 
                           mipmap06[2 * j + 1][2 * i    ][1] +
                           mipmap06[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap07[j][i][2] = (mipmap06[2 * j    ][2 * i    ][2] +
                           mipmap06[2 * j    ][2 * i + 1][2] + 
                           mipmap06[2 * j + 1][2 * i    ][2] +
                           mipmap06[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 4; j++) {
    for (i = 0; i < 4; i++) {
      mipmap08[j][i][0] = (mipmap07[2 * j    ][2 * i    ][0] +
                           mipmap07[2 * j    ][2 * i + 1][0] + 
                           mipmap07[2 * j + 1][2 * i    ][0] +
                           mipmap07[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap08[j][i][1] = (mipmap07[2 * j    ][2 * i    ][1] +
                           mipmap07[2 * j    ][2 * i + 1][1] + 
                           mipmap07[2 * j + 1][2 * i    ][1] +
                           mipmap07[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap08[j][i][2] = (mipmap07[2 * j    ][2 * i    ][2] +
                           mipmap07[2 * j    ][2 * i + 1][2] + 
                           mipmap07[2 * j + 1][2 * i    ][2] +
                           mipmap07[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 2; j++) {
    for (i = 0; i < 2; i++) {
      mipmap09[j][i][0] = (mipmap08[2 * j    ][2 * i    ][0] +
                           mipmap08[2 * j    ][2 * i + 1][0] + 
                           mipmap08[2 * j + 1][2 * i    ][0] +
                           mipmap08[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap09[j][i][1] = (mipmap08[2 * j    ][2 * i    ][1] +
                           mipmap08[2 * j    ][2 * i + 1][1] + 
                           mipmap08[2 * j + 1][2 * i    ][1] +
                           mipmap08[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap09[j][i][2] = (mipmap08[2 * j    ][2 * i    ][2] +
                           mipmap08[2 * j    ][2 * i + 1][2] + 
                           mipmap08[2 * j + 1][2 * i    ][2] +
                           mipmap08[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }

  for (j = 0; j < 1; j++) {
    for (i = 0; i < 1; i++) {
      mipmap10[j][i][0] = (mipmap09[2 * j    ][2 * i    ][0] +
                           mipmap09[2 * j    ][2 * i + 1][0] + 
                           mipmap09[2 * j + 1][2 * i    ][0] +
                           mipmap09[2 * j + 1][2 * i + 1][0]) / 4;
      mipmap10[j][i][1] = (mipmap09[2 * j    ][2 * i    ][1] +
                           mipmap09[2 * j    ][2 * i + 1][1] + 
                           mipmap09[2 * j + 1][2 * i    ][1] +
                           mipmap09[2 * j + 1][2 * i + 1][1]) / 4;
      mipmap10[j][i][2] = (mipmap09[2 * j    ][2 * i    ][2] +
                           mipmap09[2 * j    ][2 * i + 1][2] + 
                           mipmap09[2 * j + 1][2 * i    ][2] +
                           mipmap09[2 * j + 1][2 * i + 1][2]) / 4;
    }
  }
}

void write_mipmap(void)
{
  FILE *f;

  /* Reversing the names of the output files so that each file *
   * contains an image that is 2^i x 2^i, where i is the       *
   * number in the file name.                                  */

  f = fopen("mipmap10.ppm", "w");
  fprintf(f, "P6\n1024\n1024\n255\n");
  fwrite(mipmap00, 3, 1024 * 1024, f);
  fclose(f);

  f = fopen("mipmap09.ppm", "w");
  fprintf(f, "P6\n512\n512\n255\n");
  fwrite(mipmap01, 3, 512 * 512, f);
  fclose(f);

  f = fopen("mipmap08.ppm", "w");
  fprintf(f, "P6\n256\n256\n255\n");
  fwrite(mipmap02, 3, 256 * 256, f);
  fclose(f);

  f = fopen("mipmap07.ppm", "w");
  fprintf(f, "P6\n128\n128\n255\n");
  fwrite(mipmap03, 3, 128 * 128, f);
  fclose(f);

  f = fopen("mipmap06.ppm", "w");
  fprintf(f, "P6\n64\n64\n255\n");
  fwrite(mipmap04, 3, 64 * 64, f);
  fclose(f);

  f = fopen("mipmap05.ppm", "w");
  fprintf(f, "P6\n32\n32\n255\n");
  fwrite(mipmap05, 3, 32 * 32, f);
  fclose(f);

  f = fopen("mipmap04.ppm", "w");
  fprintf(f, "P6\n16\n16\n255\n");
  fwrite(mipmap06, 3, 16 * 16, f);
  fclose(f);

  f = fopen("mipmap03.ppm", "w");
  fprintf(f, "P6\n8\n8\n255\n");
  fwrite(mipmap07, 3, 8 * 8, f);
  fclose(f);

  f = fopen("mipmap02.ppm", "w");
  fprintf(f, "P6\n4\n4\n255\n");
  fwrite(mipmap08, 3, 4 * 4, f);
  fclose(f);

  f = fopen("mipmap01.ppm", "w");
  fprintf(f, "P6\n2\n2\n255\n");
  fwrite(mipmap09, 3, 2 * 2, f);
  fclose(f);

  f = fopen("mipmap00.ppm", "w");
  fprintf(f, "P6\n1\n1\n255\n");
  fwrite(mipmap10, 3, 1 * 1, f);
  fclose(f);
}

int main(int argc, char *argv[])
{
  load_texture();
  build_mipmap();
  write_mipmap();
}