#include <stdio.h>
#include <io.h>
#include <SYS\STAT.H>

void main(void)
{
   int out;

   out = creat("data.dat", S_IWRITE);
   _write(out, NULL, 2048);
   close(out);
}