# Budowanie: make            (Windows/MSYS2: mingw32-make)
# Uruchomienie: ./gra        (z glownego katalogu projektu, zeby znalazl assets/)

CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Isrc
SRC      := $(wildcard src/*.cpp)

ifeq ($(OS),Windows_NT)
  TARGET := gra.exe
  # lokalna paczka raylib w libs/raylib/ (jesli istnieje), inaczej raylib z MSYS2
  ifneq ($(wildcard libs/raylib/include/raylib.h),)
    CXXFLAGS += -Ilibs/raylib/include
    LDFLAGS  += -Llibs/raylib/lib
  endif
  LDLIBS := -lraylib -lopengl32 -lgdi32 -lwinmm
else
  TARGET := gra
  LDLIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -f gra gra.exe

.PHONY: clean
