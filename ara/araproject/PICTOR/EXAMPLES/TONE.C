/*
** TONE.C: Plays a series of tones.
*/

#include <pictor.h>

void main()
{
   int i;

   for(i = 110;i <= 880;i += 20)
      tone(i,1);

   for( ;i >= 110;i -= 20)
      tone(i,1);
}
