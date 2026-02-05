#ifndef __MAIN_H
#define __MAIN_H

#include <exec/types.h>
#include <libraries/mui.h>

#define HASFLAG(value, flag) (((value) & (flag)) == (flag))

#define APP_BASE "ShowSanaDev"
#define APP_TITLE "ShowSanaDev"
#define APP_VERSION "$VER: ShowSanaDev 1.0 (25.8.2025)"
#define APP_AUTHOR "Written by Philippe CARPENTIER"
#define APP_COPYRIGHT "This program is public domain"
#define APP_DESCRIPTION "a SANA2 network devices monitor"
#define APP_ARCHITECTURE "for AmigaOS 3.x m68k"
#define APP_HELPFILE "PROGDIR:ShowSanaDev.guide"

#define APP_ABOUT \
	MUIX_C MUIX_B MUIX_U APP_TITLE MUIX_N "\n\n" \
	MUIX_PT APP_VERSION "\n\n" \
	MUIX_PH APP_DESCRIPTION "\n" \
	MUIX_PH APP_ARCHITECTURE "\n\n" \
	MUIX_PT APP_COPYRIGHT "\n" \
	MUIX_PT APP_AUTHOR "\n\n" \
	"This is a MUI-Application.\n" \
	"MUI is copyrighted by Stefan Stuntz."

#endif
