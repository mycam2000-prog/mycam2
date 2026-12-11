
#include "stdafx.h"
#include "global.h"
#include "../mydraw/GlobalSet_Draw.h"
class EMTIO_EXPORT CSetEMTInit
{
	public:
	CSetEMTInit(){};
	~CSetEMTInit(){};
	void init(HWND hwndCommand,CWnd * pWnd,
		  PVIEW pViewProperty,CDrawLinkArray * pDArr)
	{
		g_hwndCommand = hwndCommand;
		g_pCWnd = pWnd;
		g_pViewProperty = pViewProperty;
		g_pDArray = pDArr;
	}
	
	void InitGlobalValue()
	{
		for(int i=0;i < g_NO_ARR; i++)
			g_SetValueArr(i,0);
	}
};