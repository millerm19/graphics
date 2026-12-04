#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define SSLEVEL 1

#define WIDTH 1024
#define HEIGHT 1024

#define IPX 1024
#define IPY 1024

#define R 0
#define G 1
#define B 2

// In windows, I recommend Irfanview to display ppms.

double raster[HEIGHT][WIDTH][3];
double praster[HEIGHT][WIDTH][3];

typedef double vec3[3];

typedef struct {
  vec3 a, b, c;    // Vertex coordinates
  vec3 ta, tb, tc; // Texture coordinates
  vec3 n;          // Normal
} triangle;

typedef struct {
  vec3 o;
  vec3 d;
} ray;

double vec3_dot(vec3 v0, vec3 v1)
{
  return v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
}

// i * (vy wz - vz wy) - j * (vx wz - vz wx) + k * (vx wy - vy wx)
void vec3_cross(vec3 out, vec3 v0, vec3 v1)
{
  out[0] = v0[1] * v1[2] - v0[2] * v1[1];
  out[1] = -(v0[0] * v1[2] - v0[2] * v1[0]);
  out[2] = v0[0] * v1[1] - v0[1] * v1[0];
}

void vec3_sub(vec3 out, vec3 v0, vec3 v1)
{
  out[0] = v0[0] - v1[0];
  out[1] = v0[1] - v1[1];
  out[2] = v0[2] - v1[2];
}

void vec3_normalize(vec3 v)
{
  double l;

  l = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);

  v[0] /= l;
  v[1] /= l;
  v[2] /= l;
}

void triangle_compute_normal(triangle *t)
{
  vec3 v1, v2;

  vec3_sub(v1, t->b, t->a);
  vec3_sub(v2, t->c, t->a);
  vec3_cross(t->n, v1, v2);

  vec3_normalize(t->n);
}

void projection_next_ray(ray *r)
{
  static int initialized = 0;
  static double minx, maxx, miny, maxy;
  static double stepx, stepy;
  static int x, y;
  
  if (!initialized) {
    r->o[0] = WIDTH / 2.0 + 0.5;
    r->o[1] = HEIGHT / 2.0 + 0.5;
    r->o[2] = 0.0;

    minx = (WIDTH - IPX) / 2.0 + 0.5;
    maxx = (WIDTH + IPX) / 2.0 + 0.5;
    miny = (HEIGHT - IPY) / 2.0 + 0.5;
    maxy = (HEIGHT + IPY) / 2.0 + 0.5;

    stepx = (maxx - minx) / WIDTH;
    stepy = (maxy - miny) / HEIGHT;

    x = y = 0;

    r->d[2] = -1.0;

    initialized = 1;
  }

  r->d[0] = (minx + x * stepx) - r->o[0];
  r->d[1] = (miny + y * stepy) - r->o[1];

  x++;
  if (x == WIDTH) {
    x = 0;
    y++;
  }
}

#define frand() (rand() / (RAND_MAX + 1.0))

#define TX 1300
#define TY 827

unsigned char tex[TY][TX][3];

void load_texture()
{
  FILE *f;
  int x, y;
  
  f = fopen("earth2.ppm", "r");

  for (x = 0; x < 16; x++) {
    fgetc(f);
  }

  for (y = 0; y < TY; y++) {
    for (x = 0; x < TX; x++) {
      fscanf(f, " %hhu %hhu %hhu ", &tex[y][x][0], &tex[y][x][1], &tex[y][x][2]);
    }
  }

  fclose(f);
  /*
  f = fopen("text.ppm", "w");
  fprintf(f, "P3\nTX TY\n255\n");
  for (y = 0; y < TY; y++) {
    for (x = 0; x < TX; x++) {
      fprintf(f, "%u %u %u\n", tex[y][x][0], tex[y][x][1], tex[y][x][2]);
    }
  }

  fclose(f);
  */
}

int main(int argc, char *argv[])
{
  int x, y;
  FILE *f;
  ray r, rp;
  double t;
  vec3 tmp, tmp2, cross;
  triangle tri;
  double area, areaa, areab, areac;
  vec3 p;
  vec3 bary;
  int s;
  uint8_t c;
  double zscale;
  double u, v;
  vec3 n;

  srand(time(NULL));

  zscale = 2;
  
  tri.a[0] = 128.0;
  tri.a[1] = 512.0;
  tri.a[2] = -2.0 * zscale;
  tri.b[0] = 768.0;
  tri.b[1] = 256.0;
  tri.b[2] = -4.0 * zscale;
  tri.c[0] = 512.0;
  tri.c[1] = 896.0;
  tri.c[2] = -1.0 * zscale;
  tri.ta[0] = 0.5;
  tri.ta[1] = 0.2;
  tri.tb[0] = 0.5;
  tri.tb[1] = 0.4;
  tri.tc[0] = 0.99;
  tri.tc[1] = 0.3;
  
  triangle_compute_normal(&tri);

  load_texture();

  // Orthographic projection
  
  vec3_sub(tmp, tri.b, tri.a);
  vec3_sub(tmp2, tri.c, tri.a);
  vec3_cross(n, tmp, tmp2);
  
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      for (s = 0; s < SSLEVEL; s++) {
        r.o[0] = x + frand();
        r.o[1] = y + frand();
        r.o[2] = 1.0;
        r.d[0] = 0.0;
        r.d[1] = 0.0;
        r.d[2] = -1.0;

        // t = ((P - O) . n) / (D . n);

        vec3_sub(tmp, tri.a, r.o);
        // Because this code does an orthographic projection, we *know* we hit the plane!
        // In your code, you need to check for divide by zero here!
        t = vec3_dot(tmp, tri.n) / vec3_dot(r.d, tri.n);

        p[0] = r.o[0] + r.d[0] * t;
        p[1] = r.o[1] + r.d[1] * t;
        p[2] = r.o[2] + r.d[2] * t;
      
        vec3_sub(tmp, tri.b, tri.a);
        vec3_sub(tmp2, tri.c, tri.a);
        vec3_cross(cross, tmp, tmp2);
        //      area = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;

        vec3_sub(tmp, tri.c, tri.b);
        vec3_sub(tmp2, p, tri.b);
        vec3_cross(cross, tmp, tmp2);
        //      areaa = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        bary[0] = vec3_dot(tri.n, cross) / vec3_dot(tri.n, tri.n);

        vec3_sub(tmp, tri.a, tri.c);
        vec3_sub(tmp2, p, tri.c);
        vec3_cross(cross, tmp, tmp2);
        //      areab = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        bary[1] = vec3_dot(tri.n, cross) / vec3_dot(tri.n, tri.n);

        vec3_sub(tmp, tri.b, tri.a);
        vec3_sub(tmp2, p, tri.a);
        vec3_cross(cross, tmp, tmp2);
        //      areac = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        bary[2] = vec3_dot(tri.n, cross) / vec3_dot(tri.n, tri.n);

        /*
          bary[0] = areaa / area;
          bary[1] = areab / area;
          bary[2] = areac / area;
        */

        //printf("a: %lf, b: %lf, c: %lf\n", bary[0], bary[1], bary[2]);
        
        vec3_normalize(bary);
        
        if (bary[0] >= 0 && bary[1] >= 0 && bary[2] >= 0) {
          // It's a hit!
          //          printf("%lf, %lf, %lf\n", bary[0], bary[1], bary[2]);

          // uv = ta + beta*(tb-ta)+gamma*(tc-ta);

          vec3_sub(tmp, tri.tb, tri.ta);
          vec3_sub(tmp2, tri.tc, tri.ta);
          
          u = tri.ta[0] + bary[1] * tmp[0] + bary[2] * tmp2[0];
          v = tri.ta[1] + bary[1] * tmp[1] + bary[2] * tmp2[1];

          //          printf("%lf, %lf\n", u, v);

          raster[HEIGHT - y - 1][x][0] += (tex[(int)(v * TY)][(int)(u * TX)][0] / 255.0);
          raster[HEIGHT - y - 1][x][1] += (tex[(int)(v * TY)][(int)(u * TX)][1] / 255.0);
          raster[HEIGHT - y - 1][x][2] += (tex[(int)(v * TY)][(int)(u * TX)][2] / 255.0);
        } else {
          // A miss.
        }
        



        // Perspective projection

        projection_next_ray(&rp);

        vec3_sub(tmp, tri.a, rp.o);
        // In your code, you need to check for divide by zero here!
        // I'm STILL skipping the test, because I know the one
        // triangle I've made is not edge on to the camera.
        t = vec3_dot(tmp, tri.n) / vec3_dot(rp.d, tri.n);
        
        p[0] = rp.o[0] + rp.d[0] * t;
        p[1] = rp.o[1] + rp.d[1] * t;
        p[2] = rp.o[2] + rp.d[2] * t;
      
        vec3_sub(tmp, tri.b, tri.a);
        vec3_sub(tmp2, tri.c, tri.a);
        vec3_cross(cross, tmp, tmp2);
        //      area = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        
        vec3_sub(tmp, tri.c, tri.b);
        vec3_sub(tmp2, p, tri.b);
        vec3_cross(cross, tmp, tmp2);
        //      areaa = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        bary[0] = vec3_dot(tri.n, cross) / vec3_dot(tri.n, tri.n);

        vec3_sub(tmp, tri.a, tri.c);
        vec3_sub(tmp2, p, tri.c);
        vec3_cross(cross, tmp, tmp2);
        //      areab = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        bary[1] = vec3_dot(tri.n, cross) / vec3_dot(tri.n, tri.n);

        vec3_sub(tmp, tri.b, tri.a);
        vec3_sub(tmp2, p, tri.a);
        vec3_cross(cross, tmp, tmp2);
        //      areac = (cross[0] * cross[0] + cross[1] * cross[1] + cross[2] * cross[2]) / 2.0;
        bary[2] = vec3_dot(tri.n, cross) / vec3_dot(tri.n, tri.n);

        /*
          bary[0] = areaa / area;
          bary[1] = areab / area;
          bary[2] = areac / area;
        */

        //printf("a: %lf, b: %lf, c: %lf\n", bary[0], bary[1], bary[2]);
      
        // if (bary[0] + bary[1] + bary[2] > 0.9981 && bary[0] + bary[1] + bary[2] < 1.0019) {
        //      if (bary[0] + bary[1] + bary[2] <= .5) {

        vec3_normalize(bary);
        
        if (bary[0] >= 0 && bary[1] >= 0 && bary[2] >= 0) {
          // It's a hit!
          praster[HEIGHT - y - 1][x][0] += bary[0];
          praster[HEIGHT - y - 1][x][1] += bary[1];
          praster[HEIGHT - y - 1][x][2] += bary[2];
        } else {
          // A miss.
        }
      }
    }
  }

  f = fopen("triangle.ppm", "wb");

  fprintf(f, "P6\n%d\n%d\n255\n", WIDTH, HEIGHT);
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      c = 255 * raster[y][x][0] / SSLEVEL;
      fwrite(&c, sizeof (uint8_t), 1, f);
      c = 255 * raster[y][x][1] / SSLEVEL;
      fwrite(&c, sizeof (uint8_t), 1, f);
      c = 255 * raster[y][x][2] / SSLEVEL;
      fwrite(&c, sizeof (uint8_t), 1, f);
    }
  }

  fclose(f);
  

  f = fopen("ptriangle.ppm", "wb");

  fprintf(f, "P6\n%d\n%d\n255\n", WIDTH, HEIGHT);
  for (y = 0; y < HEIGHT; y++) {
    for (x = 0; x < WIDTH; x++) {
      c = 255 * praster[y][x][0] / SSLEVEL;
      fwrite(&c, sizeof (uint8_t), 1, f);
      c = 255 * praster[y][x][1] / SSLEVEL;
      fwrite(&c, sizeof (uint8_t), 1, f);
      c = 255 * praster[y][x][2] / SSLEVEL;
      fwrite(&c, sizeof (uint8_t), 1, f);
    }
  }

  fclose(f);
  
return 0;
}