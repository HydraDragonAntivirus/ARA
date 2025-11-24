/*
** wcolor.c
**
** Pictor, Version 1.51, Copyright (c) 1992-94 SoftCircuits
** Redistributed by permission.
*/

#include <stdio.h>
#include "pictor.h"


/*
** Sets the default color for the current window pane.
*/
void wcolor(int color)
{
	if(_PL_winhead != NULL)
		_PL_winhead->panes[_PL_winhead->currpane].color = color;

} /* wcolor */
