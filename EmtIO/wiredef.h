#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stdafx.h"
#include "string.h"
#include <stdio.h>

#include "../Interface/VC/globalarr.h"
typedef struct _MACH_LIST{
	TCHAR List_Mach[NO_MACHINE_NO][NO_MAX_CHAR_ARR];
	UINT Select;
}MACH_LIST;
