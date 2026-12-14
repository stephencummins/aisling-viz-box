#!/bin/zsh
# Test 31's host check of the desk page, on the Mac, under AddressSanitizer + UBSan: the page is drawn by the
# box's own desk.c in each look (PPM files in the folder given, or a temporary one), bad lines are refused, and
# drawing only what changed must leave the same picture as drawing it all.
#   zsh run.sh [folder for the pictures]
set -e
HERE=${0:A:h}
V=$HERE/../../viz-test31
O=${1:-$(mktemp -d)}
mkdir -p $O
cc -std=c11 -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined -I$V -o $O/render $HERE/render.c $V/desk.c $V/desk_art.c
$O/render $O
print -r -- "pictures: $O"
