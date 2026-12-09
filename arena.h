#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>

#define ALIGN 16

typedef struct
{
	uint8_t	*base;
	size_t	cap;
	size_t	used;
} t_arena;

t_arena	*arena_init(t_arena *a, size_t cap);
void	*arena_alloc(t_arena *a, size_t n);
void	arena_reset(t_arena *a);
void	arena_free(t_arena *a);
