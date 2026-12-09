#include "arena.h"

t_arena	*arena_init(t_arena *a, size_t cap)
{
	a->cap = cap;
	a->used = 0;
	a->base = (uint8_t *) malloc(a->cap);
	if (!(a->base))
		assert(0 && "malloc failure");
	return (a);
}

void	*arena_alloc(t_arena *a, size_t n)
{
	void	*p;

	if (a->used + n > a->cap)
		assert(0 && "Arena limit reached!");
	p = a->base + a->used;
	a->used = a->used + n;
	while ((a->used % ALIGN))
		a->used += 1;
	return (p);
}

void	arena_reset(t_arena *a)
{
	a->used = 0;
}

void	arena_free(t_arena *a)
{
	free(a->base);
	a->base = NULL;
}
