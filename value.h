#pragma once

#include "arena.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

typedef enum 
{
	T_NIL, T_INT, T_BOOL, T_SYM, T_CONS, T_PRIM, T_LAMBDA
}	t_tag;

typedef struct s_value	t_value;
typedef struct s_sym
{
	char	*name;
}	t_sym;

typedef struct
{
	t_value	*car;
	t_value	*cdr;
}	t_cons;

struct s_value
{
	t_tag	tag;
	union
	{
		long	i;
		int	b;
		t_sym	*sym;
		t_cons	*cons;
		// TODO: T_PRIM, T_LAMBDA
	} as;
};

t_value	*make_nil(t_arena *a);

t_value	*make_int(t_arena *a, long i);
t_value	*make_bool(t_arena *a, int b);
t_value *make_sym(t_arena *a, const char *name);
t_value	*cons(t_arena *a, t_value *car, t_value *cdr);


t_value	*car(t_value *v);
t_value	*cdr(t_value *v);
int	is_nil(t_value *v);

void	print(t_value *v);
