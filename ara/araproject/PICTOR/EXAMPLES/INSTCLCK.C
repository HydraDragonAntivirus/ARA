/*
** INSTCLCK.C: Installs an on-screen clock.
*/

#include <pictor.h>

void main()
{
   /* initialize library */
   initvideo();

   cls();
   installclock(1,1,foreback(BLACK,WHITE));

   setvpos(5,5);
   vputs("Press any key to move clock");
   kbdread();

   removeclock();
   cls();
   installclock(1,74,foreback(BLACK,WHITE));

   setvpos(5,5);
   vputs("Press any key to exit");
   kbdread();
}
