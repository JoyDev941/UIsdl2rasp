#!/bin/bash

clang ./src/main.c -o launcher $(pkg-config --cflags --libs sdl2 SDL2_image)