#include "stdafx.h"

#include "..\interface\vc\colors.h"
#include "DefaultColourPickerwire.h"

IMPLEMENT_DYNCREATE(CPickerDefaultColourWire, CGenericPickerWire);

int CPickerDefaultColourWire::GetColour () const
{
	POINTS pt = GetCurSel ();
	return pt.x + pt.y * 16;
}
void CPickerDefaultColourWire::SetColour (int nColour)
{
	POINTS pt;
	pt.x = nColour % 16;
	pt.y = nColour / 16;
	SetCurSel (pt);
}

BOOL CPickerDefaultColourWire::ShowDefaultItem () const
{
	return FALSE;
}

void CPickerDefaultColourWire::MeasureSubItem(CSize &mis)
{
	mis.cx = 16; // 16 by 16 colour cell.
	mis.cy = 16;
}
void	CPickerDefaultColourWire::DrawSubItemTxt (CDC * pDC,CRect rect,UINT state,POINTS ptCur,CString strText)
{
	if (!strText.IsEmpty())
	{
		CSize Extent = pDC->GetTextExtent(strText);
		CPoint pt( rect.CenterPoint().x - Extent.cx/2, 
			rect.CenterPoint().y - Extent.cy/2 );

		if (state & ODS_SELECTED) 
			pt.Offset(1,1);

		int nMode = pDC->SetBkMode(TRANSPARENT);
		COLORREF col_com;
		COLORREF col_txt;
		col_txt = GetDefaultColour (ptCur.y + 16 * ptCur.x);
		col_com = CalcComplemental(col_txt);
		pDC->SetTextColor(col_com);

		if (state & ODS_DISABLED)
			pDC->DrawState(pt, Extent, strText, DSS_DISABLED, TRUE, 0, (HBRUSH)NULL);
		else
			pDC->TextOut(pt.x, pt.y, strText);

		pDC->SetBkMode(nMode);
	}
}

void CPickerDefaultColourWire::DrawSubItem(const DrawItemSubStruct &dis)
{
    CPen   pen, *penOld;
    pen.CreatePen(PS_SOLID, 1, ::GetSysColor(COLOR_3DSHADOW));
	CBrush *brOld, br (GetDefaultColour (dis.nColumn + 16 * dis.nRow));
	
	penOld = dis.pDC->SelectObject (&pen);
	brOld = dis.pDC->SelectObject (&br);
	dis.pDC->Rectangle (&dis.rcItem);
	dis.pDC->SelectObject (penOld);
	dis.pDC->SelectObject (brOld);
}

int	CPickerDefaultColourWire::GetColumns () const
{
	return 16;
}

int	CPickerDefaultColourWire::GetRows () const
{
	return 16;
}

///////////////////////////////////////////////////////////////////////////////



struct _Colours_
{
	COLORREF clr [MAX_COLOR];
	_Colours_ ();
} g_Colours;


// return a bunch of colours, from 0-255. Using autocad's dxf colour table
COLORREF GetDefaultColour (int n)
{
	if (n < 0 || n > 255)
		return CLR_DEFAULT;
	
	return g_Colours.clr [n];
}

double	InterpolateDouble ( double Begin, double End, double Which, double OutOf)
{
	if (OutOf == 0.0)
		return	Begin;
	return	((End - Begin) * Which / OutOf) + Begin;
}

COLORREF	InterpolateColour ( COLORREF clrStart, COLORREF clrFinish, double Which, double OutOf)
{
	return RGB (
		(int)InterpolateDouble (GetRValue (clrStart), GetRValue (clrFinish), Which, OutOf),
		(int)InterpolateDouble (GetGValue (clrStart), GetGValue (clrFinish), Which, OutOf),
		(int)InterpolateDouble (GetBValue (clrStart), GetBValue (clrFinish), Which, OutOf));
}

_Colours_::_Colours_ ()
{
	for(int i = 0;i < MAX_COLOR; i++)
	{
		clr [i] = CadColor[i];
	}
}
/*
_Colours_::_Colours_ ()
{
	clr [0]		= RGB(255,255,255);		//	Black / None.
	clr [1]		= RGB(255,0,0);		//   1	RED		
	clr [2]		= RGB (255,255,0);	//   2	YELLOW,		
	clr [3]		= RGB(0,255,0);		//   3	GREEN,		
	clr [4]		= RGB(0,255,255);	//   4	CYAN		
	clr [5]		= RGB(0,0,255);		//   5	BLUE	
	clr [6]		= RGB(255,0,255);	//   6	MAGENTA,
	clr [7]		= RGB(255,255,255);	//   7	WHITE	
	clr [8]		= RGB(32,32,32);	//   8	GRAYSCALE	
	clr [9]		= RGB(64,64,64);	//   9	GRAYSCALE
	
	int n;
	COLORREF clrFrom, clrTo;
	
	clrTo = RGB (255,0,0);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n += 2)
		clr [10 + n] = InterpolateColour (clrFrom, clrTo, double(n), 18.0);
	clrTo = RGB (255,218,185);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n += 2)
		clr [11 + n] = InterpolateColour (clrFrom, clrTo, double(n), 18.0);
	
	//  30	Orange start
	//  49	Orange finish
	clrTo = RGB (255,165,0);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [30 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	//  50	Yellow start
	//  69	Yellow finish
	clrTo = RGB (255,255,0);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [50 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	//  70	Lt green start
	//  89	Lt green finish
	clrTo = RGB (144,238,144);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [70 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	//  90	Green scale start
	// 109	Green scale finish
	clrTo = RGB (0,255,0);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [90 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 110	Lt blue green start
	// 129	Lt blue green finish
	clrTo = RGB (144,238,255);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [110 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 130	Cyan Scale start
	// 149	Cyan Scale finish
	clrTo = RGB (0,255,255);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [130 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 150	Lt blue start
	// 169	Lt blue finish
	clrTo = RGB (144,144,255);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [150 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 170	Blue scale start
	// 189	Blue scale finish
	clrTo = RGB (0,0,255);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [170 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 190	Purple start
	// 209	Purple finish
	clrTo = RGB (160,32,240);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [190 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 210	Magenta start
	// 229	Magenta finish
	clrTo = RGB (255,0,255);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [210 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	// 230	Reddish magenta start
	// 249	Reddish magenta finish
	clrTo = RGB (255,0,144);
	clrFrom = InterpolateColour (RGB(0,0,0), clrTo, 0.25, 1.0);
	for (n = 0; n < 20; n++)
		clr [230 + n] = InterpolateColour (clrFrom, clrTo, double(n), 19.0);
	
	clr [250]	= RGB(96,96,96);	// 250	Gray start
	clr [251]	= RGB(128,128,128);	// 251
	clr [252]	= RGB(160,160,160);	// 252
	clr [253]	= RGB(192,192,192);	// 253
	clr [254]	= RGB(224,224,224);	// 254
	clr [255]	= RGB(255,255,255);	// 255	Gray finish}
}
*/
