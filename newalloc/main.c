#include "newalloc.h"
#include <stdio.h>

int main() {
    void *a = memman(64);
    printf("%p\n", a);
    memfree(a);
}