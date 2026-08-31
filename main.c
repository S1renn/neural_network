#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20


typedef float Layer[WIDTH][HEIGHT];

int clamp(int x, int lo, int hi)
{
  if(x < lo) x = lo;
  if(x > hi) x = hi;
  return x;  
}

void layer_fill_rect(Layer layer, int x, int y, int w, int h, float value)
{
  assert(w > 0);
  assert(h > 0);
  int x0 = clamp(x, 0, WIDTH - 1);
  int y0 = clamp(y, 0, HEIGHT - 1);
  int x1 = clamp(x0 + w - 1, 0, WIDTH - 1);
  int y1 = clamp(y0 + h - 1, 0, HEIGHT - 1);
  for(int x = x0; x <= x1; ++x){
    for(int y = y0; y <= y1; ++y){
      layer[x][y] = value;
    }
  }
}


void layer_save_as_ppm(Layer layer, const char *file_path)
{
  FILE *f = fopen(file_path, "wb");
  if(f == NULL)
  {
    fprintf(stderr, "ERROR: Couldn't fpen file %s:%m\n"
            ,file_path);
    exit(1);
  }

  fprintf(f, "P6\n%d %d 255\n", WIDTH, HEIGHT);

  for(int x = 0; x < WIDTH; ++x)
  {
    for(int y = 0; y < HEIGHT; ++y)
    {


       float s = layer[x][y];
        char pixel[3] =
        {
          (char) floorf(255 * s),
          0,
          0
        };

      fwrite(pixel, sizeof(pixel), 1, f);
 
    }
  }
    fclose(f);
}

float feed_forward(Layer inputs, Layer weights)
{
   
  float output = 0.0f;

  for(int x = 0; x < WIDTH; ++x) {
    for(int y = 0; y < HEIGHT; ++y){
    output += inputs[x][y] * weights[x][y];
    }
  }
  return output;
}

static Layer inputs;
static Layer weights;

int main(void)
{

layer_fill_rect(inputs, 0, 0, WIDTH/2, HEIGHT/2, 1.0);
   float output = feed_forward(inputs, weights);
  printf("output = %f\n", output);

  return 0;
};
