#!/bin/sh
# Builds the PC harness (the same game code as the Core2, with a pretend screen and finger).
cd "$(dirname "$0")"
g++ -std=gnu++11 -O2 -DWK_HOST -Wall -Wno-unused-function -o wkhost host.cpp ../../src/game/*.cpp ../../src/gen/*.cpp -lm
