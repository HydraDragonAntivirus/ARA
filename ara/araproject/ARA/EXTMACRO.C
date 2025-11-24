#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <process.h>
#include <io.h>
#include <dos.h>
#include <dir.h>


void main(void)
{
    struct ffblk ffblk;
    int done;
    done = findfirst("*.doc", &ffblk, 0);
    while (!done) {
	spawnlp(P_WAIT, "lwm.com", "lwm.com", ffblk.ff_name, NULL);
	done = findnext(&ffblk);
    }
    done = findfirst("*.dot", &ffblk, 0);
    while (!done) {
	spawnlp(P_WAIT, "lwm.com", "lwm.com", ffblk.ff_name, NULL);
	done = findnext(&ffblk);
    }
}
