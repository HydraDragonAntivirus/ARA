/*
** vrepc.c
**
** Pictor, Version 1.51, Copyright (c) 1992-94 SoftCircuits
** Redistributed by permission.
*/

#include "pictor.h"

/*
** Prints a character at the current video position for the
** specified number of columns.
*/
void vrepc(char c,int count)
{
	int i;

	for(i = 0;i < count;i++)
		vputc(c);

} /* vrepc */
