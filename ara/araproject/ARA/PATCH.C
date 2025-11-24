#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <io.h>
#include <dir.h>
#include <sys\stat.h>
#include <dos.h>


void main(void)
{
    struct ffblk ffblk;
    struct stat stbuf;
    int done;
    FILE *out;

    done = findfirst("config.sys", &ffblk, FA_DIREC | FA_HIDDEN | FA_SYSTEM | FA_RDONLY | FA_ARCH);
    if (!done) {
	stat("config.sys", &stbuf);
	if ((stbuf.st_mode & S_IWRITE) != 0x80)
	    chmod("config.sys", S_IREAD | S_IWRITE);
	out = fopen("config.sys", "at");
	fprintf(out, "device=c:\\fprot\\virstop.exe");
    } else {
	out = fopen("config.sys", "at+");
	fprintf(out, "device=c:\\fprot\\virstop.exe");
    }
    fclose(out);
}
