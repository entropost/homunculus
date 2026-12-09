#include <stdio.h>
#include "arena.h"
#include "value.h"

t_value	*g_nil;

t_arena	a[1];

void	print_val(t_value *v)
{
	print(v);
	printf("\n");
}

t_value	*append(t_value *l, t_value *r)
{
	if (is_nil(l))
		return (r);
	return (cons(a, car(l), append(cdr(l), r)));
}

int	main(void)
{
	arena_init(a, 1024);
	g_nil = make_nil(a);

	t_value	*one = make_int(a, 1);
	t_value	*two = make_int(a, 2);
	t_value	*three = make_int(a, 3);
	t_value	*four = make_int(a, 4);
	t_value *five = make_int(a, 5);
	t_value	*lst = cons(a, one, cons(a, two, cons(a, three, three)));
	t_value	*lst2 = cons(a, four, lst);
	t_value	*lst3 = cons(a, five, lst2);
	t_value	*dotted = cons(a, one, two);
	t_value	*s = make_sym(a, "foo");

	print_val(one);
	print_val(two);
	print_val(lst);
	print_val(dotted);
	print_val(s);

	assert(car(lst) == one);
	print_val(cdr(lst));
	print_val(cdr(dotted));
	print_val(lst2);
	print_val(lst3);

	print_val(append(cons(a, make_sym(a, "a"), cons(a, make_sym(a, "b"), g_nil)),
				cons(a, make_sym(a, "c"), cons(a, make_sym(a, "d"), g_nil))));
	arena_free(a);
	return (0);
}
