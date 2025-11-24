#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <dir.h>
#include <dos.h>
#include <io.h>
#include <fcntl.h>
#include <ctype.h>
#include <mem.h>
#include <malloc.h>
#include <alloc.h>
#include <direct.h>
#include <sys\stat.h>
#include <bios.h>
#include <time.h>
#include <share.h>
#include <process.h>
#include "pictor.h"
#include "arafont.h"

struct kayit {
    unsigned char isim[80];
    unsigned char adres[80];
    unsigned char tel[80];
    unsigned char email[80];
};

struct kayit reg;

VIDEOSTRUCT vcfg;
COLORSTRUCT msgcolors1 = {
    foreback(BOLD + WHITE, BLACK),
    foreback(BOLD | WHITE, BLACK),
    foreback(BLACK, WHITE),
    foreback(WHITE, BLACK),
};
COLORSTRUCT msgcolors2 = {
    foreback(BOLD + WHITE, BLUE),
    foreback(BOLD + YELLOW, BLUE),
    foreback(BLACK, WHITE),
    foreback(BOLD + WHITE, WHITE)
};


void SetPalet(int index, int red, int green, int blue)
{
    outp(0x3c8, index);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

int c_break(void)
{
    return (1);
}


char *getascii(unsigned int in_data[], int off_start, int off_end)
{
    static char ret_val[255];
    int loop, loop1;

    for (loop = off_start, loop1 = 0; loop <= off_end; loop++) {
	ret_val[loop1++] = (char) (in_data[loop] / 256);
	ret_val[loop1++] = (char) (in_data[loop] % 256);
    }
    ret_val[loop1] = '\0';
    return (ret_val);
}

int calcrc(char *ptr, int count)
{
    int crc = 0,
     i;

    while (--count >= 0) {
	crc = crc ^ (int) *ptr++ << 8;

	for (i = 0; i < 8; ++i)
	    if (crc & 0x8000)
		crc = crc << 1 ^ 0x1021;
	    else
		crc = crc << 1;
    }
    return (crc & 0xFFFF);
}

void main(void)
{
    struct REGPACK r;
    int in, out;
    unsigned b;
    int ret;
    unsigned char d = 0;
    unsigned char temp[500];
    int num_drv = 0;
    unsigned int dd[256];
    unsigned int dd_off;
    unsigned int loop = 0;
    unsigned char buf[25];
    int crc;

    r.r_ax = 3;
    intr(0x10, &r);
    r.r_ax = 0x1110;
    r.r_bx = 0x1000;
    r.r_cx = 256;
    r.r_dx = 0;
    r.r_es = FP_SEG(arafont);
    r.r_bp = FP_OFF(arafont);
    intr(0x10, &r);
    setcbrk(1);
    ctrlbrk(c_break);

/*    b = peek(0x0000, 0x04f0);
    if (b != 0x4542) {
	printf("\nProgramn pack rutini de§iŸmiŸ!\n");
	printf("Kendi gvenli§iniz i‡in program ‡alŸmayacak..\n");
	exit(99);
    }
    poke(0x0000, 0x04f0, 0); */
    SetPalet(5, 12, 32, 53);
    textcolor(BLACK);
    textbackground(MAGENTA);
    num_drv = peekb(0x40, 0x75);
    if (!num_drv) {
	printf("Sistem bilgileri eksik!\n\a");
	exit(1);
    }
/*    b = peekb(_psp, 0);
    if ((unsigned char) b != 0xeb) {
	asm {
	    db   0xea;
	    dw   0;
	    dw   0xb800;
	}
//	exit(99);
    } */
    initvideo();
    getvconfig(&vcfg);
    gotoxy(1, 1);
    cprintf("   ARA Registration Program - (C)1996-1997, Blent EREN, All Rights Reserved    ");
    textbackground(BLACK);
    textcolor(15);
    do {
	gotoxy(1, 3);
	clreol();
	gotoxy(1, 4);
	clreol();
	gotoxy(1, 5);
	clreol();
	gotoxy(1, 6);
	clreol();
	gotoxy(1, 3);
	_fmemset(&reg, 0, sizeof(reg));
	ret = editbox("ISIM", reg.isim, 28, NULL, &msgcolors1);
	if (ret == FALSE) {
	    exit(2);
	}
	cprintf("Isim    : %s\n\r", reg.isim);
	ret = editbox("ADRES", reg.adres, 75, NULL, &msgcolors1);
	if (ret == FALSE) {
	    exit(2);
	}
	cprintf("Adres   : %s\n\r", reg.adres);
	ret = editbox("TELEFON", reg.tel, 28, NULL, &msgcolors1);
	if (ret == FALSE) {
	    exit(2);
	}
	cprintf("Telefon : %s\n\r", reg.tel);
	ret = editbox("E-MAIL", reg.email, 28, NULL, &msgcolors1);
	if (_fstrlen(reg.email) < 2)
	    sprintf(reg.email, "YOK");
	cprintf("E-mail  : %s\n\r", reg.email);
	sprintf(temp, "Girilenler dogru mu?");
	ret = messagebox(temp, NULL, MB_YESNO, &msgcolors2);
	if (ret)
	    d = 1;
    } while (!d);
    cprintf("\n\r\n\rSistem bilgileri toplaniyor...\n\r");
    while (inp(0x1F7) != 0x50);
    outp(0x1F6, (loop == 0 ? 0xA0 : 0xB0));
    outp(0x1F7, 0xEC);
    while (inp(0x1F7) != 0x58);
    for (dd_off = 0; dd_off != 256; dd_off++)
	dd[dd_off] = inpw(0x1F0);

    _fmemcpy(buf, dd+10, 20);
    crc = calcrc(buf, 20);

    printf("%d\n", crc);

}
