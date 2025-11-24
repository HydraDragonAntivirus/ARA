#include <stdio.h>
#include <dos.h>
#include <conio.h>
#include <bios.h>
#include <stdlib.h>
#include <mem.h>
#include <dos.h>
#include <io.h>
#include <SYS\STAT.H>
#include <FCNTL.H>
#include <process.h>
#include <ctype.h>
#include "arafont.h"
#include "pictor.h"

#define MULTIPLEX    0x2F
#define NO_WIN       0x00
#define W_386_X      0x01
#define W_REAL       0x81
#define W_STANDARD   0x82
#define W_ENHANCED   0x83

int mainloop = TRUE;
int imza = 0xAA55;
unsigned char HEDEF = 0;
unsigned char OKU = 0;
unsigned char SAKLA = 0;
unsigned char SIFIROKU = 0;
//unsigned char LITE = 0;
unsigned char MBR[520];
unsigned char BOOT[520];
unsigned char PP[16];
unsigned char PP1[16];
unsigned char PP2[16];
unsigned char PP3[16];
unsigned char PP4[16];
unsigned sig;
unsigned char surucu;
unsigned long sektors;
unsigned char prg_imza[334] = "ARAboot Generic Boot Utility v1.2, (C)1996-97,BÅlent EREN, All Rights Reserved";
unsigned char makina[111];
int tunnel = 0;
unsigned char hard_serial[20];
//unsigned char *sifir = NULL;

typedef struct {
    unsigned char seconds;	/* AT Real Time Clock (RTC): Seconds */
    unsigned char secalrm;	/* AT RTC: Seconds Alarm */
    unsigned char minutes;	/* AT RTC: Minutes */
    unsigned char minalrm;	/* AT RTC: Minutes Alarm */
    unsigned char hours;	/* AT RTC: Hours */
    unsigned char hrsalrm;	/* AT RTC: Hours Alarm */
    unsigned char dayofweek;	/* AT RTC: day of week */
    unsigned char dayofmon;	/* AT RTC: day of month */
    unsigned char month;	/* AT RTC: month */
    unsigned char year;		/* AT RTC: year */
    unsigned char aregister;	/* STATUS REGISTER A */
    unsigned char bregister;	/* STATUS REGISTER B */
    unsigned char cregister;	/* STATUS REGISTER C */
    unsigned char dregister;	/* STATUS REGISTER D */
    unsigned char diagnostic;	/* Diagnostics status byte */
    unsigned char shutdown;	/* Shutdown status byte */
    unsigned char diskettes;	/* A & B diskette types */
    unsigned char reserved1;	/* undefined */
    unsigned char harddrive;	/* C & D hard drive types */
    unsigned char reserved2;	/* undefined */
    unsigned char equipment;	/* equipment byte */
    unsigned char lowbyte;	/* low byte of base memory */
    unsigned char highbyte;	/* high byte of base memory */
    /* 100h = 256k, 200h = 512k, 280h = 640k */
    unsigned char extlow;	/* low byte of extended memory */
    unsigned char exthigh;	/* high byte of extended memory */
    /* 200h=512k;400h=1024k;etc to 3c00h=15360k */
    unsigned char drivec;	/* more data on drive c */
    unsigned char drived;	/* more data on drive d */
    unsigned char reserved[19];	/* reserved */
    unsigned checksum;
    unsigned char extlow1;	/* same as extlow */
    unsigned char exthigh1;	/* same as exthigh */
    unsigned char century;	/* binary coded decimal value for century */
    /* 19h = 1900 for example */
    unsigned char infoflag;	/* bit 7 set = top 128k installed */
    unsigned char info[12];
} CMOS;

CMOS cmosdata;
#define	CMOS_ADDR	0x70	/* address port of CMOS */
#define	CMOS_DATA	0x71	/* data port for CMOS */

void interrupt(*old13) (__CPPARGS);
void interrupt(*new13) (__CPPARGS);
void interrupt(*old21) (__CPPARGS);
void interrupt(*new21) (__CPPARGS);

extern void tunnel21(void);	/* model large */
extern void tunnel13(void);	/* model large */
extern int protection(void);

unsigned char far ara_boot[512] = {
    0xEB, 0x29, 0x90, 0x49, 0x42, 0x4D, 0x20, 0x41, 0x52, 0x41, 0x20, 0x00, 0x02, 0x01, 0x01,
    0x00, 0x02, 0xE0, 0x00, 0x40, 0x0B, 0xF0, 0x09, 0x00, 0x12, 0x00, 0x02, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x8C, 0xC8,
    0xFA, 0x8E, 0xD0, 0xBC, 0x00, 0x7C, 0xFB, 0xFC, 0x8E, 0xD8, 0xBE, 0x51, 0x7C, 0x90, 0xBB,
    0x07, 0x00, 0xAC, 0x3C, 0x24, 0x74, 0x06, 0xB4, 0x0E, 0xCD, 0x10, 0xEB, 0xF5, 0x2B, 0xC0,
    0xCD, 0x16, 0xCD, 0x19, 0xEB, 0xFE, 0x0D, 0x0A, 0x41, 0x52, 0x41, 0x62, 0x6F, 0x6F, 0x74,
    0x20, 0x61, 0x6E, 0x74, 0x69, 0x2D, 0x76, 0x69, 0x72, 0x81, 0x73, 0x20, 0x70, 0x72, 0x6F,
    0x67, 0x72, 0x61, 0x6D, 0x20, 0x28, 0x63, 0x29, 0x31, 0x39, 0x39, 0x35, 0x2C, 0x20, 0x42,
    0x81, 0x6C, 0x65, 0x6E, 0x74, 0x20, 0x45, 0x52, 0x45, 0x4E, 0x2E, 0x0D, 0x0A, 0x42, 0x75,
    0x20, 0x64, 0x69, 0x73, 0x6B, 0x65, 0x74, 0x69, 0x6E, 0x20, 0x69, 0x87, 0x69, 0x6E, 0x64,
    0x65, 0x20, 0x73, 0x69, 0x73, 0x74, 0x65, 0x6D, 0x69, 0x20, 0x61, 0x87, 0x6D, 0x61, 0x6B,
    0x20, 0x69, 0x87, 0x69, 0x6E, 0x20, 0x67, 0x65, 0x72, 0x65, 0x6B, 0x6C, 0x69, 0x20, 0x62,
    0x69, 0x6C, 0x67, 0x69, 0x6C, 0x65, 0x72, 0x20, 0x79, 0x6F, 0x6B, 0x2E, 0x0D, 0x0A, 0x44,
    0x65, 0x76, 0x61, 0x6D, 0x20, 0x65, 0x74, 0x6D, 0x65, 0x6B, 0x20, 0x69, 0x87, 0x69, 0x6E,
    0x20, 0x6C, 0x81, 0x74, 0x66, 0x65, 0x6E, 0x20, 0x73, 0x69, 0x73, 0x74, 0x65, 0x6D, 0x20,
    0x64, 0x69, 0x73, 0x6B, 0x65, 0x74, 0x69, 0x6E, 0x69, 0x7A, 0x69, 0x20, 0x73, 0x81, 0x72,
    0x81, 0x63, 0x81, 0x79, 0x65, 0x20, 0x74, 0x61, 0x6B, 0x61, 0x72, 0x61, 0x6B, 0x20, 0x62,
    0x69, 0x72, 0x20, 0x74, 0x75, 0x73, 0x61, 0x20, 0x62, 0x61, 0x73, 0x69, 0x6E, 0x2E, 0x2E,
    0x2E, 0x0D, 0x0A, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x55, 0xAA};

unsigned char far ara_mbr[512] = {
    0xFA, 0x2B, 0xC0, 0x8E, 0xD0, 0xBC, 0x00, 0x7C, 0x8E, 0xC0, 0x8E, 0xD8, 0x8B, 0xF4, 0xBF,
    0x00, 0x06, 0xFC, 0xB9, 0x00, 0x01, 0xF3, 0xA5, 0xFB, 0xEA, 0x1D, 0x06, 0x00, 0x00, 0xB9,
    0x04, 0x00, 0xBE, 0xBE, 0x07, 0x2B, 0xED, 0x80, 0x3C, 0x80, 0x75, 0x05, 0x8B, 0xEE, 0x40,
    0xEB, 0x05, 0x80, 0x3C, 0x00, 0x75, 0x4B, 0x83, 0xC6, 0x10, 0xE2, 0xEC, 0x3D, 0x01, 0x00,
    0x74, 0x07, 0x77, 0x3F, 0xCD, 0x18, 0xEB, 0x53, 0x90, 0xE9, 0x82, 0x00, 0xBF, 0x03, 0x00,
    0x8B, 0x56, 0x00, 0x8B, 0x4E, 0x02, 0xBB, 0x00, 0x7C, 0xB8, 0x01, 0x02, 0x57, 0xCD, 0x13,
    0x5F, 0x73, 0x0A, 0x2B, 0xC0, 0xCD, 0x13, 0x4F, 0x75, 0xE7, 0xEB, 0x14, 0x90, 0xBF, 0xFE,
    0x7D, 0x81, 0x3D, 0x55, 0xAA, 0x75, 0x14, 0xE8, 0x26, 0x00, 0x8B, 0xF5, 0xEA, 0x00, 0x7C,
    0x00, 0x00, 0xBE, 0xF7, 0x06, 0xEB, 0x0A, 0xBE, 0xDF, 0x06, 0xEB, 0x05, 0xBE, 0x16, 0x07,
    0xEB, 0x00, 0xAC, 0x3C, 0x24, 0x74, 0x09, 0xBB, 0x07, 0x00, 0xB4, 0x0E, 0xCD, 0x10, 0xEB,
    0xF2, 0xEB, 0xFE, 0xD9, 0xEC, 0x07, 0x49, 0x1F, 0x79, 0x8B, 0xC7, 0x49, 0x07, 0x78, 0x3B,
    0xC3, 0x3D, 0x62, 0x62, 0x44, 0x28, 0xC3, 0x7F, 0x1B, 0x6B, 0xF6, 0xC2, 0x41, 0x03, 0xF6,
    0x82, 0xC5, 0x77, 0x8A, 0x4F, 0x82, 0x3A, 0x77, 0x85, 0x4F, 0x82, 0x39, 0x77, 0x95, 0x4F,
    0x82, 0x38, 0x3C, 0xD8, 0x04, 0x90, 0x90, 0xBE, 0x99, 0x06, 0x8B, 0xFE, 0xB9, 0x2F, 0x00,
    0x41, 0xD1, 0xE9, 0xAD, 0x35, 0xC7, 0xC7, 0xAB, 0xE2, 0xF9, 0xE9, 0x69, 0xFF, 0x49, 0x6E,
    0x76, 0x61, 0x6C, 0x69, 0x64, 0x20, 0x70, 0x61, 0x72, 0x74, 0x69, 0x74, 0x69, 0x6F, 0x6E,
    0x20, 0x74, 0x61, 0x62, 0x6C, 0x65, 0x24, 0x45, 0x72, 0x72, 0x6F, 0x72, 0x20, 0x6C, 0x6F,
    0x61, 0x64, 0x69, 0x6E, 0x67, 0x20, 0x6F, 0x70, 0x65, 0x72, 0x61, 0x74, 0x69, 0x6E, 0x67,
    0x20, 0x73, 0x79, 0x73, 0x74, 0x65, 0x6D, 0x24, 0x4D, 0x69, 0x73, 0x73, 0x69, 0x6E, 0x67,
    0x20, 0x6F, 0x70, 0x65, 0x72, 0x61, 0x74, 0x69, 0x6E, 0x67, 0x20, 0x73, 0x79, 0x73, 0x74,
    0x65, 0x6D, 0x24, 0x41, 0x52, 0x41, 0x62, 0x6F, 0x6F, 0x74, 0x20, 0x4D, 0x42, 0x52, 0x20,
    0x28, 0x63, 0x29, 0x31, 0x39, 0x39, 0x35, 0x2C, 0x20, 0x42, 0x81, 0x6C, 0x65, 0x6E, 0x74,
    0x20, 0x45, 0x52, 0x45, 0x4E, 0x2E, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x01, 0x01, 0x00,
    0x06, 0x0F, 0x3F, 0x98, 0x3F, 0x00, 0x00, 0x00, 0x31, 0x5A, 0x02, 0x00, 0x00, 0x00, 0x01,
    0x99, 0x05, 0x0F, 0xFF, 0xFE, 0x70, 0x5A, 0x02, 0x00, 0xA0, 0x61, 0x0D, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x55, 0xAA};

unsigned char sys_name[][10] = {
    "UNUSED",
    "DOS-12",
    "XENIX",
    "XENIX",
    "DOS-16",
    "EXTEND",
    "BIGDOS",
    "HPFS",
    "SPLIT",
    "???",
    "BOOTMGR"
};

struct {
    unsigned char header[334];
    unsigned char cmos[64];
    unsigned char makina[111];
    unsigned char d;
    unsigned char mbr[512];
    unsigned char boot[512];
    int crc;
} d_info;

VIDEOSTRUCT vcfg;
COLORSTRUCT menucolors = {
    foreback(BLACK, CYAN),
    foreback(BOLD + WHITE, CYAN),
    foreback(BOLD + CYAN, BLUE),
    foreback(BOLD + WHITE, BLUE)
};
COLORSTRUCT msgcolors1 = {
    foreback(BOLD + WHITE, RED),
    foreback(BOLD + YELLOW, RED),
    foreback(BLACK, WHITE),
    foreback(BOLD + WHITE, WHITE)
};
COLORSTRUCT msgcolors2 = {
    foreback(BOLD + WHITE, BLUE),
    foreback(BOLD + YELLOW, BLUE),
    foreback(BLACK, WHITE),
    foreback(BOLD + WHITE, WHITE)
};

void SetCMOS(unsigned char *cm)
{				/* write CMOS data (40 bytes) */
    unsigned unsigned char j, byte;
    for (j = 0; j < 40; j++) {
	disable();		         /* disable interrupts */
	outportb(CMOS_ADDR, j+10);       /* specify byte to get */
	outportb(CMOS_DATA, cm[j]);      /* set data */
	enable();		         /* enable interrupts */
    }
}

void GetCMOS(unsigned char *cmosdata)
{				/* read CMOS data (64 bytes) */
    unsigned unsigned char j, byte;
    for (j = 0; j < 64; j++) {
	disable();		/* disable interrupts */
	outportb(CMOS_ADDR, j);	/* specify byte to get */
	byte = inportb(CMOS_DATA);	/* get data */
	enable();		/* enable interrupts */
	*cmosdata++ = byte;	/* save CMOS data */
    }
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

int windows(int *MVersion, int *SVersion)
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


int handler(int errval, int ax, int bp, int si)
{
    ax = ax;
    bp = bp;
    si = si;
    messagebox("Donançm hatasç tespit edildi!", "HATA", MB_OK, &msgcolors1);
    hardretn(errval);
    return (errval);
}

void terminate(void)
{
    mainloop = FALSE;
}

void f_hard(void)
{
    unsigned int dd[256];
    unsigned int dd_off;
    unsigned int loop = 0;
    union REGS registers;
    int num_drv = 0;
    char temp[200];
    char m1[] =
    "Sistemde geáerli hard disk bulunamadç. Eßer sisteminizde bir sabit disk\n"
    "varsa bu SCSI yada benzeri bir kontrol sistemi ile yînetiliyor demektir.\n"
    "ARAboot programç bu sistemleri desteklememektedir!";
    char m2[] =
    "Sistemde birden fazla hard disk bulundu. ARAboot programç yalnçz ilk\n"
    "sabit disk Åzerinde iülem yapacaktçr!";

    num_drv = peekb(0x40, 0x75);
    if (!num_drv) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }
    if (num_drv > 1) {
	messagebox(m2, "UYARI", MB_OK, &msgcolors1);
    }
    while (inp(0x1F7) != 0x50);
    outp(0x1F6, (loop == 0 ? 0xA0 : 0xB0));
    outp(0x1F7, 0xEC);
    while (inp(0x1F7) != 0x58);
    for (dd_off = 0; dd_off != 256; dd_off++)
	dd[dd_off] = inpw(0x1F0);
    registers.h.ah = 0x8;
    registers.h.dl = 0x80;
    int86(0x13, &registers, &registers);
    if (registers.x.cflag) {
	messagebox("Hard disk bilgileri okunamadç!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    wopen(4, 4, 18, 74, foreback(BLACK, WHITE), NULL);
    wtitle("DRIVE 0");
    wputs("\n\n");
    sprintf(temp, " Model Number______________________: %s\n", getascii(dd, 27, 46));
    wputs(temp);
    sprintf(temp, " Serial Number_____________________: %s\n", getascii(dd, 10, 19));
    wputs(temp);
    sprintf(temp, " Controller Revision Number________: %s\n\n", getascii(dd, 23, 26));
    wputs(temp);
    sprintf(temp, " Able to do Double Word Transfer___: %6s\n", (dd[48] == 0 ? "No" : "Yes"));
    wputs(temp);
    sprintf(temp, " Controller type___________________:   %04X\n", dd[20]);
    wputs(temp);
    sprintf(temp, " Controller buffer size (bytes)____: %6u\n", dd[21] * 512);
    wputs(temp);
    sprintf(temp, " Number of ECC bytes transferred___: %6u\n", dd[22]);
    wputs(temp);
    sprintf(temp, " Number of sectors per interrupt___: %6u\n\n", dd[47]);
    wputs(temp);
    sprintf(temp, " Number of Cylinders (Fixed)_______: %6u\n", dd[1]);
    wputs(temp);
    sprintf(temp, " Number of Heads___________________: %6u\n", dd[3]);
    wputs(temp);
    sprintf(temp, " Number of Sectors per Track_______: %6u\n\n", dd[6]);
    wputs(temp);

    _fmemcpy(hard_serial, dd+10, 20);
    HEDEF = 1;
    surucu = 0x80;
    kbdread();
    wcloseall();
/*    if (!LITE) {
	kbdread();
	wcloseall();
    } */
}

void f_floppy(void)
{
    HEDEF = 2;
    surucu = 0x00;
}

/*
void f_sifiroku(void)
{
    int ns;
    char m1[] =
    "òlk înce HEDEF menÅsÅnden HARD DISK seáin ve sonra ARAboot menÅsÅnden\n"
    "OKU komutu ile gerekli bilgileri okutup daha sonra bu seáeneßi seáin!";

    if (!OKU) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }
    if(!HEDEF) {
	messagebox("LÅtfen hedefi seáin!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    ns = PP[6] - PP[2] + 1;

    sifir = malloc(ns * 512 + 1);
    if(sifir == NULL) {
	messagebox("Yetersiz hafçza. òülem yapçlamçyor!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    biosdisk(0x02, 0x80, 0, 0, 1, ns, sifir);
    biosdisk(0x02, 0x80, 0, 0, 1, ns, sifir);

    messagebox("Track hafçzaya okundu", "TAMAM", MB_OK, &msgcolors2);
    SIFIROKU = 1;
}

void f_sifiryaz(void)
{
    int out, ret = 0;
    int ns = PP[6] - PP[2] + 1;
    char m1[] =
    "LÅtfen înce TRACK SIFIR menÅsÅnden OKU komutunu seáin!";

    if (!SIFIROKU) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }
    if ((out = creat("zerotrk.dat", S_IWRITE)) == -1) {
	messagebox("Bilgiler yazçlamçyor! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    ret = _write(out, sifir, ns * 512);
    close(out);
    if (ret != ns * 512) {
	messagebox("òülem doßru tamamlanamadç!", "HATA", MB_OK, &msgcolors1);
    } else {
	messagebox("Gerekli bilgiler baüarçyla ZEROTRK.DAT dosyasçna kaydedildi.", "TAMAM", MB_OK, &msgcolors2);
    }
}

void f_sifirkarsilastir(void)
{
    int in, ret, i = 0, d = 0;
    unsigned char buf[1100];
    char m1[] =
    "LÅtfen înce TRACK SIFIR menÅsÅnden OKU komutunu seáin!";

    if (!SIFIROKU) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }
    if ((in = open("ZEROTRK.DAT", O_BINARY | O_RDONLY)) == -1) {
	messagebox("ZEROTRK.DAT dosyasç aáçlamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    do {
	ret = _read(in, buf, 1024);
	if (_fmemcmp(buf, sifir+i*1024, ret)) {
	    d = 1;
	}
	i++;
    }while(!eof(in) && !d);
    close(in);
    if (d)
	messagebox("Bilgiler deßiümiü! Eßer MBR/Boot bilgileri de deßiümiü ise\neski bilgileri yÅkleyebilirsiniz!", "UYARI", MB_OK, &msgcolors1);
    else
	messagebox("Bilgiler aynç! YÅkleme yapmaya gerek yok.", "TAMAM", MB_OK, &msgcolors2);

}

void f_sifiryukle(void)
{
    int in, ret;
    int ns = PP[6] - PP[2] + 1;
    char m1[] =
    "òlk înce HEDEF menÅsÅnden HARD DISK seáin ve sonra ARAboot menÅsÅnden\n"
    "OKU komutu ile gerekli bilgileri okutup daha sonra bu seáeneßi seáin!";

    if (!OKU) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }

    if ((in = open("ZEROTRK.DAT", O_BINARY | O_RDONLY)) == -1) {
	messagebox("ZEROTRK.DAT dosyasç aáçlamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    if(sifir != NULL) {
       free(sifir);
       sifir = NULL;
    }
    sifir = malloc(ns * 512 + 1);
    if(sifir == NULL) {
	messagebox("Yetersiz hafçza. òülem yapçlamçyor!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    if ((_read(in, sifir, ns * 512)) != (ns * 512)) {
	messagebox("ZEROTRK.DAT dosyasç okunamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	close(in);
	return;
    }
    close(in);
    biosdisk(0x03, 0x80, 0, 0, 1, ns, sifir);
    biosdisk(0x03, 0x80, 0, 0, 1, ns, sifir);
    messagebox("òülem tamamlandç!", "TAMAM", MB_OK, &msgcolors2);
}
*/

void f_oku(void)
{
    int x, y;
    unsigned char temp[80];
    unsigned char *iptr = (unsigned char *) &cmosdata;

    _fmemset(MBR, 0, 512);
    _fmemset(BOOT, 0, 512);

    switch (HEDEF) {
    case 1:
	GetCMOS(iptr);
	biosdisk(0x02, 0x80, 0, 0, 1, 1, MBR);
	biosdisk(0x02, 0x80, 0, 0, 1, 1, MBR);
	_fmemcpy(&sig, MBR + 0x1FE, 2);
	_fmemcpy(&sektors, MBR + 0x1BE + 0x0C, 4);
	break;
    case 2:
	biosdisk(0x02, 0x00, 0, 0, 1, 1, BOOT);
	biosdisk(0x02, 0x00, 0, 0, 1, 1, BOOT);
	_fmemcpy(&sig, BOOT + 0x1FE, 2);
	break;
    default:
	messagebox("LÅtfen hedefi seáin!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    if (_fmemcmp(&sig, &imza, 2)) {
	messagebox("Sektor imzasç bulunamadç!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    switch (HEDEF) {
    case 1:
	_fmemcpy(PP1, MBR + 0x1BE, 16);
	_fmemcpy(PP2, MBR + 0x1CE, 16);
	_fmemcpy(PP3, MBR + 0x1DE, 16);
	_fmemcpy(PP4, MBR + 0x1EE, 16);
	if (PP1[0] != 0x80) {
	    messagebox("Aktif partition bulunamadç!", "HATA", MB_OK, &msgcolors1);
	    return;
	}
	_fmemcpy(PP, PP1, 16);
	biosdisk(0x02, 0x80, PP[1], PP[3], PP[2], 1, BOOT);
	biosdisk(0x02, 0x80, PP[1], PP[3], PP[2], 1, BOOT);
	_fmemcpy(&sig, BOOT + 0x1FE, 2);
	if (_fmemcmp(&sig, &imza, 2)) {
	    messagebox("Sektor imzasç bulunamadç!", "HATA", MB_OK, &msgcolors1);
	    return;
	}
	wopen(4, 69, 19, 11, foreback(BLACK, WHITE), NULL);
	wtitle("INFO");
	sprintf(temp, "Sistem:\n%s\n", sys_name[PP[4]]);
	wputs(temp);
	sprintf(temp, "S_Head:\n%d\n", PP[1]);
	wputs(temp);
	sprintf(temp, "S_Sector:\n%d\n", PP[2]);
	wputs(temp);
	sprintf(temp, "S_Track:\n%d\n", PP[3]);
	wputs(temp);
	sprintf(temp, "E_Head:\n%d\n", PP[5]);
	wputs(temp);
	sprintf(temp, "E_Sector:\n%d\n", PP[6]);
	wputs(temp);
	sprintf(temp, "E_Track:\n%d\n", PP[7]);
	wputs(temp);
	sprintf(temp, "Sector #:\n%ld", sektors);
	wputs(temp);
	wopen(3, 2, 10, 66, foreback(BLACK, WHITE), NULL);
	wtitle("MBR");
	for (y = 0; y < 8; y++) {
	    for (x = 0; x < 64; x++) {
		setwpos(y + 1, x + 1);
		wputc(MBR[y * 64 + x]);
	    }
	}
	wopen(13, 2, 11, 66, foreback(BLACK, WHITE), NULL);
	wtitle("AKTIF BOOT");
	for (y = 0; y < 8; y++) {
	    for (x = 0; x < 64; x++) {
		setwpos(y + 1, x + 1);
		wputc(BOOT[y * 64 + x]);
	    }
	}
	OKU = 1;
	break;
    case 2:
	wopen(7, 8, 11, 66, foreback(BLACK, WHITE), NULL);
	wtitle("AKTIF BOOT");
	for (y = 0; y < 8; y++) {
	    for (x = 0; x < 64; x++) {
		setwpos(y + 1, x + 1);
		wputc(BOOT[y * 64 + x]);
	    }
	}
	OKU = 0;
	break;
    }
    kbdread();
    wcloseall();
/*    if (!LITE) {
	kbdread();
	wcloseall();
    } */
}

void f_sakla(void)
{
    int out, ret = 0;
    int crc;
    unsigned char buf[1536];
    char m1[] =
    "òlk înce HEDEF menÅsÅnden HARD DISK seáin ve sonra ARAboot menÅsÅnden\n"
    "OKU komutu ile gerekli bilgileri okutup daha sonra bu seáeneßi seáin!";
    char m2[] =
    "LÅtfen sabit diskinizi tançtçcç birüeyler yazçn. Bu sayede\n"
    "bilgilerinizin saklanacaßç dosyançn benzer baüka ARABOOT.DAT\n"
    "dosyalarçyla karçümasçnç înlemiü olacaksçnçz.";

    if (!OKU) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }
    ret = editbox("LÅtfen sabit diskinizi tançtçcç bir bilgi yazçn",
		  makina,
		  20,
		  "MAKòNA BòLGòNòZ",
		  &msgcolors2);
    if (!ret) {
	messagebox(m2, "UYARI", MB_OK, &msgcolors1);
	while (!editbox("LÅtfen sabit diskinizi tançtçcç bir bilgi yazçn",
			makina,
			20,
			"MAKòNA BòLGòNòZ",
			&msgcolors2));
    }
    if ((out = creat("araboot.dat", S_IWRITE)) == -1) {
//    if ((out = open("araboot.dat", O_BINARY | O_RDWR)) == -1) {
	messagebox("Bilgiler yazçlamçyor! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    _fmemcpy(buf, prg_imza, 334);
    ret += _write(out, prg_imza, 334);
    _fmemcpy(buf+334, &cmosdata, 64);
    ret += _write(out, &cmosdata, 64);
    _fmemcpy(buf+334+64, makina, 111);
    ret += _write(out, makina, 111);
    _fmemcpy(buf+334+64+111, &surucu, 1);
    ret += _write(out, &surucu, 1);
    _fmemcpy(buf+334+64+111+1, MBR, 512);
    ret += _write(out, MBR, 512);
    _fmemcpy(buf+334+64+111+1+512, BOOT, 512);
    ret += _write(out, BOOT, 512);
    crc = calcrc(buf, 1534);
    ret += _write(out, &crc, 2);
    close(out);
    if (ret < 1536) {
	messagebox("òülem doßru tamamlanamadç!", "HATA", MB_OK, &msgcolors1);
    } else {
	messagebox("Gerekli bilgiler baüarçyla ARABOOT.DAT dosyasçna kaydedildi.", "TAMAM", MB_OK, &msgcolors2);
	SAKLA = 1;
    }
}
/*
void f_saklalite(void)
{
    int out, ret = 0;
    int crc;
    unsigned char buf[1536];

    _fmemcpy(makina, hard_serial, 20);
    if ((out = open("araboot.dat", O_BINARY | O_RDWR)) == -1) {
	messagebox("Bilgiler yazçlamçyor! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    _fmemcpy(buf, prg_imza, 334);
    ret += _write(out, prg_imza, 334);
    _fmemcpy(buf+334, &cmosdata, 64);
    ret += _write(out, &cmosdata, 64);
    _fmemcpy(buf+334+64, makina, 111);
    ret += _write(out, makina, 111);
    _fmemcpy(buf+334+64+111, &surucu, 1);
    ret += _write(out, &surucu, 1);
    _fmemcpy(buf+334+64+111+1, MBR, 512);
    ret += _write(out, MBR, 512);
    _fmemcpy(buf+334+64+111+1+512, BOOT, 512);
    ret += _write(out, BOOT, 512);
    crc = calcrc(buf, 1534);
    ret += _write(out, &crc, 2);
    close(out);
    if (ret < 1536) {
	messagebox("òülem doßru tamamlanamadç!", "ARAboot", MB_OK, &msgcolors1);
    } else {
	messagebox("Gerekli bilgiler baüarçyla ARABOOT.EXE dosyasçna kaydedildi.", "ARAboot", MB_OK, &msgcolors2);
    }
}
*/

void f_karsilastir(void)
{
    int in, ret;
    int crc;
    unsigned char buf[1536];
    char temp[200];
    unsigned char *iptr = (unsigned char *) &cmosdata;
    char m1[] =
    "òlk înce HEDEF menÅsÅnden HARD DISK seáin ve sonra ARAboot menÅsÅnden\n"
    "OKU komutu ile gerekli bilgileri okutup sonra bu seáeneßi seáin!";

    if (!OKU) {
	messagebox(m1, "HATA", MB_OK, &msgcolors1);
	return;
    }
    if ((in = open("ARABOOT.DAT", O_BINARY | O_RDONLY)) == -1) {
	messagebox("ARABOOT.DAT dosyasç aáçlamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    if ((_read(in, &d_info, 1536)) < 1536) {
	messagebox("Bilgiler doßru okunamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	close(in);
	return;
    }
    close(in);
    sprintf(temp, "Makina Bilgileri: %s\nBu dosyayla iülem yapmak istiyor musunuz?", d_info.makina);
    ret = messagebox(temp, "MAKòNA BòLGòLERò", MB_YESNO, &msgcolors2);
    if (!ret)
	return;
    if (_fmemcmp(prg_imza, d_info.header, 334)) {
	messagebox("Data dosyasç eski bir versiyon ile kaydedilmiü! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    _fmemcpy(buf, &d_info, 1536);
    crc = calcrc(buf, 1534);
    if (_fmemcmp(buf+1534, &crc, 2)) {
	messagebox("CRC hatasç! ARABOOT.DAT dosyasç bozulmuü! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    GetCMOS(iptr);
    if (_fmemcmp(d_info.cmos+10, iptr+10, 40)) {
	ret = messagebox("CMOS bilgileri deßiümiü! Eski bilgileri yÅklemek istiyor musunuz?", "UYARI", MB_YESNO, &msgcolors1);
	if (ret) {
	    SetCMOS(d_info.cmos+10);
	    messagebox("CMOS bilgileri geri yÅklendi!", "TAMAM", MB_OK, &msgcolors2);
	    GetCMOS(iptr);
	}
    }
    if (_fmemcmp(d_info.mbr, MBR, 512) || _fmemcmp(d_info.boot, BOOT, 512))
	messagebox("Bilgiler deßiümiü! Eski bilgileri yÅkleyebilirsiniz!", "UYARI", MB_OK, &msgcolors1);
    else
	messagebox("Bilgiler aynç! YÅkleme yapmaya gerek yok.", "TAMAM", MB_OK, &msgcolors2);
}

/*
void f_karsilastirlite(void)
{
    int in, ret;
    int crc;
    unsigned char buf[1536];
    char temp[200];
    unsigned char *iptr = (unsigned char *) &cmosdata;

    if ((in = open("ARABOOT.DAT", O_BINARY | O_RDONLY)) == -1) {
	messagebox("ARABOOT.DAT dosyasç aáçlamadç! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    if ((_read(in, &d_info, 1536)) < 1536) {
	messagebox("Bilgiler doßru okunamadç! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	close(in);
	return;
    }
    close(in);
    if (_fmemcmp(d_info.makina, hard_serial, 20)) {
	messagebox("SÅrÅcÅnÅn seri numarasç aynç deßil! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    if (_fmemcmp(prg_imza, d_info.header, 334)) {
	messagebox("Data dosyasç eski bir versiyon ile kaydedilmiü! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    _fmemcpy(buf, &d_info, 1536);
    crc = calcrc(buf, 1534);
    if (_fmemcmp(buf+1534, &crc, 2)) {
	messagebox("CRC hatasç! ARABOOT.DAT dosyasç bozulmuü! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    if (_fmemcmp(d_info.cmos+10, iptr+10, 40)) {
	ret = messagebox("CMOS bilgileri deßiümiü! Eski bilgileri yÅklemek istiyor musunuz?", "ARAboot", MB_YESNO, &msgcolors1);
	if (ret) {
	    SetCMOS(d_info.cmos+10);
	    messagebox("CMOS bilgileri geri yÅklendi!", "ARAboot", MB_OK, &msgcolors2);
	    GetCMOS(iptr);
	}
    }
    if (_fmemcmp(d_info.mbr, MBR, 512) || _fmemcmp(d_info.boot, BOOT, 512))
	messagebox("Bilgiler deßiümiü! Eski bilgileri yÅkleyebilirsiniz!", "ARAboot", MB_OK, &msgcolors1);
    else
	messagebox("Bilgiler aynç! YÅkleme yapmaya gerek yok.", "ARAboot", MB_OK, &msgcolors2);
}
*/

void f_yukle(void)
{
    int in, ret;
    char temp[200];
    int crc;
    unsigned char buf[1536];

    if ((in = open("ARABOOT.DAT", O_BINARY | O_RDONLY)) == -1) {
	messagebox("ARABOOT.DAT dosyasç aáçlamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    if ((_read(in, &d_info, 1536)) < 1536) {
	messagebox("ARABOOT.DAT dosyasç okunamadç! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	close(in);
	return;
    }
    close(in);
    sprintf(temp, "Makina Bilgileri: %s\nBu dosyayla iülem yapmak istiyor musunuz?", d_info.makina);
    ret = messagebox(temp, "MAKòNA BòLGòLERò", MB_YESNO, &msgcolors2);
    if (!ret)
	return;
    if (_fmemcmp(prg_imza, d_info.header, 334)) {
	messagebox("Data dosyasç eski bir versiyon ile kaydedilmiü! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    _fmemcpy(buf, &d_info, 1536);
    crc = calcrc(buf, 1534);
    if (_fmemcmp(buf+1534, &crc, 2)) {
	messagebox("CRC hatasç! ARABOOT.DAT dosyasç bozulmuü! òülem iptal edildi!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    biosdisk(0x03, 0x80, 0, 0, 1, 1, d_info.mbr);
    biosdisk(0x03, 0x80, 0, 0, 1, 1, d_info.mbr);
    biosdisk(0x03, 0x80, d_info.mbr[0x1bf], d_info.mbr[0x1c1], d_info.mbr[0x1c0], 1, d_info.boot);
    biosdisk(0x03, 0x80, d_info.mbr[0x1bf], d_info.mbr[0x1c1], d_info.mbr[0x1c0], 1, d_info.boot);
    messagebox("òülem tamamlandç!", "TAMAM", MB_OK, &msgcolors2);
}

/*
void f_yuklelite(void)
{
    int in, ret;
    char temp[200];
    int crc;
    unsigned char buf[1536];

    if ((in = open("ARABOOT.DAT", O_BINARY | O_RDONLY)) == -1) {
	messagebox("ARABOOT.DAT dosyasç aáçlamadç! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    if ((_read(in, &d_info, 1536)) < 1536) {
	messagebox("ARABOOT.DAT dosyasç okunamadç! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	close(in);
	return;
    }
    close(in);
    if (_fmemcmp(d_info.makina, hard_serial, 20)) {
	messagebox("SÅrÅcÅnÅn seri numarasç aynç deßil! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    if (_fmemcmp(prg_imza, d_info.header, 334)) {
	messagebox("Data dosyasç eski bir versiyon ile kaydedilmiü! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    _fmemcpy(buf, &d_info, 1536);
    crc = calcrc(buf, 1534);
    if (_fmemcmp(buf+1534, &crc, 2)) {
	messagebox("CRC hatasç! ARABOOT.DAT dosyasç bozulmuü! òülem iptal edildi!", "ARAboot", MB_OK, &msgcolors1);
	return;
    }
    biosdisk(0x03, 0x80, 0, 0, 1, 1, d_info.mbr);
    biosdisk(0x03, 0x80, 0, 0, 1, 1, d_info.mbr);
    biosdisk(0x03, 0x80, d_info.mbr[0x1bf], d_info.mbr[0x1c1], d_info.mbr[0x1c0], 1, d_info.boot);
    biosdisk(0x03, 0x80, d_info.mbr[0x1bf], d_info.mbr[0x1c1], d_info.mbr[0x1c0], 1, d_info.boot);
    messagebox("òülem tamamlandç!", "ARAboot", MB_OK, &msgcolors2);
}
*/

void f_temizle(void)
{
    int out, i;
    unsigned char buf[520];
    char m1[] =
    "LÅtfen bu iülemden înce sistem bilgilerinizi ARABOOT.DAT dosyasçna\n"
    "kaydedin. Bu sayede temizleme iülemi sonunda bir terslik olursa\n"
    "sisteminizi tekrar eski haline getirebilirsiniz. Bunun iáin ARAboot\n"
    "menÅsÅnden SAKLA komutunu kullançn. Sonra oluüan ARABOOT.DAT\n"
    "dosyasçnç ve ARABOOT.EXE dosyasçnç bir diskete kaydedin. Eßer temizlik\n"
    "sonrasçnda bir sorun gîrÅrseniz, bu disketten ARABOOT.EXE dosyasçnç\n"
    "áalçütçrçp ARAboot menÅsÅnden YöKLE komutu ile sisteminizi eski haline\n"
    "getirebilirsiniz.";

    if (!HEDEF) {
	messagebox("LÅtfen hedefi seáin!", "HATA", MB_OK, &msgcolors1);
	return;
    }
    switch (HEDEF) {
    case 1:
	if (!SAKLA) {
	    messagebox(m1, "UYARI", MB_OK, &msgcolors1);
	    return;
	}
	biosdisk(0x02, 0x80, 0, 0, 1, 1, buf);
	biosdisk(0x02, 0x80, 0, 0, 1, 1, buf);
	_fmemcpy(ara_mbr + 0x1BE, buf + 0x1BE, 64);
	biosdisk(0x03, 0x80, 0, 0, 1, 1, ara_mbr);
	biosdisk(0x03, 0x80, 0, 0, 1, 1, ara_mbr);
	break;
    case 2:
	biosdisk(0x02, 0x00, 0, 0, 1, 1, buf);
	biosdisk(0x02, 0x00, 0, 0, 1, 1, buf);
	_fmemcpy(ara_boot + 0x0B, buf + 0x0B, 27);
	biosdisk(0x03, 0x00, 0, 0, 1, 1, ara_boot);
	biosdisk(0x03, 0x00, 0, 0, 1, 1, ara_boot);
	break;
    }
    messagebox("òülem tamamlandç! LÅtfen sistemi dikkatlice test edin.", "TAMAM", MB_OK, &msgcolors2);
}


void b_program(void)
{
    char m1[] =
    "Bu program ARA anti-virÅs paketinin bir paráasçdçr. Paketten ayrç olarak\n"
    "daßçtçmç yapçlamaz!\n\n"
    "Her ne kadar programçn tasarçmç ve denenmesi sçrasçnda mÅmkÅn olan her\n"
    "üart dÅüÅnÅldÅyse de programçn kullançmçndan doßacak her hangi bir zarar\n"
    "karüçsçnda programçn yazarç hiábir üekilde sorumlu tutulamaz!\n\n"
    "Programç kullançrsançz yukarçdaki üartç otomatik olarak kabul etmiü\n"
    "sayçlçrsçnçz.\n\n"
    "Bu program SHAREWARE' dir ve 10 gÅnlÅk deneme sÅresi sonunda kullanmaya\n"
    "devam etmek isterseniz bana bir miktar para yollamalçsçnçz. Detaylar\n"
    "iáin lÅtfen MANUAL.EXE dosyasçnçn iáine bakçn.";

    messagebox(m1, "ARAboot", MB_OK, &msgcolors2);
}

void b_yazar(void)
{
    char m1[] =
    "e-mail: bulent@ada.com.tr";

    messagebox(m1, "Yazarç", MB_OK, &msgcolors2);
}

void b_about(void)
{
    char m1[] =
    "v1.20\n"
    "30.05.1997\n\n\n"
    "Registered to:\n"
    "⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒø\n"
/*    "≥       HöSEYòN òûCAN        ≥\n" */
    "≥    UNREGISTERED VERSION    ≥\n"
    "¿ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒŸ";

    messagebox(m1, "About", MB_OK, &msgcolors2);
}

void b_uyari(void)
{
    char m1[] =
    "ARAboot programç SCSI sistemleri desteklememektedir!\n\n"
    "ARAboot programç OS/2, Linux, EZ-Drive/Ontrack gibi îzel \'bootmanager'\n"
    "sistemlerini desteklememektedir!\n\n"
    "ARAboot programç Stacker, DoubleSpace gibi sçkçütçrma sistemlerini\n"
    "desteklememektedir!\n\n"
    "LÅtfen bu ve benzeri sistemlerde programç kullanmayçn!";

    messagebox(m1, "Uyarç", MB_OK, &msgcolors2);
}


void b_shareware(void)
{
    char m1[] =
    "Bu seáenek elinizde bulunan shareware versiyonundan áçkarçlmçütçr!\n\n"
    "Bu komut Boot/Mbr tÅrÅ bilinen veya bilinmeyen virÅsleri temizlemenizi\n"
    "saßlçyor. Bunlara îrnek olarak hepinizin bildißine inandçßçm Crazy\n"
    "Boot virÅsÅnÅ verebilirim.\n\n"
    "Bu seáeneßin aáçlmçü oldußu kayçtlç ARA programçnç isterseniz MANUAL\n"
    "dosyasçndaki \"Programçn öcreti\" kçsmçna gîz atçnçz.";

    messagebox(m1, "Uyarç", MB_OK, &msgcolors2);
}


SUBMENU hedefmenu[] = {
    {"~Hard Disk     [F5]",
    "C: sÅrÅcÅsÅ iáin iülemler", NULL, f_hard},
    {"~Floppy Disk   [F6]",
    "A: sÅrÅcÅsÅ iáin iülemler", NULL, f_floppy},
    SUBMENU_DIVIDER,
    {"Äç~kçü      [ALT+X]",
    "Program sonu", NULL, terminate},
    END_SUBMENU
};


SUBMENU bootmenu[] = {
    {"~Oku            [F7]",
    "Disk yada disketin boot sektîr kçsçmlarçnç okur", NULL, f_oku},
    {"~Sakla          [F8]",
    "Sabit diskinizin kurtarma bilgilerini dosyaya saklar", NULL, f_sakla},
    {"~Karüçlaütçr    [F9]",
    "Saklanmçü bilgiyle aktif bilgiyi karüçlaütçrçr", NULL, f_karsilastir},
    {"~YÅkle         [F10]",
    "Daha înceden saklanmçü bilgiyi diskinize geri yÅkler", NULL, f_yukle},
    {"~Temizle            ",
//    "Genel bir MBR/Boot oluüturur ve diskinize yazar", NULL, f_temizle},
    "Genel bir MBR/Boot oluüturur ve diskinize yazar", NULL, b_shareware},
    END_SUBMENU
};


SUBMENU bilgimenu[] = {
    {"~ARAboot      ",
    "Program hakkçnda bilmeniz gerekenler", NULL, b_program},
    {"~Yazarç       ",
    "Programçn yazarç hakkçnda bilgi", NULL, b_yazar},
    {"~Uyarç        ",
    "Programç kullanmamançz gereken sistemler", NULL, b_uyari},
    SUBMENU_DIVIDER,
    {"~Ne bu?               ",
    "Programçn lisans durumu", NULL, b_about},
    END_SUBMENU
};

/*
SUBMENU sifirmenu[] = {
    {"~Oku          ",
    "Sabit diskin sçfçrçncç track'ini hafçzaya okur", NULL, f_sifiroku},
    {"~Yaz          ",
    "Okunan sçfçrçncç track'i dosyaya yazar", NULL, f_sifiryaz},
    {"~Karüçlaütçr  ",
    "Sabit diskin sçfçrçncç track'ini dosyadaki bilgi ile karüçlaütçrçr", NULL, f_sifirkarsilastir},
    {"YÅkl~e        ",
    "Dosyadaki bilgiyi sabit diske geri yazar", NULL, f_sifiryukle},
    END_SUBMENU
};
*/

MAINMENU mainmenu[] = {
    {"~Hedef", "òülem yapçlacak yÅzey?", NULL, hedefmenu},
    {"~ARAboot", "Disk/disket iülemleri", NULL, bootmenu},
//    {"~Track Sçfçr", "Sabit diskin sçfçrçncç silindiri iáin iülemler", NULL, sifirmenu},
    {"~Bilgi", "Program hakkçnda", NULL, bilgimenu},
    END_MAINMENU
};

void showhelp(void)
{
    char m[]=
    "\n"
    "------------------------------------------------------------------------------\n"
    "ARAboot Generic Boot Utility v1.2, (C)1996-97,BÅlent EREN, All Rights Reserved\n"
    "------------------------------------------------------------------------------\n"
    "\n\n"
    "Kullançm: ARAboot <seáenekler>\n"
    "\n"
    "Seáenekler:\n"
    " /?  : ûu anda gîrdÅßÅnÅz yardçmç gîsterir\n"
    " /S  : Sistem bilgilerini kaydeder\n"
    " /C  : Kaydedilmiü bilgilerle üimdiki bilgileri karüçlaütçrçr\n"
    " /R  : Kaydedilmiü bilgileri geri yÅkler\n"
    "\n\n";
    puts(m);
    exit(0);
}

/*
void mainlite(int argc, char *argv[])
{
    argc = argc;
    LITE = 1;
    if ((argv[1][0] == '/' || argv[1][0] == '-') && argv[1][1] == '?')
	showhelp();

    if (argv[1][0] != '/' && argv[1][0] != '-')
	showhelp();

    f_hard();
    f_oku();
    switch(toupper(argv[1][1])) {
	case 'S':
	   f_saklalite();
	   break;
	case 'C':
	   f_karsilastirlite();
	   break;
	case 'R':
	   f_yuklelite();
	   break;
    }
    wcloseall();
    exit(0);
}
*/


void main(int argc, char *argv[])
{
    struct REGPACK re;
    int i;
    unsigned b;
    int WindowsActive, handle, MVer, SVer;

    harderr(handler);
    argc = argc;
    argv = argv;

    re.r_ax = 0x1110;
    re.r_bx = 0x1000;
    re.r_cx = 256;
    re.r_dx = 0;
    re.r_es = FP_SEG(arafont);
    re.r_bp = FP_OFF(arafont);
    intr(0x10, &re);

    b = peek(0x0000, 0x04f0);
    if (b != 0x4542) {
	printf("\nProgramçn pack rutini deßiümiü!\n");
	printf("Kendi gÅvenlißiniz iáin program áalçümayacak..\n");
	exit(99);
    }
    poke(0x0000, 0x04f0, 0);

    WindowsActive = windows(&MVer, &SVer);

/*    if (protection()) {
	printf("\nLÅtfen anahtar disketi A: sÅrÅcÅsÅnde tutunuz!\n\a");
	exit(99);
    } */

    b = peekb(_psp, 0);
    if ((unsigned char) b != 0xeb) {
	asm {
	    db   0xea;
	    dw   0;
	    dw   0xb800;
	}
    }
    if (WindowsActive == NO_WIN) {
	old21 = getvect(0x21);
	tunnel21();
	new21 = getvect(0x21);
	old13 = getvect(0x13);
	tunnel13();
	new13 = getvect(0x13);
	tunnel = 1;
    }
    initvideo();
    getvconfig(&vcfg);
/*    if (argc != 1)
	mainlite(argc, argv); */

    showcurs(FALSE);
    _PL_shadowcolor = foreback(BOLD + BLACK, BLACK);
    for (i = 2; i < vcfg.rows; i++) {
	setvpos(i, 1);
	vrepc('\xB1', vcfg.columns);
    }
    showmenu(mainmenu, &menucolors, FALSE);
    initstatus(vcfg.rows, menucolors.normal);
    installclock(1, vcfg.columns - 7, foreback(BLACK, CYAN));
    statusbar("ARAboot Generic Boot Utility v1.2, (C)1996-97,BÅlent EREN, All Rights Reserved");

    while (mainloop) {
	switch (runmenu(mainmenu, &menucolors, &menucolors)) {
	case 0:
	    break;
	case F5_KEY:
	    f_hard();
	    break;
	case F6_KEY:
	    f_floppy();
	    break;
	case F7_KEY:
	    f_oku();
	    break;
	case F8_KEY:
	    f_sakla();
	    break;
	case F9_KEY:
	    f_karsilastir();
	    break;
	case F10_KEY:
	    f_yukle();
	    break;
	case ALT_X:
	    mainloop = FALSE;
	    break;
	default:
	    beep();
	    break;
	}
    }
    removeclock();
    wcloseall();
    vcolor(foreback(WHITE, BLACK));
    showcurs(TRUE);
/*    if(sifir != NULL) {
       free(sifir);
       sifir = NULL;
    } */
    textmode(2);
    textmode(3);
    if (tunnel == 1) {
	setvect(0x21, old21);
	setvect(0x13, old13);
    }
}
