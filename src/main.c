#include "arena.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CAPACITY 100

int main(void) {
    srand((unsigned)time(NULL));

    Arena *arena = ArenaAlloc(CAPACITY);
    if (!arena) {
        return -1;
    }

    for (U64 i = 0; i < 10; ++i) {
        U64 block_size = (U64)((rand() % 4) + 1);
        U64 start = ArenaPos(arena);

        U64 *block = ArenaPush(arena, block_size);
        if (block) {
            for (U64 j = 0; j < block_size; ++j) {
                block[j] = 1;
            }

            printf("Block start: %llu size: %llu first value: %llu ptr: %p\n",
                   (unsigned long long)start,
                   (unsigned long long)block_size,
                   (unsigned long long)block[0],
                   (void *)block);
        }
    }

    for (U64 i = 0; i < 10; ++i) {
        U64 *block = ArenaPop(arena);
        if (block) {
            printf("Popped ptr: %p\n", (void *)block);
        }
    }

    ArenaRelease(arena);
    return 0;
}
