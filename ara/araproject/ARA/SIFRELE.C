#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include "ara.h"

void main(void)
{
    FILE *out;
    int i,
     l;
    unsigned char kod = 0xeb ^ 0x45;

    out = fopen("sifreli.h", "wt");
    for (i = 0; i < MAX; i++) {
	for (l = 0; l < 10; l++)
	    index[i].imza[l] ^= kod;
    }
    for (i = 0; i < BOOT; i++) {
	for (l = 0; l < 10; l++)
	    sektor[i].imza[l] ^= kod;
    }
/*    for (i = 0; i < WM; i++) {
	for (l = 0; l < 32; l++)
	    mak[i].imza[l] ^= kod;
    } */
    fprintf(out, "struct dosya far index[] = {\n");
    for (i = 0; i < MAX; i++) {
	fprintf(out, "        \"%s\", //%d\n        ", index[i].isim, i);
	for (l = 0; l < 10; l++)
	    fprintf(out, "0x%02X,", index[i].imza[l]);
	fprintf(out, "\n        %d,%d,\n", index[i].ara_seek_size, index[i].mesaj);
    }
    fprintf(out, "      };\n\n");
    fprintf(out, "struct boot far sektor[]= {\n");
    for (i = 0; i < BOOT; i++) {
	fprintf(out, "        \"%s\",\n        ", sektor[i].isim);
	for (l = 0; l < 10; l++)
	    fprintf(out, "0x%02X,", sektor[i].imza[l]);
	fprintf(out, "\n");
    }
    fprintf(out, "      };\n\n");
    fprintf(out, "struct makro far mak[]= {\n");
/*    for (i = 0; i < WM; i++) {
	fprintf(out, "        \"%s\",\n        ", mak[i].isim);
	for (l = 0; l < 16; l++)
	    fprintf(out, "0x%02X,", mak[i].imza[l]);
	fprintf(out, "\n        ");
	for (l = 16; l < 32; l++)
	    fprintf(out, "0x%02X,", mak[i].imza[l]);
	fprintf(out, "\n");
    } */
    fprintf(out, "      };\n");
    fclose(out);
}
