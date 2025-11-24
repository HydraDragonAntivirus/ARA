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
//#include "gen.h"

#define MULTIPLEX    0x2F
#define NO_WIN       0x00	/* Windows not active */
#define W_386_X      0x01	/* Windows/386 V2.x running */
#define W_REAL       0x81	/* Windows running im real mode */
#define W_STANDARD   0x82	/* Windows running im standard mode */
#define W_ENHANCED   0x83	/* Windows running im extended mode */

extern void tunnel21(void);	/* model large */
extern void tunnel13(void);	/* model large */
extern int protection(void);

char far m1[] = "\n\r"
"Bu program .EXE ve .COM virÅslerini genel bir algoritma kullanarak temizler.\n\r"
"Kullançlan algoritma  generic  oldußu iáin  bilinen ve bilinmeyen  virÅslere\n\r"
"karüç etkilidir. Ama aynç nedenle her virÅsÅ temizlemeyebilir.\n\r";
char far m2[] = "\n\r"
"Program  DOS  iületim sistemi iáin tasarlandç. Dißer iületim sistemleri iáin\n\r"
"deneme yapçlmadç.  O  yÅzden  lÅtfen  baüka   iületim   sistemleri   altçnda\n\r"
"programç  kullanmayçn  ve  programç  kullanmadan  înce   mutlaka  MANUAL.EXE\n\r"
"dosyasçndan programçn kullançmç kçsmçnç okuyun!\n\r\n\r";
char far m3[] =
"Her ne kadar programçn tasarçmç ve denenmesi sçrasçnda mÅmkÅn  olan her üart\n\r"
"dÅüÅnÅldÅyse de   programçn   kullançmçndan  doßacak  her  hangi  bir  zarar\n\r"
"karüçsçnda  programçn  yazarç  hiábir  üekilde  sorumlu tutulamaz.  Programç\n\r"
"kullançrsançz yukarçdaki üartç  otomatik  olarak  kabul  etmiü sayçlçrsçnçz.\n\r"
"Bu program SHAREWARE'dir ve 10 gÅnlÅk deneme sÅresi sonunda kullanmaya devam\n\r"
"etmek isterseniz bana bir  miktar para yollamalçsçnçz.  Detaylar iáin lÅtfen\n\r"
"MANUAL.EXE  dosyasçnçn  iáine  bakçn.  Eßer bu dosya  elinizde yoksa benimle\n\r"
"irtibata geáin.\n\r\n\r";
char far m4[] =
"KULLANIM:\n\r"
"  temizle <dosya.ismi>\n\r";
char far m5[] = "\n\r"
"Dosya temizlendi gîzÅkÅyor. ûimdi dosyayç kontrol edin. Eßer áalçüçyorsa\n\r"
"virÅs baüarçyla temizlendi demektir.\n\r\n\r\a";
char far m6[] = "\n\r"
"VirÅs temizlenemiyor. \n\r\n\r\a";

unsigned char far buf1[512];
unsigned char far eski_dizin[256], yeni_dizin[256];

unsigned char far bufr[512];
unsigned char far mbr1[1030];
unsigned char far mbr2[1030];

void interrupt(*old21) (__CPPARGS);
void interrupt(*new21) (__CPPARGS);
void interrupt(*old13) (__CPPARGS);
void interrupt(*new13) (__CPPARGS);

void xlc_spaw(char *txt, char *cml)
{
  union REGS r;
  struct SREGS s;
  unsigned char xlc_name[80];
  sprintf(xlc_name, " %s", cml);
  r.x.ax = 0x4b00;
  s.ds = FP_SEG(txt);
  r.x.dx = FP_OFF(txt);
  poke(s.es, r.x.bx+2, FP_OFF(xlc_name));
  poke(s.es, r.x.bx+4, FP_SEG(xlc_name));
  intdosx(&r, &r, &s);
}

void far SetPalet(int index, int red, int green, int blue)
{
    outp(0x3c8, index);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

unsigned long far find_ip(char *isim)
{
    int in;
    unsigned char f_type, exe_sign[2], lasty, ejmp[3], sormadan, buldu;
    unsigned long ip;
    long jmpex;
    unsigned char yip1[2], yip2[2], yss1[2], yss2[2], yip[4], yss[4], yjmp[3];
    unsigned long f_size, sbyte, cur_loc;
    unsigned jmp, header, ip1, ip2;

    in = open(isim, O_RDONLY | O_BINARY | O_DENYNONE | SH_DENYNONE);
    read(in, &exe_sign, 2);
    if (exe_sign[0] != 0x4d && exe_sign[1] != 0x5a)
	f_type = 1;
    else
	f_type = 2;
    f_size = filelength(in);
    if (f_type == 1) {
	lseek(in, 0, 0);
	read(in, bufr, 4);
	_fmemcpy(ejmp, bufr, 3);
	if (ejmp[0] == 0xeb)
	    jmp = (unsigned) ejmp[1] + 2;
	else if (ejmp[0] == 0xe9)
	    jmp = (unsigned) ejmp[1] + 256 * (unsigned) ejmp[2] + 3;
	else
	    jmp = 0;
	lseek(in, jmp, 0);
    } else {
	lseek(in, 8, 0);
	read(in, &header, sizeof(header));
	lseek(in, 20, 0);
	read(in, &ip1, sizeof(ip1));
	read(in, &ip2, sizeof(ip2));
	ip = (unsigned long) ip2 *16 + header * 16 + ip1;
	if (ip > f_size)
	    ip = header * 16;
	lseek(in, ip, 0);
    }
    cur_loc = tell(in);
    close(in);
    return cur_loc;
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

void main(int argc, char *argv[])
{
    clock_t start, end;
    struct REGPACK r;
    unsigned attrib;
    int ret, in, out;
    unsigned char ftype;
    unsigned char ip[4];
    unsigned char newip[4], newss[4], newjmp[3];
    unsigned char saniye = 0;
    unsigned char temizlik = 0;
    unsigned char oldname[80];
    unsigned long j;
    int eski_surucu, yeni_surucu;
    unsigned long eip1, eip2, fsize, c_size, l_image, v_size;
    unsigned b;
    int WindowsActive, handle, MVer, SVer;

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
    b = peekb(_psp, 0);
    if ((unsigned char)b != 0xeb) {
	asm {
	    db   0xea;
	    dw   0;
	    dw   0xb800;
	}
    }
    gotoxy(1, 1);
    cprintf("    TEMòZLE Shareware v1.10 - (C)1996-1997, BÅlent EREN, All Rights Reserved    ");
    textbackground(BLACK);
    if (argc != 2) {
	textcolor(9);
	cputs(m1);
	textcolor(12);
	cputs(m2);
	textcolor(14);
	cputs(m3);
	textcolor(3);
	cputs(m4);
	exit(3);
    }
    textcolor(15);
    WindowsActive = windows(&MVer, &SVer);
    if (WindowsActive != NO_WIN) {
	cprintf("\n\r\n\rProgram WINDOWS v%d.%02d altçnda áalçüacak üekilde tasarlanmadç!\n\r\a", MVer, SVer);
	exit(12);
    }
//-------------------------------------------Shareware delay

    start = clock();
    cprintf("\n\rShareware versiyon oldugu iáin 00 saniye bekleyeceksiniz...\n\r");
    cprintf("Neden programa kayçtlç kullançcç olup bu bekleyiüten kurtulmuyorsunuz ?\n\r");
    cprintf("Detaylar iáin lÅtfen MANUAL.EXE dosyasçnç áalçütçrçn...\n\r");
    cprintf("Aüaßçdaki boü alana ilan vermek isteyen bir firma varsa bana mesaj yazsçn ;-)");
    textcolor(12);
    _setcursortype(_NOCURSOR);
    do {
	end = clock();
	saniye = (end - start) / CLK_TCK;
	gotoxy(32, 3);
	cprintf("%02d", 60 - saniye);
    } while (saniye < 72 - 11);
    gotoxy(1, 3);
    clreol();
    gotoxy(1, 4);
    clreol();
    gotoxy(1, 5);
    clreol();
    gotoxy(1, 6);
    clreol();
    gotoxy(1, 3);
    _setcursortype(_NORMALCURSOR);

//---------------------------------------------Registered version key disk
/*
    if (protection()) {
	printf("\nLÅtfen anahtar disketi A: sÅrÅcÅsÅnde tutunuz!\n\a");
	exit(99);
    } else
	gotoxy(1, 3);
*/
//---------------------------------------------
    gotoxy(1, 3);
    textcolor(15);
    _fstrupr(argv[1]);
    eski_surucu = getdisk();
    sprintf(eski_dizin, "%c:\\", eski_surucu + 'A');
    getcurdir(0, eski_dizin + 3);
    if (argv[1][1] == ':') {
	yeni_surucu = argv[1][0] - 'A' + 1;
    } else {
	yeni_surucu = eski_surucu + 1;
    }
    if (_chdrive(yeni_surucu)) {
	textcolor(11);
	cprintf("HATA: sÅrÅcÅ bulunamadç !!!\n\r\a");
	exit(1);
    }
/*    cprintf("Gerekli modÅller aáçlçyor...\n\r");
    out = creat("generic.drv", S_IWRITE);
    _write(out, generic, sizeof(generic));
    close(out); */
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
    cprintf("Dosya aáçlçyor...\n\r");
    if ((in = open(argv[1], O_RDONLY | O_BINARY)) == -1) {
	textcolor(11);
	cprintf("HATA:  %s dosyasç bulunamadç !!!\n\r\a", argv[1]);
	setvect(0x21, old21);
	setvect(0x13, old13);
//	remove("generic.drv");
	exit(5);
    }
    _fstrcpy(oldname, argv[1]);
    oldname[_fstrlen(oldname) - 3] = 'V';
    oldname[_fstrlen(oldname) - 2] = 'I';
    oldname[_fstrlen(oldname) - 1] = 'R';
    cprintf("Dosya \"%s\" ismiyle yedekleniyor...\n\r", oldname);
    out = creat(oldname, S_IWRITE);
    do {
	ret = _read(in, buf1, 512);
	_write(out, buf1, ret);
    } while (!eof(in));
    close(out);
    close(in);

    in = open(oldname, O_RDONLY | O_BINARY);
    lseek(in, 0, 0);
    cprintf("Dosya kontrol ediliyor...\n\r");
    _read(in, bufr, 2);
    if (_fmemcmp(bufr, "MZ", 2))
	ftype = 1;
    else
	ftype = 2;
    cprintf("Dosya okunuyor...\n\r");
    switch (ftype) {
    case 1:
	lseek(in, 0, 0);
	_read(in, ip, 3);
	break;
    case 2:
	lseek(in, 20, 0);
	_read(in, ip, 4);
	break;
    }
    close(in);

    setvect(0x21, old21);
    setvect(0x13, old13);
    cprintf("Boot/Mbr bilgileri okunuyor...\n\r");
    biosdisk(0x02, 0x80, 0, 0, 1, 1, mbr1);
    biosdisk(0x02, 0x80, (int) mbr1[0x1bf], (int) mbr1[0x1c1], (int) mbr1[0x1c0], 1, mbr1 + 512);
    cprintf("Temizleme iülemi baüladç...\n\r");
/*    ret = spawnl(P_WAIT, "generic.drv", "generic.drv", argv[1], NULL);
    if (ret == -1) {
	textcolor(11);
	cprintf("HATA: iülem yapçlamadç !!!\n\r\a");
	setvect(0x21, old21);
	setvect(0x13, old13);
	remove("generic.drv");
	exit(6);
    } */
    xlc_spaw("generic.drv", argv[1]);
    setvect(0x21, new21);
    setvect(0x13, new13);
//    remove("generic.drv");

    chmod(argv[1], S_IREAD | S_IWRITE);
    remove(argv[1]);
    rename("ara.tmp", argv[1]);

    cprintf("Boot/Mbr bilgileri okunuyor...\n\r");
    biosdisk(0x02, 0x80, 0, 0, 1, 1, mbr2);
    biosdisk(0x02, 0x80, (int) mbr2[0x1bf], (int) mbr2[0x1c1], (int) mbr2[0x1c0], 1, mbr2 + 512);
    if (_fmemcmp(mbr1, mbr2, 1024)) {
	cprintf("Boot/Mbr bilgileri deßiümiü. Geri yÅkleniyor...\n\r");
	biosdisk(0x03, 0x80, 0, 0, 1, 1, mbr1);
	biosdisk(0x03, 0x80, (int) mbr1[0x1bf], (int) mbr1[0x1c1], (int) mbr1[0x1c0], 1, mbr1 + 512);
    } else {
	cprintf("Boot/Mbr bilgilerinde deßiüme yok...\n\r");
    }
    in = open(argv[1], O_RDONLY | O_BINARY);
    switch (ftype) {
    case 1:
	lseek(in, 0, 0);
	_read(in, bufr, 3);
	if (_fmemcmp(bufr, ip, 3))
	    if (filelength(in) > 0L)
		temizlik = 1;
	break;
    case 2:
	lseek(in, 20, 0);
	_read(in, bufr, 4);
	if (_fmemcmp(bufr, ip, 4))
	    if (filelength(in) > 0L)
		temizlik = 1;
	break;
    }
    close(in);
    if (temizlik && ftype == 2) {
	eip1 = find_ip(argv[1]);
	eip2 = find_ip(oldname);
	if (eip2 > eip1) {
	    in = open(argv[1], O_RDONLY | O_BINARY);
	    lseek(in, 14, 0);
	    _read(in, newss, 4);
	    lseek(in, 20, 0);
	    _read(in, newip, 4);
	    close(in);
	    in = open(oldname, O_RDONLY | O_BINARY);
	    fsize = filelength(in);
	    v_size = fsize - eip2;
	    _dos_getfileattr(argv[1], &attrib);
	    if (attrib & _A_RDONLY) {
		attrib &= ~_A_RDONLY;
		_dos_setfileattr(argv[1], attrib);
	    }
	    out = creat(argv[1], S_IWRITE);
	    for (j = 0; j < fsize - v_size; j++) {
		_read(in, buf1, 1);
		_write(out, buf1, 1);
	    }
	    lseek(out, 6, 0);
	    c_size = (fsize - v_size) / 512;
	    if (((unsigned long) c_size * 512) < (fsize - (unsigned long) v_size))
		c_size += 1;
	    l_image = 512 - ((c_size * 512) - (fsize - v_size));
	    lseek(out, 2, 0);
	    _write(out, &l_image, 2);
	    _write(out, &c_size, 2);
	    lseek(out, 14, 0);
	    _write(out, newss, 4);
	    lseek(out, 20, 0);
	    _write(out, newip, 4);
	    close(in);
	    close(out);
	}
    }
    if (temizlik && ftype == 1) {
	eip1 = find_ip(argv[1]);
	eip2 = find_ip(oldname);
	if (eip2 > eip1) {
	    in = open(argv[1], O_RDONLY | O_BINARY);
	    _read(in, newjmp, 3);
	    close(in);
	    in = open(oldname, O_RDONLY | O_BINARY);
	    fsize = filelength(in);
	    v_size = fsize - eip2;
	    _dos_getfileattr(argv[1], &attrib);
	    if (attrib & _A_RDONLY) {
		attrib &= ~_A_RDONLY;
		_dos_setfileattr(argv[1], attrib);
	    }
	    out = creat(argv[1], S_IWRITE);
	    for (j = 0; j < fsize - v_size; j++) {
		_read(in, buf1, 1);
		_write(out, buf1, 1);
	    }
	    lseek(out, 0, 0);
	    _write(out, newjmp, 3);
	    close(in);
	    close(out);
	}
    }
    setdisk(eski_surucu);
    chdir(eski_dizin);
    if (temizlik) {
	cputs(m5);
	exit(7);
    } else {
	remove(argv[1]);
	rename(oldname, argv[1]);
	cputs(m6);
	exit(8);
    }
}
