#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <dos.h>
#include <io.h>
#include <mem.h>
#include <direct.h>
#include <process.h>
#include <fcntl.h>
#include <string.h>

#define FA_DIREC 0x10
#define FA_HIDDEN 0x02
#define FA_SYSTEM 0x04
#define FA_RDONLY 0x01
#define FA_ARCH 0x20

struct ffblk ffblk;
char names[2000][13];      // 2000'den fazla dizin varsa
char surucu=2;
unsigned char eski_dizin[200],eski_surucu;
unsigned char yeni_dizin[200],yeni_surucu=99;
unsigned char dizin[200]="\\";
unsigned ndir,dcount=1,fcount,tcount,vcount,v_size,l_image,c_size,pcount;
int in,in2,j,k,i,l;
unsigned char buldu;
char self_name[20];
char satir[100];

struct makro {
        unsigned char isim[12];
        unsigned char imza[20];
       };

#define MAKRO 192

struct makro mak[]= {
	"10FACES2",
	"\'I don\'t borrow the ",
	"2LINESA1",
	"If Str$(Minute(Now()",
	"AA2",
	"AV1$ = Files$(\"C:\\PC",
	"ABC-A",
	"Description: Bob lov",
	"ANDRYCHR",
	"\'   Virographer by A",
	"APPDER",
	"Macro name: Appder [",
	"ATOM-B",
	"Macro name: Atom [AT",
	"ATOM-D",
	"If (Second(Now()) = ",
	"BALU-ADE",
	"REM SSAS   ich liebe",
	"BALUA1DE",
	"MsgBox \"Dein balu au",
	"BANDUNGC",
	"MsgBox \"Fail on step",
	"BIEDEMO",
	"REM Bie\'s E-Mail: bi",
	"BOOGIE",
	"Macro name: vExit [V",
	"CAP",
	"'C.A.P: Un virus soc",
	"CHAKA",
	"Insert \"ChAkA.Infect",
	"CHEAT",
	"If A$ = Z$ Then Beep",
	"CHICKEN",
	"\' Created using CVCK",
	"CLOCK-A",
	"Macro name: Speicher",
	"COE",
	"Macro name: BIDQHKJS",
	"COLORSAQ",
	"Dim Shared sColors$(",
	"CONCEPT",
	"Macro name: MSConcep",
	"CONCEPTC",
	"Macro name: Boom [BO",
	"CONCEPTE",
	"Macro name: AAAZAO [",
	"CONCEPTF",
	"Macro name: PARA [PA",
	"CONCEPTI",
	"Macro name: AAAÀ – [",
	"CONCEPTN",
	"Macro name: XAAZAO [",
	"COUNTTEN",
	"If savecount > 10 Th",
	"CULT",
	"REM CULT! Nightmare ",
	"CVCK01B",
	"Macro name: AboutCVC",
	"CYBRPHAN",
	"dnatx$ = GetText$(60",
	"DAKOTA",
	"Macro name: DAKOTA [",
	"DANIEL-A",
	"If H$ = \"ArquivoSalv",
	"DARKSD1C",
	"MsgBox \"DarkSide1 is",
	"DIETZELA",
	"kleinst$ = \"ZZZZZZZZ",
	"DIVINA-C",
	"\'* memorizza in file",
	"DMV-B",
	"title$ = \"MWSC Class",
	"DODGERE",
	"MsgBox \" *** tHe aRt",
	"DONOSO",
	"Macro name: DONOSO1 ",
	"DRUGS-A",
	"\'dRuKkilla: kiLL da ",
	"DZT",
	"SetDocumentVar(\"Dzut",
	"ENVADER",
	"Open \"c:\dos\debug.e",
	"EPIDEMIC",
	"MsgBox \"EPIDEMIC(-BD",
	"EPIDEMIC2",
	"MsgBox \"      -A4B5-",
	"ERASER-C",
	"Macro name: CKE [CKE",
	"ERASER-P",
	"\'ACFC-A46B-B9CF-A4F9",
	"ERASER-A1",
	"Description: B0F5-A6",
	"ERASER-F1",
	"Insert \" -A741- -AAB",
	"FOM",
	"Macro name: FOM [FOM",
	"FOXZ",
	"Foxz members of NoMe",
	"FOXZ-2",
	"\'This again from NoM",
	"FRSTGERM",
	"MsgBox \" I can destr",
	"FUNFUN",
	"Macro name: funfunfu",
	"GOGGLES",
	"REM  WordMacro.Goggl",
	"GOLDFISH",
	"If Year(Now()) > 199",
	"HAGGIS-A",
	"If Day(Now()) = 1 Th",
	"HARKONE",
	"MacroCopy \"Global:HA",
	"HELPERC",
	"If Mid$(Date$(), 4, ",
	"HILLS",
	"Macro name: Lithium ",
	"HONOR",
	"REM After FutureNot,",
	"HUNTER-A",
	"REM ***    <HEADHUNT",
	"HYPER",
	"REM Maintain a count",
	"IMPOSTRB",
	"\'just to prove anoth",
	"INSID-A",
	"a$ = DefaultDir$(9) ",
	"JOHNNY-A",
	"Macro name: Presentv",
	"JOHNNY-A2",
	"Insert \"NAIPESVOH RE",
	"JUNKIES",
	"MsgBox(\"Hi you!! my ",
	"JUNKIES-2",
	"MsgBox(\"The Junkies ",
	"KILLOK-D",
	"NJ$(1) = \"û√Õªº∆øõœŒ",
	"LITHIUM",
	"Macro name: Lithium ",
	"LOOK-C",
	"If ddd.listbox1 = \"1",
	"LUNCH-A",
	"Macro name: NEWAO [N",
	"MACROKILL",
	"If Day(Now()) = 11 T",
	"MADDOG",
	"Macro name: FCFinish",
	"MARK-A",
	"Insert \"A8BA-A8C7-A8",
	"MARK-B",
	"Open \"c:\\X.TXT\" For ",
	"MESSADE",
	"Macro name: virenlis",
	"MIND-A1",
	"  S$ = F$ + \":Purita",
	"MINIMAL-G",
	"c$ = DefaultDir$(2) ",
	"ENVADER",
	"If Day(Now()) = 12 T",
	"NASTY",
	"SIRBWU = 79.48647632",
	"NASTY2",
	"SetDocumentVar VRSQC",
	"NASTY3",
	"SetDocumentVar CQSD$",
	"NASTY4",
	"FHGJOD = 41.56816453",
	"NASTY5",
	"QGLSOU = 82.63919659",
	"NFA",
	"Macro name: nf [NF] ",
	"NICEDAY",
	"message1$ = \"Have a ",
	"NOMER2",
	"Macro name: Hayo [HA",
	"NOP-H",
	"Macro name: NOP [NOP",
	"NPAD-B",
	"\'D0EUNPAD94, v.2.21,",
	"NUCLEARC",
	"\'Is is 5PM ? - appro",
	"NUCLEARE",
	"Open \"C:\\DOS\\DEBUG.E",
	"NUCLEARF",
	"Macro name: DropSuri",
	"OLYMPICA",
	"If t$ >= \"14\" And t$",
	"OLYMPICB",
	"T$ = Left$(UNK-81C3(",
	"ORDO",
	"Macro name: ORDO [OR",
	"PHARDERA",
	"\'* WinWord.Phardera ",
	"PHARDERD",
	"Sub InfectGlobal(Doc",
	"PIG-A",
	"MsgBox \"C0B5-BDD0-Tr",
	"PIG-C",
	"MsgBox \"C0B5-BDD0- T",
	"PIG-D",
	"Insert \"A5BB-AF66-AC",
	"PIG5-NBA",
	"Insert \"A74F-A9C8-!!",
	"PIG5",
	"Insert \"A5BB-AF66-AC",
	"Q-1",
	"Macro name: aUtOoPeN",
	"Q-2",
	"b$ = \"Global:aUtOoPe",
	"Q-D",
	"b$ = \"Global:aUTOOPE",
	"QUICKSILVER",
	"Macro name: QuickSil",
	"RANDOMIC",
	"Macro name: J158 [J1",
	"RAPI-B",
	"Macro name: RpAE [RP",
	"REFLEX",
	"MsgBox \"Where\'s the ",
	"SAM-A",
	"REM Created by Samue",
	"SHAREFUN",
	"Macro name: ShareThe",
	"SHOWOFFC",
	"\'Find where is the N",
	"STREZZ",
	"\'\\\\ Virus  : STREZZ.",
	"SUNBEAM",
	"Macro name: SUNBEAM ",
	"TALON-B",
	"Macro name: FSAB [FS",
	"TALON-H1",
	"If SInstalled = 1 Th",
	"TALON-H2",
	"Insert \"You are infe",
	"TALON1",
	"Macro name: AOB [AOB",
	"TALON4",
	"Activates On Any Fri",
	"TALON5",
	"Places a \"Talon\" On ",
	"TALON5B",
	"Arrested in Computer",
	"TALON6",
	"Macro name: Crud [CR",
	"TEDIOUSA",
	"Macro name: vAutoNew",
	"TESTDOTA",
	"Description: ABD8-A5",
	"THETIME",
	"Macro name: Kill [KI",
	"TOEGOE",
	"Macro name: nOmeRCY ",
	"VICTOR",
	"Insert \"Welcome to V",
	"WMVH",
	"Macro name: WMVH [WM",
	"MDMA-C",
	"\t\t\tKill \"c:\\windows\\",
	"MDMA-D",
	"\t\tOpen \"c:\\shmk.\" Fo",
	"WAZZU",
	"\tMacroFile$ = UCase$",
	"4_IN_1",
	"MsgBox \"oh no!!!, yo",
	"99BYTES",
	"-Cicatrix-NJ-Vecna-V",
	"ALEX-C",
	"Description: A6DB-B0",
	"ALEX-E",
	"MsgBox \"A655-A6EC-A8",
	"ALEX",
	"Macro name: ALEX [AL",
	"ARCHFIEN",
	"IsGlobalInfected = C",
	"BAB-3",
	"sTMacro$ = sMe$ + \":",
	"BANDUNG",
	"Macro name: NEWFS [N",
	"BLACKDEATH",
	"\tTitle$ = \"WM.BlackD",
	"B_NOD",
	"NOD = ASS(\"Nod\", \"Au",
	"CHEAT",
	"\tElse MacroCopy A$, ",
	"CHEATA",
	"\tchar1$ = Chr$(Int(R",
	"CRASHOVR",
	"Kill \"c:\\windows\\sys",
	"CHICKEN",
	"\tPicture 10, 6, 496,",
	"D1",
	"Open \"c:\\diehard.com",
	"EMPEROR",
	"Macro name: Emperor ",
	"ETNA-IT",
	"Macro name: NoMercy ",
	"HADES",
	"\t\tPrint \"READING DIS",
	"HELPERF",
	"If Mid$(Date$(), 4, ",
	"HITMAN-A",
	"\'The SMALLEST Macro-",
	"HUNTER-B",
	"F242$ = DefaultDir$(",
	"HUNTER35",
	"REM *** \"Who\'s able ",
	"HYPERA1",
	"REM runs when word i",
	"INFECTED",
	"REM Modified from : ",
	"JOXZIN",
	"REM Dedicated to: It",
	"LRDSATAN",
	"\t\' ====( Stealth )==",
	"LUCIFER",
	"\'code name : Lucifer",
	"LUNAR-A",
	"x = AlterMenu(\"SLAM\"",
	"MALARIA",
	"Macro name: Outbreak",
	"MALICE",
	"If dlg.Format < 2 An",
	"MINIMALK",
	"c$ = DefaultDir$(2) ",
	"MOSS",
	"Macro name: Moss [MO",
	"MUCK-F",
	"Description: Wazzu V",
	"NOMV",
	"Macro name: FuckIt [",
	"NOSTRADA",
	"REM Coded by PFloriK",
	"OBLOM-A",
	"\'(c) 1997 Master of ",
	"OBLOM-B",
	"\'F##k up for the mac",
	"PAKISPRA",
	"Just for Pakis Prati",
	"PERCENT",
	"\'Written by L. Danny",
	"PIG-F",
	"If MacroName$(aaa, 1",
	"POXA",
	"Msg$ = Msg$ +  \" May",
	"POXE",
	"If wiz.Format = 0 Th",
	"RESUME",
	"Macro name: NEWFS [N",
	"SAMVAR",
	"Macro name: Mon [MON",
	"SCREW",
	"If Left$(plat$, 11) ",
	"SETMDAT",
	"internal = 5 / 24 / ",
	"SHADOW",
	"\'<====( Infection Fu",
	"SHOWOFFD",
	"\' CopyM is gratuitou",
	"SOK",
	"Macro name: SOK [SOK",
	"SPOOKY-B",
	"Macro name: spooky2 ",
	"SPOOKY-C",
	"Macro name: hackerS ",
	"TESTDTA1",
	"s$ = DefaultDir$(8) ",
	"UNDER",
	"Macro name: UNDER [U",
	"VAMPIR",
	"Macro name: Vampire ",
	"VAMPIR-12",
	"Macro name: Vamp [VA",
	"VAMPIRF",
	"REM Finish date:1997",
	"VICISSIT",
	"Dim Shared LinestoGo",
	"VISUALD2",
	"\'   VL Office: Visua",
	"WANT-A",
	"Macro name: freedom ",
	"WAZZU-CG",
	"\'//Stand by the JAMS",
	"WAZZU-P",
	"\tfileMacro$ = dlg.Di",
      };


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

void mtara(void)
{
    FILE *in;
    char u[100];
    char v[100];
    getcwd(dizin, 200);
    sprintf(u, "%s\\%s\0", dizin, ffblk.ff_name);
    clreol();
    printf("%s\n", u);
    //spawnlp(P_WAIT, "macro.drv", "macro.drv", ffblk.ff_name, NULL);
    xlc_spaw("macro.drv", ffblk.ff_name);
    memset(u, 0, 100);
    memcpy(u, ffblk.ff_name, strlen(ffblk.ff_name) - 4);
    strcat(u, ".MAC");
    if ((in = fopen(u, "rt")) == NULL) {
	remove(u);
	return;
    }
    while(fgets(satir, 90, in) != NULL && !buldu) {
	for (i = 0; i < MAKRO; i++) {
	     if (!memcmp(mak[i].imza, satir, 20)) {
		 buldu = 1;
		 sprintf(v, "%013s ---> %s makro virÅsÅ bulundu.", ffblk.ff_name, mak[i].isim);
		 printf("  %s\n\n", v);
		 break;
	     }
	}
    }
    if (buldu) {
	vcount++;
	//fclose(in);
	//remove(ffblk.ff_name);
    }
    buldu = 0;
    fclose(in);
    remove(u);
}

void explore(void)
{
    int n;
    int done;
    done = findfirst("*.*", &ffblk, FA_DIREC | FA_HIDDEN | FA_SYSTEM | FA_RDONLY | FA_ARCH);
    n = ndir;
    while (!done) {
	if ((ffblk.ff_attrib & 16) == FA_DIREC) {
	    if (strcmp(ffblk.ff_name, ".") && strcmp(ffblk.ff_name, "..")) {
		strcpy(names[ndir++], ffblk.ff_name);
            }
        } else {
            ++fcount;
	    if (!memicmp(ffblk.ff_name + (strlen(ffblk.ff_name) - 4), ".DOC", 4))
                mtara();
	    if (!memicmp(ffblk.ff_name + (strlen(ffblk.ff_name) - 4), ".DOT", 4))
                mtara();
        }
	done = findnext(&ffblk);
    }
    while (ndir > n) {
        ndir -= 1;
        chdir(names[ndir]);
        getcwd(dizin, 200);
        explore();
        chdir("..");
        ++dcount;
        if (dcount > 2000)
            return;
    }
}

void showhlp(void)
{
    printf("\n--------------------------------------------------------------------------------");
    printf("      ARAmakro FREEWARE v1.00 -> (C)1997, BÅlent EREN, All Rights Reserved      ");
    printf("--------------------------------------------------------------------------------");
    printf("\n  KULLANIM:  ARAmakro <sÅrÅcÅ>:[dizin] \n\
  ôRNEKLER:\n\
	     ARAmakro  c:             <-Enter\n\
             ARAmakro  c:\\dos         <-Enter\n\
             ARAmakro  c: >ara.log    <-Enter\n");
    exit(2);
}

void main(int argc, char *argv[])
{
    unsigned total;

    if ((argv[1][0] == '/') || (argv[1][0] == '?') || (argc > 3) || (argv[1][0] == '-') || argc == 1)
        showhlp();
    strcpy(self_name, argv[0]);
    eski_surucu = _getdrive() - 1;
    getcwd(eski_dizin, 200);
    if (argc == 1) {
        surucu = 'A' + _getdrive() - 1;
        getcwd(dizin, 200);
    } else {
        argv[1] = strupr(argv[1]);
        if (argv[1][1] == ':') {
            if (argv[1][2] == '\\') {
                surucu = argv[1][0];
                strcpy(dizin, &argv[1][0]);
            } else {
                surucu = argv[1][0];
                sprintf(dizin, "%c:\\", surucu);
                strcat(dizin, &argv[1][2]);
            }
        }
        _dos_setdrive(surucu - 'A' + 1, &total);
        yeni_surucu = 'A' + _getdrive() - 1;
        if (surucu != yeni_surucu) {
            printf("SÅrÅcÅ bulunamadç.\n\r\a");
            exit(2);
        }
        if (chdir(dizin)) {
            printf("Dizin bulunamadç.\n\r\a");
	    exit(2);
	}
    }
    clrscr();
    printf("--------------------------------------------------------------------------------");
    printf("      ARAmakro FREEWARE v1.00 -> (C)1997, BÅlent EREN, All Rights Reserved      ");
    printf("--------------------------------------------------------------------------------");
    printf("\n\n");
    tcount = vcount = fcount = ndir = buldu = pcount = 0;
    explore();
    _dos_setdrive(eski_surucu + 1, &total);
    chdir(eski_dizin);
    printf("\n\n");
    printf("ARAnan dizin sayIsI  : %d\n", dcount);
    printf("ARAnan dosya sayIsI  : %d\n", fcount);
    printf("VirÅslÅ dosya sayIsI : %d\n", vcount);
    exit(1);
}
