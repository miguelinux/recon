# Opciones
# Hacer depuraciones (s/n) [debug]
DEPURACION = s

# Compiladores

CC = gcc
CXX = g++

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
CFLAGS += -pipe -Wall -DLINUX -Dlinux -DLinux

CXXFLAGS =  $(CFLAGS)

CPPFLAGS = $(GTKMM_FLAGS) $(GDK_PIXBUF_FLAGS) -I$(COMMON_SUBDIR) $(TINA_FLAGS) $(SVS_FLAGS) $(ARIA_FLAGS)

LDLIBS = $(GTKMM_LIBS) $(GDK_PIXBUF_LIBS) $(SVS_LIBS) $(ARIA_LIBS) $(SVD_LIBS) $(GLAREA_LIBS)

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

ARIA_DIR = /usr/local/robot/Aria
ARIA_FLAGS = -I$(ARIA_DIR)/include  
ARIA_LIBS = -L$(ARIA_DIR)/lib -lAria

LINALG_DIR = /usr/lib/LinAlg

SVD_LIBS = $(COMMON_DIR)/Svd2.o $(COMMON_DIR)/LinAlgIntf.o $(LINALG_DIR)/libla.a

SVS_DIR = /usr/local/robot/svs-2.3
SVS_FLAGS = -I$(SVS_DIR)/src  
SVS_LIBS = -L$(SVS_DIR)/bin -lsvs -lsvscalc -lsvscap

TINA_FLAGS = -I$(TINA_INCLUDEDIR)  
TINA_LIBS =  $(TINA_GRAPHIX_LIB) -ltinavision -ltinamath -ltinasys -ltinatools -ltinadraw -ltinafile -ltinatv 
TINA_OBJS = $(TINA_LIBDIR)/libtinavision.a $(TINA_LIBDIR)/libtinamath.a $(TINA_LIBDIR)/libtinasys.a  

COMMON_SUBDIR = ..
COMMON_DIR = $(COMMON_SUBDIR)/common
COMMON_OBJS = $(COMMON_DIR)/canvas.o $(COMMON_DIR)/dib.o $(COMMON_DIR)/color.o \
	$(COMMON_DIR)/geometer.o $(COMMON_DIR)/LaserLines.o $(COMMON_DIR)/StereoCam.o \
	$(COMMON_DIR)/point3d.o $(COMMON_DIR)/DPPTU.o $(COMMON_DIR)/ReProjector.o \
	$(COMMON_DIR)/G410.o $(COMMON_DIR)/BodyEye.o $(COMMON_DIR)/Match.o \
	$(COMMON_DIR)/MotionEst.o $(COMMON_DIR)/LaserCanvas.o $(COMMON_DIR)/filters.o \
	$(COMMON_DIR)/susan.o 

#	 $(COMMON_DIR)/vectores.o \
#	
#SVDLIBS = ../common/MeschachIntf.o 
#
#RTRACKLIBS = ../common/MiniRtrackIntf.o 
#	../common/vectores.o ../common/FloodFill3D.o ../common/glcanvas.o 
#	../common/TrackingT.o ../common/TLie.o \
#
##########################################################################

all: $(EXECUTABLE)

$(EXECUTABLE): $(DEPS) $(OBJS)
	@rm -f $(EXECUTABLE)
	$(CXX) $(CXXFLAGS) $(LDLIBS) $(OBJS) $(COMMON_OBJS) $(TINA_OBJS) -o $(EXECUTABLE) 
	
#	$(TINALIBDIR)libtinavision.a $(TINALIBDIR)libtinamath.a $(TINALIBDIR)libtinasys.a  

#	Borra los archivos binarios hechos
clean:
	-rm -f $(OBJS) $(EXECUTABLE) $(DEPS)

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

laser.so: $(DEPS) $(OBJS)
	        $(CXX) $(LDLIBS) -shared -Xlinker -soname -Xlinker $@ -o $@ $(OBJS)

-include $(DEPS)

