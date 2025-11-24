/*
** wputs.c
**
** Pictor, Version 1.51, Copyright (c) 1992-94 SoftCircuits
** Redistributed by permission.
*/

#include "pictor.h"

/*
** Writes a string to the current window.
*/
void wputs(char *str)
{
	while(*str)
		wputc(*str++);

} /* wputs */
