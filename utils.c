#include <stdio.h>
#include "utils.h"

void viderBuffer() {
    char c = 0;
    while (c != '\n') {
        c = getchar();
    }
}