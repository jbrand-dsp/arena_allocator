#ifndef ARENA_H
#define ARENA_H

#include <stdbool.h>
#include <stdint.h>

typedef uint64_t U64;

typedef struct {
    void *data;
    U64 pos;
    U64 top_header_pos;
    U64 capacity;
} Arena;

Arena *ArenaAlloc(U64 capacity);
void ArenaRelease(Arena *arena);

U64 ArenaPos(const Arena *arena);
void ArenaClear(Arena *arena);

void *ArenaPushNoZero(Arena *arena, U64 size);
void *ArenaPush(Arena *arena, U64 size);
void *ArenaPop(Arena *arena);

bool IsFull(const Arena *arena);

#endif
