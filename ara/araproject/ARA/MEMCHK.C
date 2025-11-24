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
#include "arafont.h"
#include "dosyacom.h"
#include "dosyaexe.h"

#define MULTIPLEX    0x2F
#define NO_WIN       0x00	/* Windows not active */
#define W_386_X      0x01	/* Windows/386 V2.x running */
#define W_REAL       0x81	/* Windows running im real mode */
#define W_STANDARD   0x82	/* Windows running im standard mode */
#define W_ENHANCED   0x83	/* Windows running im extended mode */

extern void tunnel21(void);	/* model large */
extern void tunnel13(void);	/* model large */

void interrupt(*old21) (__CPPARGS);
void interrupt(*new21) (__CPPARGS);
void interrupt(*old13) (__CPPARGS);
void interrupt(*new13) (__CPPARGS);

unsigned char *buf;
unsigned char isim1[20];
unsigned char isim2[20];

void far SetPalet(int index, int red, int green, int blue)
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

int far windows(int *MVersion, int *SVersion)
{
    union REGS regs;
    struct SREGS sregs;

    *MVersion = 0;
    *SVersion = 0;

    regs.x.ax = 0x1600;
    segread(&sregs);
    int86x(MULTIPLEX, &regs, &regs, &sregs);

    switch (regs.h.al) {
    case 0x01:
    case 0xFF:
	*MVersion = 2;
	*SVersion = 0;
	return W_386_X;

    case 0x00:
    case 0x80:
	regs.x.ax = 0x4680;
	int86x(MULTIPLEX, &regs, &regs, &sregs);
	if (regs.h.al == 0x80)
	    return NO_WIN;
	else {
	    regs.x.ax = 0x1605;
	    regs.x.bx = regs.x.si = regs.x.cx =
		sregs.es = sregs.ds = 0x0000;
	    regs.x.dx = 0x0001;
	    int86x(MULTIPLEX, &regs, &regs, &sregs);
	    if (regs.x.cx == 0x0000) {
		regs.x.ax = 0x1606;
		int86x(MULTIPLEX, &regs, &regs, &sregs);
		return W_REAL;
	    } else
		return W_STANDARD;
	}
    default:
	*MVersion = regs.h.al;
	*SVersion = regs.h.ah;
	return W_ENHANCED;
    }
}


int main(void)
{
    struct REGPACK r;
    int in, out;
    unsigned long fsize;
    unsigned b;
    int WindowsActive, handle, MVer, SVer;
    unsigned char v = 0;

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
	printf("\nProgramçn pack rutini deßiümiü!\n");
	printf("Kendi gÅvenlißiniz iáin program áalçümayacak..\n");
	exit(99);
    }
    poke(0x0000, 0x04f0, 0); */
    SetPalet(5, 12, 32, 53);
    textcolor(BLACK);
    textbackground(MAGENTA);
/*    b = peekb(_psp, 0);
    if ((unsigned char) b != 0xeb) {
	exit(99);
    } */
    gotoxy(1, 1);
    cprintf("     MEMCHK Shareware v1.00 - (C)1996-1997, BÅlent EREN, All Rights Reserved    ");
    textbackground(BLACK);
    textcolor(15);
    WindowsActive = windows(&MVer, &SVer);
    if (WindowsActive != NO_WIN) {
	cprintf("\n\r\n\rProgram WINDOWS v%d.%02d altçnda áalçüacak üekilde tasarlanmadç!\n\r\a", MVer, SVer);
	exit(12);
    }
    gotoxy(1, 3);
    textcolor(15);

    randomize();
    isim1[0] = random(26) + 65;
    isim1[1] = random(26) + 65;
    isim1[2] = random(26) + 65;
    isim1[3] = random(26) + 65;
    isim1[4] = random(26) + 65;
    isim1[5] = random(26) + 65;
    isim1[6] = random(26) + 65;
    isim1[7] = random(26) + 65;
    isim2[0] = random(26) + 65;
    isim2[1] = random(26) + 65;
    isim2[2] = random(26) + 65;
    isim2[3] = random(26) + 65;
    isim2[4] = random(26) + 65;
    isim2[5] = random(26) + 65;
    isim2[6] = random(26) + 65;
    isim2[7] = random(26) + 65;
    _fstrcat(isim1, ".COM\0");
    _fstrcat(isim2, ".EXE\0");

    cprintf("Yem dosyalarç sisteme bçrakçlçyor...\n\r");
    out = creat(isim1, S_IWRITE);
    _write(out, dosyacom, sizeof(dosyacom));
    close(out);
    out = creat(isim2, S_IWRITE);
    _write(out, dosyaexe, sizeof(dosyaexe));
    close(out);
    cprintf("Yem dosyalarç iületiliyor...\n\r");
    spawnl(P_WAIT, isim1, isim1, NULL);
    spawnl(P_WAIT, isim2, isim2, NULL);
    cprintf("INT 21h adresi tespit ediliyor...\n\r");
    old21 = getvect(0x21);
    cprintf("INT 21h kernel adresi tesbit ediliyor...\n\r");
    tunnel21();
    new21 = getvect(0x21);
    cprintf("INT 13h adresi tespit ediliyor...\n\r");
    old13 = getvect(0x13);
    cprintf("INT 13h kernel adresi tesbit ediliyor...\n\r");
    tunnel13();
    new13 = getvect(0x13);
    cprintf("Yem dosyalarç kontrol ediliyor...\n\r");
    in = open(isim1, O_RDONLY | O_BINARY);
    fsize = filelength(in);
    if (fsize != sizeof(dosyacom)) {
	textcolor(11);
	cprintf("Dosya boyutu deßiümiü. Hafçzada aktif bir .COM virusÅ var!\n\r\a");
	textcolor(13);
	cprintf("LÅtfen %s isimli dosyayç incelenmesi iáin bana yollayçn.\n\r", isim1);
	textcolor(15);
	v = 1;
    }
    buf = malloc(sizeof(dosyacom));
    if (buf == NULL) {
	textcolor(15);
	cprintf("Detaylç inceleme iáin hafçza yetersiz!\n\r");
	close(in);
    } else {
	read(in, buf, sizeof(dosyacom));
	close(in);
	if (_fmemcmp(buf, dosyacom, sizeof(dosyacom))) {
	    textcolor(11);
	    cprintf("%s yem dosyasç deßiümiü! Hafçzada aktif bir .COM virÅsÅ var!\n\r\a", isim1);
	    textcolor(13);
	    cprintf("LÅtfen %s isimli dosyayç incelenmesi iáin bana yollayçn.\n\r", isim1);
	    textcolor(15);
	    v = 1;
	}
	free(buf);
    }
    in = open(isim2, O_RDONLY | O_BINARY);
    fsize = filelength(in);
    if (fsize != sizeof(dosyaexe)) {
	textcolor(11);
	cprintf("Dosya boyutu deßiümiü. Hafçzada aktif bir .EXE virÅsÅ var!\n\r\a");
	textcolor(13);
	cprintf("LÅtfen %s isimli dosyayç incelenmesi iáin bana yollayçn.\n\r", isim2);
	textcolor(15);
	v = 1;
    }
    buf = malloc(sizeof(dosyaexe));
    if (buf == NULL) {
	textcolor(15);
	cprintf("Detaylç inceleme iáin hafçza yetersiz!\n\r");
	close(in);
    } else {
	read(in, buf, sizeof(dosyaexe));
	close(in);
	if (_fmemcmp(buf, dosyaexe, sizeof(dosyaexe))) {
	    textcolor(11);
	    cprintf("%s yem dosyasç deßiümiü! Hafçzada aktif bir .EXE virÅsÅ var!\n\r\a", isim2);
	    textcolor(13);
	    cprintf("LÅtfen %s isimli dosyayç incelenmesi iáin bana yollayçn.\n\r", isim2);
	    textcolor(15);
	    v = 1;
	}
	free(buf);
    }
    if (!v) {
	cprintf("Yem dosyalarç sistemden siliniyor...\n\r");
	remove(isim1);
	remove(isim2);
	cprintf("INT 21h adresi geri yÅkleniyor...\n\r");
	setvect(0x21, old21);
	cprintf("INT 13h adresi geri yÅkleniyor...\n\r");
	setvect(0x13, old13);
	textcolor(10);
	cprintf("\n\rHafçza temiz gîzÅkÅyor!\n\r");
	exit(0);
    } else {
	cprintf("Hafçzadaki virÅs üu anda etkisiz hale getirildi...\n\r");
	cprintf("Yem dosyalarçnç incelenmesi iáin bana yollamayç unutmayçn!\n\r");
	textcolor(12);
	cprintf("\n\rHafçzada virÅs bulundu!\n\r\a");
	exit(1);
    }
    return 0;
}
