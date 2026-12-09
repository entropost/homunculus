#include "value.h"

t_value	*make_nil(t_arena *a)
{
	t_value	*v;

	v = (t_value *) arena_alloc(a, sizeof(t_value));
	v->tag = T_NIL;
	return (v);
}

extern t_value	*g_nil;

t_value	*make_int(t_arena *a, long i)
{
	t_value	*v;

	v = (t_value *) arena_alloc(a, sizeof(t_value));
	v->tag = T_INT;
	v->as.i = i;
	return (v);
}

t_value	*make_bool(t_arena *a, int b)
{
	t_value	*v;

	v = (t_value *) arena_alloc(a, sizeof(t_value));
	v->tag = T_BOOL;
	v->as.b = b;
	return (v);
}

t_value *make_sym(t_arena *a, const char *name)
{
	t_value	*v;

	v = (t_value *) arena_alloc(a, sizeof(t_value));
	v->tag = T_SYM;
	v->as.sym = (t_sym *) arena_alloc(a, sizeof(t_sym));
	v->as.sym->name = arena_alloc(a, strlen(name) + 1);
	strcpy(v->as.sym->name, name);
	return (v);
}

t_value *cons(t_arena *a, t_value *car, t_value *cdr)
{
	t_value	*v;

	v = (t_value *) arena_alloc(a, sizeof(t_value));
	v->tag = T_CONS;
	v->as.cons = (t_cons *) arena_alloc(a, sizeof(t_cons));
	v->as.cons->car = car;
	v->as.cons->cdr = cdr;
	return (v);
}


t_value *car(t_value *v)
{
	assert(v->tag == T_CONS);
	return (v->as.cons->car);
}

t_value *cdr(t_value *v)
{
	assert(v->tag == T_CONS);
	return (v->as.cons->cdr);
}

int     is_nil(t_value *v)
{
	return (v == g_nil); // hmm? maybe this is not appropriate??
}

void	print(t_value *v)
{
	switch (v->tag)
	{
		case T_NIL:
			printf("()");
			break ;
		case T_SYM:
			printf("%s", v->as.sym->name);
			break ;
		case T_INT:
			printf("%ld", v->as.i);
			break ;
		case T_BOOL:
			printf("%s", (v->as.b ? "#t" : "#f"));
			break ;
		case T_CONS:
			printf("(");
			print(v->as.cons->car);
			if (is_nil(v->as.cons->cdr))
				printf(")");
			else if (v->as.cons->cdr->tag == T_CONS)
			{
				t_value	*t = v->as.cons->cdr;
				while (t->tag == T_CONS)
				{
					printf(" ");
					print(t->as.cons->car);
					t = t->as.cons->cdr;
				}
				if (!is_nil(t))
				{
					printf(" . ");
					print(t);
				}
				printf(")");
			}
			else
			{
				printf(" . ");
				print(v->as.cons->cdr);
				printf(")");
			}
			break;
		default:
			assert(0 && "NotImplemented?");
	}
}
