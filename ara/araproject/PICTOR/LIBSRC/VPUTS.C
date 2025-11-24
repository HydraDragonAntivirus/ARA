/*
** vputs.c
**
** Pictor, Version 1.51, Copyright (c) 1992-94 SoftCircuits
** Redistributed by permission.
*/

#include "pictor.h"

/*
** Prints a string to the current video position, using the
** current color attribute.
*/
void vputs(char *str)
{
	while(*str)
		vputc(*str++);

} /* vputs */
