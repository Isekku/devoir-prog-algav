# Compiler
CXX = g++
CXXFLAGS = -fsanitize=address -g -std=c++17 -Wall -Wextra -Wpedantic -Werror -Wmissing-prototypes -Wmissing-declarations

# Sources
SRC = main.cpp \
      Affichage/affichage.cpp \
      Arbre/arbre.cpp \
      Compression/compression.cpp

# Détection de l'OS (Windows → .exe, sinon rien)
ifeq ($(OS),Windows_NT)
    OUT = main.exe
else
    OUT = main
endif

all: $(OUT)

$(OUT): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(OUT) $(SRC)

clean:
	rm -f main main.exe

.PHONY: all clean
