/*
** HPUTS.C: Writes a string using hputs.
*/

#include <pictor.h>

void main()
{
   /* initialize library */
   initvideo();

   setvpos(5,10);
   vcolor(foreback(BOLD+CYAN,BLUE));
   cls();

   hputs("~Retry, ~Abort, ~Fail, ~F~1=Help",
      foreback(BOLD+WHITE,BLUE));
}

