#!/bin/bash

gcc ./src/main.c -o launcher $(sdl2-config --cflags --libs)