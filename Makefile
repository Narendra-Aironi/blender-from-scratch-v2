CC=g++

OPENGLLIB= -lGL
GLEWLIB= -lGLEW
GLFWLIB = -lglfw
LIBS=$(OPENGLLIB) $(GLEWLIB) $(GLFWLIB)
LDFLAGS=-L/opt/homebrew/lib 
CPPFLAGS=-I/opt/homebrew/include

BIN=modeler
SRCS=modeler.cpp gl_framework.cpp shader_util.cpp shape.cpp
INCLUDES=gl_framework.hpp shader_util.hpp modeler.hpp shape.hpp

all: $(BIN)

$(BIN): $(SRCS) $(INCLUDES)
	$(CC) $(CPPFLAGS) $(SRCS) -o $(BIN) $(LDFLAGS) $(LIBS)

clean:
	rm -f *~ *.o $(BIN)
