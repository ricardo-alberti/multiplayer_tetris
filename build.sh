#!/bin/bash
set -e

echo "Building Multiplayer Tetris..."

rm -f tetris_server tetris_client

gcc src/tetris.c src/server.c -Wall -o tetris_server
gcc src/menu.c \
    -Isrc \
    -Iexternal/raylib/src \
    -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 \
    -Wall \
    -o menu
gcc src/tetris.c src/client.c \
    -Isrc \
    -Iexternal/raylib/src \
    -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 \
    -Wall \
    -o tetris_client

echo "Build successful!"
