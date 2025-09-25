#include "alloc.h"
#include <string.h>

int main() {
    char *ptr = memalloc(sizeof(char)*6);
    strcpy(ptr, "Hello");
    printf("OUTPUT: %s\n", ptr); 

    return 0;
}