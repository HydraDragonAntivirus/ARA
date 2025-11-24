/*
** comwrite.c
**
** Pictor, Version 1.51, Copyright (c) 1992-94 SoftCircuits
** Redistributed by permission.
*/

#include "comlib.h"

/*
** Writes count bytes to the communications port.
** Returns 0 if successful, -1 if error.
*/
int comwrite(char *buffer,int count)
{
	int i;

	for(i = 0;i < count;i++) {
		if(computc(buffer[i]))
			return(-1);
	}
	return(0);

} /* comwrite */
