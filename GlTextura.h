#ifndef GLTEXTURA_H
#define GLTEXTURA_H

#include <stdio.h>

#include <GL/gl.h>
#include <GL/glu.h>

typedef unsigned char byte;

class ImagePPM {
  int image_width,image_height;
  byte *image_data;
public:
  ImagePPM (const char *filename);
  // load from PPM file
  ~ImagePPM();
  bool ok;  // Se cargo bien la imagen
  int width() { return image_width; }
  int height() { return image_height; }
  byte *data() { return image_data; }
};

class GlTextura {
  ImagePPM *image;
  GLuint name;
public:
  GlTextura (const char *filename);
  ~GlTextura();
  bool ok;  // Se cargo bien la textura
  void bind (int modulate);
};

#endif

