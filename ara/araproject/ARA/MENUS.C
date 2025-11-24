#include "dflat.h"

DEFMENU(MainMenu)
POPDOWN("~Ara", NULL, "Hedef seáimi ve aramaya baülama, programdan áçkma.")
SELECTION("~Hedef", ID_OPEN, 0, 0)
SELECTION("~Baüla", ID_START, 0, 0)
SELECTION("~Tunnel", ID_TUNNEL, 0, 0)
SEPARATOR
SELECTION("~DOS Shell", ID_DOS, 0, 0)
SELECTION("Äç~kçü", ID_EXIT, ALT_X, 0)
ENDPOPDOWN

/*
POPDOWN("Ara~Boot", NULL, "BOOT/MBR ile ilgili yardçmcç programlar")
SELECTION("~Undo", ID_UNDO, 0, 0)
SELECTION("~Kaydet", ID_STORE, 0, 0)
SELECTION("K~arüçlaütçr", ID_COMPARE, 0, 0)
SELECTION("~Eski bilgileri yÅkle", ID_RESTORE, 0, 0)
SELECTION("~Generic temizleme", ID_GENCLEAN, 0, 0)
//SELECTION("~Generic temizleme", ID_GENCLEAN, 0, INACTIVE)
ENDPOPDOWN
*/

POPDOWN("A~yarlar", NULL, "Programla ilgili ayarlamalar")
SELECTION("~Rapor", ID_OZET, 0, TOGGLE)
SELECTION("~Sil", ID_SIL, 0, TOGGLE)
SELECTION("~Crc", ID_CRC, 0, CASCADED)
SELECTION("~Kaydet", ID_KAYDET, 0, 0)
ENDPOPDOWN

POPDOWN("B~ilgi", NULL, "Ek bilgiler")
SELECTION("~Ara", ID_INFARA, 0, 0)
//SELECTION("Ara~Boot", ID_INFARABOOT, 0, 0)
SELECTION("~Yazarç", ID_INFYAZAR, 0, 0)
//SELECTION("ô~deme", ID_INFPAY, 0, 0)
SELECTION("~TeüekkÅr", ID_INFCONT, 0, 0)
SELECTION("~Haber", ID_HABER, 0, 0)
ENDPOPDOWN

POPDOWN("Ya~rdçm", NULL, "Yardçm seáenekleri")
SELECTION("~Yardçm iáin yardçm...", ID_HELPHELP, 0, 0)
SEPARATOR
SELECTION("~Ne bu?", ID_ABOUT, 0, 0)
ENDPOPDOWN

 /* ----- cascaded pulldown from Tabs... above ----- */
CASCADED_POPDOWN(ID_CRC, NULL)
SELECTION("~Yeni CRC dosyalarç oluütur", ID_ADDCRC, 0, TOGGLE)
SELECTION("~Aramada CRC de kullan", ID_CHKCRC, 0, TOGGLE)
SELECTION("~Sistemdeki CRC dosyalarçnç sil", ID_REMOVECRC, 0, TOGGLE)
ENDPOPDOWN

ENDMENU

/* ------------- the System Menu --------------------- */
DEFMENU(SystemMenu)
POPDOWN("Sistem MenÅsÅ", NULL, NULL)
#ifdef INCLUDE_RESTORE
SELECTION("ô~nceki Boyut", ID_SYSRESTORE, 0, 0)
#endif
SELECTION("~Taüç", ID_SYSMOVE, 0, 0)
SELECTION("~Boyut", ID_SYSSIZE, 0, 0)
#ifdef INCLUDE_MINIMIZE
SELECTION("M~inimum", ID_SYSMINIMIZE, 0, 0)
#endif
#ifdef INCLUDE_MAXIMIZE
SELECTION("Mak~simum", ID_SYSMAXIMIZE, 0, 0)
#endif
SEPARATOR
SELECTION("~Kapat", ID_SYSCLOSE, CTRL_F4, 0)
ENDPOPDOWN
ENDMENU
