# Opciones
# Hacer depuraciones (s/n) [debug]
DEPURACION = n

# Compiladores

CC = gcc
CXX = g++

GEOVIS_DIR = /usr/local/include/geovis
ARIA_DIR = /usr/local/Aria-2
SVS_DIR = /usr/local/svs23i
LINALG_DIR = ../geovis-0.01/extras/lib
COMMON_DIR = ../geovis-0.01/obj

# Nombre del ejecutable

EXECUTABLE = recon

# Variables para incluir las librerias
#
# XXX_FLAGS = variables para compilacin hacia objeto
# XXX_LIBS   = variables para ligarlo a un ejecutable

GTK_FLAGS = `pkg-config --cflags gtk+`
GTK_LIBS  = `pkg-config --libs gtk+`

GDK_FLAGS = `pkg-config --cflags gdk`
GDK_LIBS  = `pkg-config --libs gdk`

SIGC_FLAGS = `sigc-config --cflags`
SIGC_LIBS  = `sigc-config --libs` 

GTKMM_FLAGS = `gtkmm-config --cflags` 
GTKMM_LIBS  = `gtkmm-config --libs` 

GDK_PIXBUF_FLAGS = `gdk-pixbuf-config --cflags`
GDK_PIXBUF_LIBS  = `gdk-pixbuf-config --libs`

GLAREA_LIBS = -lGL -lGLU -lgtkglmm -lglut

# Variables generales que se utilizan a la hora de la compilación
#    Aqui se incluyen las variables anteriores 

# -g --> para depurar
# -ggdb3 --> para mayor informacion en la depuración
CFLAGS :=
ifeq ('$(DEPURACION)', 's')
CFLAGS += -g 
endif
CFLAGS += -pipe -Wall -DLINUX -Dlinux -DLinux -I.

CXXFLAGS =  $(CFLAGS)

CPPFLAGS = $(GTKMM_FLAGS) $(GDK_PIXBUF_FLAGS) $(TINA_FLAGS) $(SVS_FLAGS) $(ARIA_FLAGS) $(GEOVIS_FLAGS)

LDLIBS = $(GTKMM_LIBS) $(GDK_PIXBUF_LIBS) $(SVS_LIBS) $(ARIA_LIBS) $(GLAREA_LIBS) 

################################################################
# Ejemplos de como se compila tomados de "make -p"
#
#COMPILE.c = $(CC) $(CFLAGS) $(CPPFLAGS) $(TARGET_ARCH) -c -o $@ $<
#LINK.c = $(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) $(TARGET_ARCH) $^ $(LOADLIBES) $(LDLIBS) -o $ $@
#
#COMPILE.cc = $(CXX) $(CXXFLAGS) $(CPPFLAGS) $(TARGET_ARCH) -c -o $@ $<
#LINK.cc = $(CXX) $(CXXFLAGS) $(CPPFLAGS) $(LDFLAGS) $(TARGET_ARCH) $^ $(LOADLIBES) $(LDLIBS) -o $ $@

# obtiene todos los códigos fuente del directorio actual
SRCS := $(wildcard *.c) $(wildcard *.cc) $(wildcard *.C)

# lista los nombres de los archivos objeto
OBJS := $(patsubst %.c,%.o,$(wildcard *.c)) \
	$(patsubst %.cc,%.o,$(wildcard *.cc)) \
	$(patsubst %.C,%.o,$(wildcard *.C))

# lista de nombre de los archivos de dependencias
DEPS := $(patsubst %.o,%.d,$(OBJS))

###############################################################
# Variables para el Robot

GEOVIS_FLAGS = -I$(GEOVIS_DIR)
GEOVIS_LIBS = -lgeovis -lgeovisExtras

ARIA_FLAGS = -I$(ARIA_DIR)/include  
ARIA_LIBS = -L$(ARIA_DIR)/lib -lAria

SVS_FLAGS = -I$(SVS_DIR)/src  
SVS_LIBS = -L$(SVS_DIR)/bin -lsvs -lsvscalc -lsvscap

TINA_FLAGS = -I$(TINA_INCLUDEDIR)  
TINA_LIBS =  $(TINA_GRAPHIX_LIB) -ltinavision -ltinamath -ltinasys -ltinatools -ltinadraw -ltinafile -ltinatv 
TINA_OBJS = $(TINA_LIBDIR)/libtinavision.a $(TINA_LIBDIR)/libtinamath.a $(TINA_LIBDIR)/libtinasys.a  


SVD_LIBS = $(COMMON_DIR)/Svd2.o $(COMMON_DIR)/LinAlgIntf.o $(LINALG_DIR)/libla.a

COMMON_OBJS = $(COMMON_DIR)/canvas.o $(COMMON_DIR)/dib.o $(COMMON_DIR)/color.o \
	$(COMMON_DIR)/geometer.o $(COMMON_DIR)/LaserLines.o $(COMMON_DIR)/StereoCam.o \
	$(COMMON_DIR)/point3d.o $(COMMON_DIR)/DPPTU.o $(COMMON_DIR)/ReProjector.o \
	$(COMMON_DIR)/G410.o $(COMMON_DIR)/BodyEye.o $(COMMON_DIR)/Match.o \
	$(COMMON_DIR)/MotionEst.o $(COMMON_DIR)/LaserCanvas.o $(COMMON_DIR)/filters.o \
	$(COMMON_DIR)/susan.o $(COMMON_DIR)/GlGeometer.o $(SVD_LIBS)

##########################################################################

all: $(EXECUTABLE)

$(EXECUTABLE): $(DEPS) $(OBJS)
	@rm -f $(EXECUTABLE)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(GEOVIS_LIBS) $(OBJS) $(TINA_OBJS) -o $(EXECUTABLE) 
	

static: $(DEPS) $(OBJS)
	@rm -f $(EXECUTABLE).st
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(OBJS) $(COMMON_OBJS) $(TINA_OBJS) -o $(EXECUTABLE).st
	

#	Borra los archivos binarios hechos
clean:
	-rm -f $(OBJS) $(EXECUTABLE) $(DEPS) $(EXECUTABLE).st

tar:
	-rm -f *~ $(OBJS) $(EXECUTABLE) $(DEPS) $(EXECUTABLE).st
	rm -f ../recon.tar.gz
	(cd ..; tar czf recon.tar.gz recon-0.08)
	

# Crea los archivos de dependencias de cada código fuente

%.d: %.c
	$(CC) -M $(CFLAGS) $(CPPFLAGS) $< > $@

%.d: %.cc
	$(CXX) -M $(CXXFLAGS) $(CPPFLAGS) $< > $@

%.d: %.C
	$(CXX) -M $(CXXFLAGS) $(CPPFLAGS) $< > $@


#	Actualiza las dependencias
depend: $(DEPS)
	@echo "Las dependencias estan actualizadas."

-include $(DEPS)

