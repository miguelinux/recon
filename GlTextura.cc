#include "GlTextura.h"
#include <iostream>

//***************************************************************************
// PPM image object

// skip over whitespace and comments in a stream.

static void skipWhiteSpacePPM (const char *filename, FILE *f)
{
  int c,d;
  for(;;) {
    c = fgetc(f);
    if (c==EOF) fprintf (stderr,"unexpected end of file in \"%s\"\n",filename);

    // skip comments
    if (c == '#') {
      do {
	d = fgetc(f);
	if (d==EOF) fprintf (stderr,"unexpected end of file in \"%s\"\n",filename);
      } while (d != '\n');
      continue;
    }

    if (c > ' ') {
      ungetc (c,f);
      return;
    }
  }
}


// read a number from a stream, this return 0 if there is none (that's okay
// because 0 is a bad value for all PPM numbers anyway).

static int readNumber (const char *filename, FILE *f)
{
  int c,n=0;
  for(;;) {
    c = fgetc(f);
    if (c==EOF) fprintf (stderr,"unexpected end of file in \"%s\"\n",filename);
    if (c >= '0' && c <= '9') n = n*10 + (c - '0');
    else {
      ungetc (c,f);
      return n;
    }
  }
}


ImagePPM::ImagePPM (const char *filename)
{
  ok=true;
  FILE *f = fopen (filename,"rb");
  if (!f) {ok=false; fprintf (stderr,"Can't open image file `%s'\n",filename); return; }

  // read in header
  if (fgetc(f) != 'P' || fgetc(f) != '6'){
    fprintf (stderr,"image file \"%s\" is not a binary PPM (no P6 header)\n",filename);
    fclose (f); ok=false;  return;
  }
  skipWhiteSpacePPM (filename,f);

  // read in image parameters
  image_width = readNumber (filename,f);
  skipWhiteSpacePPM (filename,f);
  image_height = readNumber (filename,f);
  skipWhiteSpacePPM (filename,f);
  int max_value = readNumber (filename,f);

  // check values
  if (image_width < 1 || image_height < 1) {
    fprintf (stderr,"bad image file \"%s\"\n",filename);
    ok=false; fclose (f); return; 
  }
  if (max_value != 255) {
    fprintf (stderr,"image file \"%s\" must have color range of 255\n",filename);
    ok=false; fclose (f); return;
  }

  // read either nothing, LF (10), or CR,LF (13,10)
  int c = fgetc(f);
  if (c == 10) {
    // LF
  }
  else if (c == 13) {
    // CR
    c = fgetc(f);
    if (c != 10) ungetc (c,f);
  }
  else ungetc (c,f);

  // read in rest of data
  image_data = new byte [image_width*image_height*3];
  if (fread (image_data,image_width*image_height*3,1,f) != 1) {
    fprintf (stderr,"Can not read data from image file `%s'\n",filename);
    ok=false;
  }
  fclose (f);
}


ImagePPM::~ImagePPM() {
  if (ok) delete[] image_data;
}

//***************************************************************************
// Texture object.

GlTextura::GlTextura (const char *filename)
{
  ok=false;
  image = new ImagePPM (filename);
  if (image->ok) {
    glGenTextures (1,&name);
    glBindTexture (GL_TEXTURE_2D,name);

    // set pixel unpacking mode
    glPixelStorei (GL_UNPACK_SWAP_BYTES, 0);
    glPixelStorei (GL_UNPACK_ROW_LENGTH, 0);
    glPixelStorei (GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei (GL_UNPACK_SKIP_ROWS, 0);
    glPixelStorei (GL_UNPACK_SKIP_PIXELS, 0);

    // glTexImage2D (GL_TEXTURE_2D, 0, 3, image->width(), image->height(), 0,
    //		   GL_RGB, GL_UNSIGNED_BYTE, image->data());
    gluBuild2DMipmaps (GL_TEXTURE_2D, 3, image->width(), image->height(),
		     GL_RGB, GL_UNSIGNED_BYTE, image->data());

    // set texture parameters - will these also be bound to the texture???
    glTexParameterf (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameterf (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameterf (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
		   GL_LINEAR_MIPMAP_LINEAR);

    glTexEnvf (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);

    ok=true;
  }
  delete image;
}


GlTextura::~GlTextura()
{
  if (ok) glDeleteTextures (1,&name);
}


void GlTextura::bind (int modulate)
{
  glBindTexture (GL_TEXTURE_2D,name);
  glTexEnvi (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE,
	     modulate ? GL_MODULATE : GL_DECAL);
}

