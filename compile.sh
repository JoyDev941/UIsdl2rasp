#!/bin/bash

gcc main.c src/renderer.c src/events.c src/system.c -Iinclude -o launcher $(sdl2-config --cflags --libs) -lSDL2_image