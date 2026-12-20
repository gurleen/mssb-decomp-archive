#include "charPipeline/structures/dolphinString.h"

// .text:0x8009150C size:0x50
// The comparison stops when either string ends after an equal pair of bytes.
s8 Strcmp(char* str1, char* str2) {
    do {
        if ((s8)*str1 < (s8)*str2) {
            return 1;
        }
        if ((s8)*str1 > (s8)*str2) {
            return -1;
        }
        str1++;
        str2++;
    } while (*str1 && *str2);
    return 0;
}
