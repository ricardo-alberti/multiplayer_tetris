#!/bin/bash

rm -f multiplayer_tetris
gcc src/main.c -Wall -Werror -o multiplayer_tetris &&

./multiplayer_tetris
