#include "arena.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEADER_SIZE_U64S (sizeof(allocation_header) / sizeof(U64))

typedef struct {
    U64 prev_header_pos;
    U64 payload_size;
} allocation_header;

Arena *ArenaAlloc(U64 capacity) {
    U64 *buffer = calloc(capacity, sizeof(*buffer));
    if (!buffer) {
        return NULL;
    }

    Arena *new_arena = calloc(1, sizeof(*new_arena));
    if (!new_arena) {
        free(buffer);
        return NULL;
    }

    new_arena->capacity = capacity;
    new_arena->pos = 0;
    new_arena->top_header_pos = UINT64_MAX;
    new_arena->data = buffer;
    return new_arena;
}

void ArenaRelease(Arena *arena) {
    if (!arena) {
        return;
    }

    free(arena->data);
    free(arena);
}

U64 ArenaPos(const Arena *arena) {
    if (!arena) {
        return 0;
    }

    return arena->pos;
}

void ArenaClear(Arena *arena) {
    if (!arena) {
        return;
    }

    arena->pos = 0;
    arena->top_header_pos = UINT64_MAX;
}

void *ArenaPushNoZero(Arena *arena, U64 size) {
    if (!arena || !arena->data) {
        return NULL;
    }

    U64 old_pos = arena->pos;
    if (size + old_pos > arena->capacity) {
        return NULL;
    }

    U64 *start_pos = ((U64 *)arena->data) + old_pos;
    arena->pos += size;
    return start_pos;
}

void *ArenaPush(Arena *arena, U64 size) {
    if (!arena || !arena->data) {
        return NULL;
    }

    U64 old_pos = arena->pos;
    if (size + old_pos + HEADER_SIZE_U64S > arena->capacity) {
        return NULL;
    }

    U64 *start_pos = ((U64 *)arena->data) + old_pos + HEADER_SIZE_U64S;

    allocation_header *header = (allocation_header *)((U64 *)arena->data + old_pos);
    header->prev_header_pos = arena->top_header_pos;
    header->payload_size = size;

    memset(start_pos, 0, size * sizeof(U64));

    arena->pos += HEADER_SIZE_U64S + size;
    arena->top_header_pos = old_pos;

    return start_pos;
}

void *ArenaPop(Arena *arena) {
    if (!arena) {
        return NULL;
    }

    if (arena->top_header_pos == UINT64_MAX) {
        return NULL;
    }

    allocation_header *header =
        (allocation_header *)((U64 *)arena->data + arena->top_header_pos);
    U64 *payload = ((U64 *)header + HEADER_SIZE_U64S);

    arena->pos = arena->top_header_pos;
    arena->top_header_pos = header->prev_header_pos;

    return payload;
}

bool IsFull(const Arena *arena) {
    if (!arena) {
        return false;
    }

    return arena->pos == arena->capacity;
}
