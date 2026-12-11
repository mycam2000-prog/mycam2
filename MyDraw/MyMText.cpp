#include "StdAfx.h"
#include "MyText.h"
#include "MymText.h"
#include "global_draw.h"


// VERSIONABLE_SCHEMA | 2) 26/08/14 
// m_TextStruct changed from ENTTEXT to ENTMTEXT

IMPLEMENT_SERIAL(CMyMText,CObject,VERSIONABLE_SCHEMA | 2)
// ===========================================================================
// MTEXT outline rendering
//
// The MTEXT contents string is split into single lines (\P) and each line is
// handed to CMyText::SetText(), which turns the characters into SHX stroke
// geometry (CLine segments) inside its own CPolyLine. The generated segments
// are then copied into this entity's m_pEnt, offset by the line number and by
// the MTEXT attachment point, rotated and finally moved to the insertion
// point. Because everything ends up in m_pEnt, the inherited OpenGL display
// path (CMyText::Display / DisplaySub / glPlotEntity) draws MTEXT without any
// further change - it only ever touches m_pEnt.
// ===========================================================================

namespace {

// AutoCAD default distance between two baselines = 1.66 * text height.
const double MTEXT_LINESPACE = 5.0 / 3.0;
// MyCAM 의 SHX 스트로크 폭은 DXF 텍스트 스타일이 참조하는 실제 폰트와 완전히
// 같지 않다. 그래서 group 41(참조 사각형 폭)에 딱 맞춰 줄바꿈을 판단하면
// AutoCAD 라면 한 줄에 들어갔을 문장이 폭 계산이 살짝 더 커서 한 줄 더
// 잘리는 경우가 생긴다 (예: "3*6-2EA" 가 불필요하게 더 쪼개짐).
// 여유값을 둬서 이런 오탐을 줄인다. 값은 실측 샘플로 조정 가능.
const double MTEXT_WRAP_TOLERANCE  =1.15;

// CMyText::SetText() adds a fixed my = 0.625 offset for the bottom-left
// justification. It is compensated here so that the block anchoring
// (top / middle / bottom) is measured from the real baseline.
const double MTEXT_BASE_FIX  = 0.625;

struct MTextLine
{
	CString str;
	double  hfac;      // > 0 : factor of the nominal height,  < 0 : absolute height
	MTextLine() { hfac = 1.0; }
};

int HexVal(TCHAR c)
{
	if(c >= _T('0') && c <= _T('9')) return (int)(c - _T('0'));
	if(c >= _T('a') && c <= _T('f')) return (int)(c - _T('a')) + 10;
	if(c >= _T('A') && c <= _T('F')) return (int)(c - _T('A')) + 10;
	return 0;
}

// Append a code point written as \U+XXXX. Under MBCS it is converted to CP949.
void AppendUnicode(CString& dst, unsigned int wc)
{
#ifdef _UNICODE
	dst += (TCHAR)wc;
#else
	wchar_t w = (wchar_t)wc;
	char    mb[8];
	int     nb;
	memset(mb, 0, sizeof(mb));
	nb = WideCharToMultiByte(949, 0, &w, 1, mb, sizeof(mb) - 1, NULL, NULL);
	if(nb > 0)
		dst += CString(mb);
#endif
}

// -------------------------------------------------------------------------
// Split the raw MTEXT contents into plain text lines and drop the inline
// formatting codes. Supported: \P \~ \\ \{ \} \L \l \O \o \K \k \U+XXXX
// \S..^..;  \H..;  and the "skip until ';'" group \A \C \c \F \f \W \Q \T \p.
// Braces are treated as pure grouping characters.
// -------------------------------------------------------------------------
// -------------------------------------------------------------------------
// Measure the width of one already-decoded line, in drawing units.
// A throw-away CMyText is built at origin, rotation 0, and its stroke
// extents are used - the same geometry that is drawn later.
// -------------------------------------------------------------------------
static double MTextLineWidth(HDC hdc, PVIEW pView, LPCTSTR sz,
                             double h, double wf, int color, int layer)
{
	if((sz == NULL) || (sz[0] == _T('\0'))) return 0.0;

	CMyText* pT = new CMyText(color, layer);
	pT->SetHeight(h);
	pT->SetWidthFactor(wf);
	pT->SetRotationAngle(0.0);
	pT->SetJustification(TJ_BOTTOMLEFT);
	pT->SetOriginPoint(CDPoint(0.0, 0.0, 0.0));
	pT->SetText(hdc, pView, (LPTSTR)sz);

	double l = 0.0, r = 0.0;
	const std::vector<CDPoint>& vp = pT->GetPoints();
	for(size_t k = 0; k < vp.size(); k++)
	{
		if((k == 0) || (vp[k].x < l)) l = vp[k].x;
		if((k == 0) || (vp[k].x > r)) r = vp[k].x;
	}
	delete pT;
	return (r - l);
}

// -------------------------------------------------------------------------
// Break one decoded line so that every piece fits into dWidth (DXF group 41,
// the MTEXT reference rectangle width). Spaces are the preferred break
// points; a single word that is still too wide is broken per character
// (_tcsinc keeps CP949 double-byte characters intact).
// dWidth <= 0 means "no wrapping".
// -------------------------------------------------------------------------
static void MTextWrapLine(HDC hdc, PVIEW pView, LPCTSTR szLine,
                          double h, double wf, int color, int layer,
                          double dWidth, std::vector<CString>& arrOut)
{
	CString src = szLine;
	if((dWidth <= 0.0) || src.IsEmpty())
	{
		arrOut.push_back(src);
		return;
	}

	double dWidthChk = dWidth * MTEXT_WRAP_TOLERANCE;
	CString cur, word;
	int i = 0;
	int len = src.GetLength();
	while(i <= len)
	{
		TCHAR ch = (i < len) ? src[i] : _T('\0');
		bool bEnd = (i >= len);

		if(!bEnd && (ch != _T(' ')))
		{
			// keep double-byte characters together
			LPCTSTR p0 = (LPCTSTR)src + i;
			LPCTSTR p1 = _tcsinc(p0);
			int step = (int)(p1 - p0);
			if(step < 1) step = 1;
			word += src.Mid(i, step);
			i += step;
			continue;
		}

		if(!word.IsEmpty())
		{
			CString test = cur;
			if(!test.IsEmpty()) test += _T(' ');
			test += word;

			if(!cur.IsEmpty() &&
			   (MTextLineWidth(hdc, pView, (LPCTSTR)test, h, wf, color, layer) > dWidthChk))
			{
				arrOut.push_back(cur);
				cur = word;
			}
			else
				cur = test;

			// one word alone is wider than the box -> break per character
			// (character-level breaking uses the hard dWidth, not the
			//  tolerance-padded one, since this is a last-resort fallback
			//  to avoid a single word overflowing the box badly)
			if(MTextLineWidth(hdc, pView, (LPCTSTR)cur, h, wf, color, layer) > dWidth)
			{
				CString part;
				int k = 0;
				int n2 = cur.GetLength();
				while(k < n2)
				{
					LPCTSTR q0 = (LPCTSTR)cur + k;
					LPCTSTR q1 = _tcsinc(q0);
					int st = (int)(q1 - q0);
					if(st < 1) st = 1;
					CString one = cur.Mid(k, st);
					CString test2 = part + one;
					if(!part.IsEmpty() &&
					   (MTextLineWidth(hdc, pView, (LPCTSTR)test2, h, wf, color, layer) > dWidth))
					{
						arrOut.push_back(part);
						part = one;
					}
					else
						part = test2;
					k += st;
				}
				cur = part;
			}
			word.Empty();
		}

		if(bEnd) break;
		i++;                                   // skip the space
	}

	if(!cur.IsEmpty() || arrOut.empty())
		arrOut.push_back(cur);
}

void MTextParse(LPCTSTR pSrc, std::vector<MTextLine>& arrOut)
{
	CString cur;
	double  hfac = 1.0;
	int     i    = 0;
	int     len  = (pSrc != NULL) ? (int)_tcslen(pSrc) : 0;

	// Skip leading font-attr remnant without opening brace.
	// e.g. "i0|c129|p50;text" left by old SetSubAdjust stripping "\fName|b0|"
	// Real remnants always contain '|' — guard against falsely matching
	// plain dimension text like "R4.1" (letter + digit, but no '|').
	if(len > 2
	   && pSrc[0] != _T('{') && pSrc[0] != _T('\\')
	   && ((pSrc[0] >= _T('a') && pSrc[0] <= _T('z'))
	       || (pSrc[0] >= _T('A') && pSrc[0] <= _T('Z')))
	   && pSrc[1] >= _T('0') && pSrc[1] <= _T('9')
	   && _tcschr(pSrc, _T('|')) != NULL)
	{
		while(i < len && pSrc[i] != _T(';')) i++;
		if(i < len) i++;
	}

	while(i < len)
	{
		TCHAR ch = pSrc[i];

		if(ch == _T('}'))
		{
			i++;
			continue;
		}
		if(ch == _T('{'))
		{
			i++;
			// If next char is NOT \ but looks like a font attr remnant
			// (e.g. "i0|c129|p50;" left by SetSubAdjust stripping "\fName|b0|")
			// skip to the semicolon.  Real remnants always contain '|'.
			if(i < len && pSrc[i] != _T('\\')
			   && (pSrc[i] >= _T('a') && pSrc[i] <= _T('z') ||
			       pSrc[i] >= _T('A') && pSrc[i] <= _T('Z'))
			   && i + 1 < len && pSrc[i+1] >= _T('0') && pSrc[i+1] <= _T('9')
			   && _tcschr(&pSrc[i], _T('|')) != NULL)
			{
				// skip "x0|...|xx00;" font attr remnant
				while(i < len && pSrc[i] != _T(';')) i++;
				if(i < len) i++;  // skip ';'
			}
			continue;
		}

		if(ch != _T('\\'))
		{
			cur += ch;
			i++;
			continue;
		}

		if(i + 1 >= len)                       // trailing backslash
		{
			i++;
			continue;
		}

		switch(pSrc[i+1])
		{
		case _T('P'):                          // paragraph break
		case _T('X'):
			{
				MTextLine ln;
				ln.str  = cur;
				ln.hfac = hfac;
				arrOut.push_back(ln);
				cur.Empty();
			}
			i += 2;
			break;

		case _T('~'):  cur += _T(' ');  i += 2; break;   // non breaking space
		case _T('\\'): cur += _T('\\'); i += 2; break;
		case _T('{'):  cur += _T('{');  i += 2; break;
		case _T('}'):  cur += _T('}');  i += 2; break;

		case _T('L'): case _T('l'):            // underline  on / off
		case _T('O'): case _T('o'):            // overline   on / off
		case _T('K'): case _T('k'):            // strike     on / off
			i += 2;
			break;

		case _T('U'):                          // \U+XXXX
			if((i + 6 < len) && (pSrc[i+2] == _T('+')))
			{
				unsigned int wc = 0;
				int k;
				for(k = 0; k < 4; k++)
					wc = wc * 16 + (unsigned int)HexVal(pSrc[i+3+k]);
				AppendUnicode(cur, wc);
				i += 7;
			}
			else
				i += 2;
			break;

		case _T('S'):                          // stacked text  \Supper^lower;
			{
				int     j    = i + 2;
				bool    bLow = false;
				CString up, lo;
				while((j < len) && (pSrc[j] != _T(';')))
				{
					TCHAR c = pSrc[j];
					if((bLow == false) &&
					   ((c == _T('^')) || (c == _T('/')) || (c == _T('#'))))
						bLow = true;
					else if(bLow == true)
						lo += c;
					else
						up += c;
					j++;
				}
				cur += up;
				if(lo.IsEmpty() == FALSE)
				{
					cur += _T('/');
					cur += lo;
				}
				i = (j < len) ? j + 1 : j;
			}
			break;

		case _T('H'):                          // height   \H2x;   or   \H2.5;
			{
				int     j = i + 2;
				CString val;
				while((j < len) && (pSrc[j] != _T(';')) &&
				      (pSrc[j] != _T('x')) && (pSrc[j] != _T('X')))
					val += pSrc[j++];

				bool   bRel = ((j < len) && ((pSrc[j] == _T('x')) || (pSrc[j] == _T('X'))));
				double v    = _tstof(val);
				if(v > 0.0)
					hfac = (bRel == true) ? v : -v;

				while((j < len) && (pSrc[j] != _T(';'))) j++;
				i = (j < len) ? j + 1 : j;
			}
			break;

		case _T('A'): case _T('C'): case _T('c'):    // alignment / colour
		case _T('F'): case _T('f'): case _T('W'):    // font / width factor
		case _T('Q'): case _T('T'): case _T('p'):    // oblique / tracking / paragraph
			{
				int j = i + 2;
				while((j < len) && (pSrc[j] != _T(';'))) j++;
				i = (j < len) ? j + 1 : j;
			}
			break;

		default:
			i += 2;
			break;
		}
	}

	MTextLine ln;
	ln.str  = cur;
	ln.hfac = hfac;
	arrOut.push_back(ln);
}

} // namespace


CMyMText::CMyMText(void)
{
	SetShapeType(ENT_MTEXT);
	m_TextStruct.TextData.WidthFactor = 1;
	m_pRect->left = DBL_MAX;
	m_pRect->right = -DBL_MAX;
	m_pRect->bottom = DBL_MAX;
	m_pRect->top = -DBL_MAX;
	m_ptDir = CDPoint(0,0,0);

	m_TextStruct.TextData.WidthFactor = 1;
	m_TextStruct.TextData.Justification = TJ_BOTTOMCENTER;
	m_uFormat = 0;
	m_dLineSpaceFactor = 1.0;
	m_dRefWidth = 0.0;
}

CMyMText::CMyMText(int color,int layer)
{
	SetShapeType(ENT_MTEXT);
	SetColor(color);
	SetLayer(layer);
	m_pRect->left = DBL_MAX;
	m_pRect->right = -DBL_MAX;
	m_pRect->bottom = DBL_MAX;
	m_pRect->top = -DBL_MAX;
	m_ptDir = CDPoint(0,0,0);
	m_TextStruct.TextData.WidthFactor = 1;
	m_TextStruct.TextData.Justification = TJ_BOTTOMCENTER;
	m_uFormat = 0;
	m_dLineSpaceFactor = 1.0;
	m_dRefWidth = 0.0;
}

CMyMText::~CMyMText(void)
{
}


void CMyMText::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{	// storing code
		ar.Write(&m_TextStruct,sizeof(ENTMTEXT));
		ar << m_ptDir.x << m_ptDir.y << m_ptDir.z;
	}
	else
	{	// loading code
		UINT nSchema = ar.GetObjectSchema();
		if(nSchema == 1)
		{ //ver=612
			// Old format: m_TextStruct was ENTTEXT (no PtDirFont field).
			// m_ptDir was stored separately after the struct.
			ENTTEXT oldStruct;
			ZeroMemory(&oldStruct, sizeof(ENTTEXT));
			ar.Read(&oldStruct, sizeof(ENTTEXT));
			ar >> m_ptDir.x >> m_ptDir.y >> m_ptDir.z;

			// Convert ENTTEXT -> ENTMTEXT
			ZeroMemory(&m_TextStruct, sizeof(ENTMTEXT));
			m_TextStruct.Point0   = oldStruct.Point0;
			m_TextStruct.TextData = oldStruct.TextData;
			_tcscpy(m_TextStruct.strText, oldStruct.strText);
			m_TextStruct.PtDirFont.x = m_ptDir.x;
			m_TextStruct.PtDirFont.y = m_ptDir.y;
			m_TextStruct.PtDirFont.z = m_ptDir.z;
		}
		else
		{
			// New format (schema 2): m_TextStruct is ENTMTEXT.
			ar.Read(&m_TextStruct, sizeof(ENTMTEXT));
			ar >> m_ptDir.x >> m_ptDir.y >> m_ptDir.z;
		}
		SyncToBase();
		// Build geometry. Guard against no GL context at load time.
		if(g_hdcDrawView != NULL)
			SetText(g_hdcDrawView, g_pDrawView);
		else
			m_bDirty = true;  // deferred: built on first Display()
	}
}

CDraw * CMyMText::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyMText();
	pDraw->Duplicate(this);
	return pDraw;
}

void CMyMText::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	m_TextStruct.Point0 = ((CMyMText*)pDraw)->m_TextStruct.Point0;
	_tcscpy(m_TextStruct.strText, ((CMyMText*)pDraw)->m_TextStruct.strText);
	m_TextStruct.TextData.Height = ((CMyMText*)pDraw)->m_TextStruct.TextData.Height;
	m_TextStruct.TextData.RotationAngle = ((CMyMText*)pDraw)->m_TextStruct.TextData.RotationAngle;
	m_TextStruct.TextData.WidthFactor = ((CMyMText*)pDraw)->m_TextStruct.TextData.WidthFactor;
	m_TextStruct.TextData.Oblique = ((CMyMText*)pDraw)->m_TextStruct.TextData.Oblique;
	m_TextStruct.TextData.GenerationFlag = ((CMyMText*)pDraw)->m_TextStruct.TextData.GenerationFlag;
	m_TextStruct.TextData.Justification = ((CMyMText*)pDraw)->m_TextStruct.TextData.Justification;
	m_TextStruct.TextData.SecondAlignmentPoint = ((CMyMText*)pDraw)->m_TextStruct.TextData.SecondAlignmentPoint;
	m_TextStyle.Objhandle = ((CMyMText*)pDraw)->m_TextStyle.Objhandle;
	m_ptDir = ((CMyMText*)pDraw)->m_ptDir;
	m_dLineSpaceFactor = ((CMyMText*)pDraw)->m_dLineSpaceFactor;
	m_dRefWidth = ((CMyMText*)pDraw)->m_dRefWidth;

	m_TextStyle = ((CMyMText*)pDraw)->m_TextStyle;

	SetOriginPoint(CDPoint(m_TextStruct.Point0.x,m_TextStruct.Point0.y,m_TextStruct.Point0.z));
	SyncToBase();
	SetText(g_GetHDC(), g_GetVIEW());
}


void CMyMText::SetMTextData(LPVOID pEntityData)
{
		m_TextStruct.Point0 = ((PENTMTEXT)pEntityData)->Point0;
		_tcscpy(m_TextStruct.strText,((PENTMTEXT)pEntityData)->strText);
		m_TextStruct.TextData.Height = ((PENTMTEXT)pEntityData)->TextData.Height;
		// group 41 (reference rectangle width) is carried in the WidthFactor
		// field by CCAD_IO::ReadMTextData, because DXFENTMTEXT has no field of
		// its own and adding one would change sizeof(ENTMTEXT) (Serialize).
		// MTEXT has no per-entity width factor, so the field is free.
		{
			double dRef = ((PENTMTEXT)pEntityData)->TextData.WidthFactor;
			m_dRefWidth = ((dRef > 0.0) && (dRef < 1e8)) ? dRef : 0.0;
		}
		m_TextStruct.TextData.WidthFactor = 1.0;
		m_TextStruct.TextData.Oblique = ((PENTMTEXT)pEntityData)->TextData.Oblique;
		m_TextStruct.TextData.GenerationFlag = ((PENTMTEXT)pEntityData)->TextData.GenerationFlag;
		m_TextStruct.TextData.Justification = ((PENTMTEXT)pEntityData)->TextData.Justification;
		m_TextStruct.TextData.SecondAlignmentPoint = ((PENTMTEXT)pEntityData)->TextData.SecondAlignmentPoint;
		m_TextStyle.Objhandle = ((PENTMTEXT)pEntityData)->TextData.TextStyleObjhandle;
		m_ptDir.x = ((PENTMTEXT)pEntityData)->PtDirFont.x;
		m_ptDir.y = ((PENTMTEXT)pEntityData)->PtDirFont.y;
		m_ptDir.z = ((PENTMTEXT)pEntityData)->PtDirFont.z;

		// Group 11/21/31 (X axis direction vector) wins over group 50 when it
		// is present. atan2 is used so that every quadrant and the vertical
		// case (x == 0) are handled.
		if((m_ptDir.x == 0.0) && (m_ptDir.y == 0.0))
		{
			m_TextStruct.TextData.RotationAngle = ((PENTMTEXT)pEntityData)->TextData.RotationAngle;
		}
		else if((m_ptDir.x == 1.0) && (m_ptDir.y == 0.0))
		{
			m_TextStruct.TextData.RotationAngle = ((PENTMTEXT)pEntityData)->TextData.RotationAngle;
		}
		else
		{
			m_TextStruct.TextData.RotationAngle = atan2(m_ptDir.y, m_ptDir.x) * PI_DEG;
		}

		SetOriginPoint(CDPoint(m_TextStruct.Point0.x,m_TextStruct.Point0.y,m_TextStruct.Point0.z));
//		SyncToBase();
		m_bDirty = true;
		//		SetRect();
}

void CMyMText::SyncToBase()
{
	m_TextStruct.Point0                        = m_TextStruct.Point0;
	m_TextStruct.TextData.Height               = m_TextStruct.TextData.Height;
	m_TextStruct.TextData.RotationAngle        = m_TextStruct.TextData.RotationAngle;
	m_TextStruct.TextData.WidthFactor          = m_TextStruct.TextData.WidthFactor;
	m_TextStruct.TextData.Oblique              = m_TextStruct.TextData.Oblique;
	m_TextStruct.TextData.GenerationFlag       = m_TextStruct.TextData.GenerationFlag;
	m_TextStruct.TextData.Justification        = m_TextStruct.TextData.Justification;
	m_TextStruct.TextData.SecondAlignmentPoint = m_TextStruct.TextData.SecondAlignmentPoint;
	m_TextStruct.TextData.TextStyleObjhandle   = m_TextStruct.TextData.TextStyleObjhandle;
	_tcscpy(m_TextStruct.strText, m_TextStruct.strText);
}

CString CMyMText::GetMessageInfo(CDPoint ptOrg,int mode)
{
	CString str,strinfo;
	str.LoadStringW(g_hInstance,IDS_MESSAGE_MTEXT);
	strinfo.Format(str,GetColorNo(),GetLayer(),GetTextPoint().x-ptOrg.x,GetTextPoint().y-ptOrg.y,
		GetHeight(),GetRotationAngle(),GetJustification(),GetText());
	return strinfo;
}

LPTSTR CMyMText::ConvertSpecialText(LPTSTR str)
{
	int cnt;
	bool bchg = false;
	CString strOrg = str;
	cnt =	strOrg.Find('\\');
	if(cnt > -1)
	{
		cnt =	strOrg.Find(_T("U+2205"));
		if(cnt > -1)
		{
			strOrg = strOrg.Mid(cnt+6);
			strOrg = _T("%%c")+strOrg;
			bchg = true;
		}
		else if(-1 < (cnt =	strOrg.Find(_T("U+00B0"))))
		{
			if(cnt > -1)
			{
				strOrg = strOrg.Mid(cnt+6);
				strOrg = _T("%%d")+strOrg;
				bchg = true;
			}
		}
		else if(-1 < (cnt =	strOrg.Find(_T("U+00B1"))))
//		else if(cnt =	strOrg.Find(_T("U+00B1")) > -1)
		{
			if(cnt > -1)
			{
				strOrg = strOrg.Mid(cnt+6);
				strOrg = _T("%%p")+strOrg;
				bchg = true;
			}
		}
		if(bchg == true)
		{
			_tcscpy( m_TextStruct.strText,strOrg.GetBuffer());
			DecodeText(GetText(), m_TextStruct.strText);
		}
	}
	return strOrg.GetBuffer();
}

// -------------------------------------------------------------------------
// Map the MTEXT attachment point (group 71) to a horizontal and a vertical
// anchor.  nHor : 0 = left, 1 = center, 2 = right
//          nVer : 0 = top,  1 = middle, 2 = bottom
// -------------------------------------------------------------------------
void CMyMText::GetAttachment(int& nHor, int& nVer)
{
	nHor = 0;
	nVer = 0;
	switch(m_TextStruct.TextData.Justification)
	{
	case MTJ_TOPLEFT:      nHor = 0; nVer = 0; break;
	case MTJ_TOPCENTER:    nHor = 1; nVer = 0; break;
	case MTJ_TOPRIGHT:     nHor = 2; nVer = 0; break;
	case MTJ_MIDDLELEFT:   nHor = 0; nVer = 1; break;
	case MTJ_MIDDLECENTER: nHor = 1; nVer = 1; break;
	case MTJ_MIDDLERIGHT:  nHor = 2; nVer = 1; break;
	case MTJ_BOTTOMLEFT:   nHor = 0; nVer = 2; break;
	case MTJ_BOTTOMCENTER: nHor = 1; nVer = 2; break;
	case MTJ_BOTTOMRIGHT:  nHor = 2; nVer = 2; break;
	default:               nHor = 0; nVer = 0; break;
	}
}


/*-------------------------------------------------------------------*
 |  DecodeText                                                       |
 |  Descriptions:                                                    |
 |      Converts DXF text to windows compatible text to be shown     |
 |  Inputs:                                                          |
 |      LPCTSTR TextIn = pointer to the current Text to be decoded   |
 |      LPTSTR TextOut = pointer to the decoded output Text          |
 |  Output:                                                          |
 |      length of the decoded output Text                            |
 *-------------------------------------------------------------------*/
UINT CMyMText::DecodeText(LPCTSTR TextIn, LPTSTR TextOut)
{
	UINT i, l, j;
	CString msg;
	msg.Format(_T("%s"),TextIn);
	l=msg.GetLength();
	j=0;
	for(i=0; i<l; i++)
	{
		if((TextIn[i]=='%') && (i<l-2))
		{
			if(TextIn[i+1]=='%')
			{
				switch(TextIn[i+2])
				{
				case 'o':
				case 'O':
				case 'u':
				case 'U':
					break;
				case 'd':
				case 'D':
					TextOut[j++]=(TCHAR)0x01; // degree marker
					break;
				case 'p':
				case 'P':
					TextOut[j++]=(TCHAR)0x02; // plusminus marker
					break;
				case 'c':
				case 'C':
					TextOut[j++]=(TCHAR)0x03; // diameter marker
					break;
				case '%':
					TextOut[j++]='%';
					break;
				default:
					TextOut[j++]=TextIn[i+2];
				}
				i += 2;
			}
			else
				TextOut[j++]=TextIn[i];
		}
		else
			TextOut[j++]=TextIn[i];
	}

	TextOut[j]=0;
	return j;
}


// -------------------------------------------------------------------------
// Build the stroke outline of the whole MTEXT block into m_pEnt.
// -------------------------------------------------------------------------
void CMyMText::SetText(HDC hdc, PVIEW pView, LPTSTR txt)
{
	if(txt)
		_tcscpy(m_TextStruct.strText, txt);

	// Discard previous display list.
	if(GetNoGenList() != 0)
	{
		if(wglGetCurrentContext() != NULL)
			glDeleteLists(GetNoGenList(), 2);
		SetNoGenList(0);
	}

	// m_pEnt is kept alive for Move/Rotate/Scale/GetRect but its children
	// are cleared - rendering now uses m_vecPoints directly.
	m_vecPoints.clear();

	std::vector<MTextLine> arrLine;
	MTextParse(m_TextStruct.strText, arrLine);

	int n = (int)arrLine.size();
	if(n <= 0)
	{
		SetRect();
		return;
	}

	// ---- nominal text parameters ----------------------------------------
	double hNom = m_TextStruct.TextData.Height;
	// LastHeightUsed may contain the reference rectangle width (group 41)
	// if the style was used for a previous MTEXT. Use a safe default instead.
	if(hNom <= 0.0 || hNom > 10000.0)
		hNom = 2.5;

	double wf = m_TextStruct.TextData.WidthFactor;
	if((wf <= 0.01) || (wf > 10.0)) wf = 1.0;

	double fac = m_dLineSpaceFactor;
	if((fac < 0.25) || (fac > 4.0)) fac = 1.0;
	double dLine = hNom * MTEXT_LINESPACE * fac;

	// ---- decode escapes, then wrap to the reference width (group 41) ---
	{
		std::vector<MTextLine> arrWrap;
		for(int wi = 0; wi < n; wi++)
		{
			TCHAR szDec0[2048];
			memset(szDec0, 0, sizeof(szDec0));
			DecodeText((LPCTSTR)arrLine[wi].str, szDec0);

			double hL = (arrLine[wi].hfac >= 0.0) ? (hNom * arrLine[wi].hfac)
			                                      : (-arrLine[wi].hfac);

			std::vector<CString> arrPart;
			MTextWrapLine(hdc, pView, szDec0, hL, wf,
			              GetColorNo(), GetLayer(), m_dRefWidth, arrPart);

			for(size_t wp = 0; wp < arrPart.size(); wp++)
			{
				MTextLine ln;
				ln.str  = arrPart[wp];
				ln.hfac = arrLine[wi].hfac;
				arrWrap.push_back(ln);
			}
		}
		arrLine.swap(arrWrap);
		n = (int)arrLine.size();
		if(n <= 0)
		{
			SetRect();
			return;
		}
	}

	// ---- pass 1 : build every line at origin, collect strokes ----------
	std::vector<CMyText*>           arrObj;
	std::vector<double>             arrLeft;
	std::vector<double>             arrRight;

	int i;
	for(i = 0; i < n; i++)
	{
		double h = (arrLine[i].hfac >= 0.0) ? (hNom * arrLine[i].hfac)
		                                    : (-arrLine[i].hfac);

		CMyText* pT = new CMyText(GetColorNo(), GetLayer());
		pT->SetHeight(h);
		pT->SetWidthFactor(wf);
		pT->SetRotationAngle(0.0);
		pT->SetJustification(TJ_BOTTOMLEFT);
		pT->SetOriginPoint(CDPoint(0.0, 0.0, 0.0));

		// arrLine[] is already decoded and wrapped above
		pT->SetText(hdc, pView, (LPTSTR)(LPCTSTR)arrLine[i].str);

		double l = 0.0, r = 0.0;
		const std::vector<CDPoint>& vpR = pT->GetPoints();
		for(size_t ki = 0; ki < vpR.size(); ki++)
		{
			if(vpR[ki].x < l || ki == 0) l = vpR[ki].x;
			if(vpR[ki].x > r || ki == 0) r = vpR[ki].x;
		}

		arrObj.push_back(pT);
		arrLeft.push_back(l);
		arrRight.push_back(r);
	}

	// ---- pass 2 : place lines, accumulate strokes into m_vecPoints ------
	// m_vecPoints uses NaN as a pen-up separator between line segments.
	// Each stroke is stored as two consecutive points (start, end).
	// A NaN sentinel between strokes signals a new GL_LINES pair.
	const double kNaN = std::numeric_limits<double>::quiet_NaN();

	int nHor, nVer;
	GetAttachment(nHor, nVer);

	double dTotal = (n > 1) ? ((double)(n - 1) * dLine) : 0.0;
	double y0 = 0.0;
	if(nVer == 0)      y0 = -hNom;
	else if(nVer == 1) y0 = (dTotal - hNom) / 2.0;
	else               y0 = dTotal;

	double ang  = m_TextStruct.TextData.RotationAngle / PI_DEG;
	double cosA = cos(ang);
	double sinA = sin(ang);
	// Store strokes in local coords (origin=0,0).
	// Point0 is applied at render time (DrawMTextPoints) and in bounding rect.
	const double tx = 0.0;
	const double ty = 0.0;

	for(i = 0; i < n; i++)
	{
		CMyText* pT = arrObj[i];

		double dx = 0.0;
		if(nHor == 1)      dx = -(arrLeft[i] + arrRight[i]) / 2.0;
		else if(nHor == 2) dx = -arrRight[i];

		double dy = y0 - (double)i * dLine - MTEXT_BASE_FIX;

		// pT->m_vecPoints: scale+justify applied (pT origin=0,0, rotation=0).
		// Apply line-offset (dx,dy) and block rotation here.
		const std::vector<CDPoint>& vp = pT->GetPoints();
		for(size_t k = 0; k + 1 < vp.size(); k += 2)
		{
			// local coords: add line-offset
			double ax = vp[k  ].x + dx;
			double ay = vp[k  ].y + dy;
			double bx = vp[k+1].x + dx;
			double by = vp[k+1].y + dy;

			// block rotation + insertion point
			double rx0 = ax * cosA - ay * sinA + tx;
			double ry0 = ax * sinA + ay * cosA + ty;
			double rx1 = bx * cosA - by * sinA + tx;
			double ry1 = bx * sinA + by * cosA + ty;

			m_vecPoints.push_back(CDPoint(rx0, ry0, 0.0));
			m_vecPoints.push_back(CDPoint(rx1, ry1, 0.0));
		}
//		TRACE(_T("  line[%d] added %d pts, total vecPoints=%d\n"),
//		      i, (int)pT->m_strokes.size()*2, (int)m_vecPoints.size());

		delete pT;
	}

	// ---- update bounding rect from m_vecPoints (world coords) ----------
	{
		double ox = m_TextStruct.Point0.x;
		double oy = m_TextStruct.Point0.y;
		if(m_vecPoints.empty())
		{
			// no geometry: collapse rect to insertion point
			m_pRect->left = m_pRect->right  = ox;
			m_pRect->bottom = m_pRect->top  = oy;
		}
		else
		{
			m_pRect->left   = DBL_MAX;
			m_pRect->right  = -DBL_MAX;
			m_pRect->bottom = DBL_MAX;
			m_pRect->top    = -DBL_MAX;
			for(size_t k = 0; k < m_vecPoints.size(); k++)
			{
				m_vecPoints[k].x += ox;
				m_vecPoints[k].y += oy;
				if(m_vecPoints[k].x < m_pRect->left)   m_pRect->left   = m_vecPoints[k].x;
				if(m_vecPoints[k].x > m_pRect->right)  m_pRect->right  = m_vecPoints[k].x;
				if(m_vecPoints[k].y < m_pRect->bottom) m_pRect->bottom = m_vecPoints[k].y;
				if(m_vecPoints[k].y > m_pRect->top)    m_pRect->top    = m_vecPoints[k].y;
			}
		}
	}

//	TRACE(_T("MTEXT SetText DONE: vecPoints=%d rect=%.2f,%.2f~%.2f,%.2f\n"),
//	      (int)m_vecPoints.size(),
//	      m_pRect->left, m_pRect->bottom, m_pRect->right, m_pRect->top);
	SetOriginPoint(CDPoint(m_TextStruct.Point0.x,
	                       m_TextStruct.Point0.y,
	                       m_TextStruct.Point0.z));
//	SyncToBase();
//	SetRect();
}


// -------------------------------------------------------------------------
// SetRect: override CMyText::SetRect which looks at m_pEnt (always empty
// for MTEXT). We maintain m_pRect directly in SetText(), so this is a no-op
// unless m_vecPoints is empty, in which case we collapse to Point0.
// -------------------------------------------------------------------------
void CMyMText::SetRect()
{
//	if(!m_vecPoints.empty()) return;   // already set by SetText()
	double ox = m_TextStruct.Point0.x;
	double oy = m_TextStruct.Point0.y;
	m_pRect->left = m_pRect->right  = ox;
	m_pRect->bottom = m_pRect->top  = oy;
}

// -------------------------------------------------------------------------
// OpenGL output. Identical to CMyText, listed here only to make the entity
// self contained - everything is drawn out of m_pEnt.
// -------------------------------------------------------------------------
void CMyMText::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//    TRACE(_T("MText Display: nList=%d dirty=%d vecPts=%d ox=%.2f oy=%.2f\n"),
//          GetNoGenList(), (int)m_bDirty,
//          (int)m_vecPoints.size(),
//          m_TextStruct.Point0.x, m_TextStruct.Point0.y);
	// Deferred build: SetText was skipped at load time (no GL context).
	if(m_vecPoints.empty() && m_TextStruct.strText[0] != 0)
	{
		SetText(g_hdcDrawView, g_pDrawView);
		if(m_vecPoints.empty()) return;
	}
	else if(m_vecPoints.empty())
		return;

	glSetLineType(ltype, pView->ZoomLevel);

	if(GetNoGenList() == 0)
	{
		if(s_bInListCompile) return;
		SetNoGenList(glGenLists(2));
		if(GetNoGenList() == 0)
		{
			// glGenLists failed - immediate mode fallback
			DrawMTextPoints(rgbcolor);
			return;
		}
		m_bDirty = true;
	}

	if(m_bDirty)
	{
		// normal color list - geometry + color baked in
		glNewList(GetNoGenList(), GL_COMPILE);
			glDisable(GL_LINE_STIPPLE);   // text is always solid
			DrawMTextPoints(rgbcolor);
		glEndList();

		// selected color list
		glNewList(GetNoGenList()+1, GL_COMPILE);
			glDisable(GL_LINE_STIPPLE);   // text is always solid
			DrawMTextPoints(CadColor[g_Color_Select()]);
		glEndList();

		m_bDirty = false;
	}

	glCallList(GetNoGenList());
}

// Draw all MTEXT strokes from m_vecPoints using GL_LINES.
// m_vecPoints layout: consecutive pairs (p0, p1) are one segment.
// Count is always even.

void CMyMText::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(m_vecPoints.empty()) return;
	DrawMTextPoints(rgbcolor);
}

void CMyMText::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	HDC   oldhDC   = wglGetCurrentDC();
	HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

	glDrawBuffer(GL_FRONT);

	if(GetNoGenList() == 0)
	{
    if(s_bInListCompile) return;  // skip: list compile in progress
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetColorRGB() != rgbcolor)
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	else
		DefineDisplay();

	glFlush();
	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);
}

void CMyMText::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	// Print: draw each segment as a GDI line via the view transform.
	// m_vecPoints layout: pairs (p0, p1) form one segment.
	if(m_vecPoints.empty()) return;
	const double ox = m_TextStruct.Point0.x;
	const double oy = m_TextStruct.Point0.y;
	CDPoint p0,p1;
	static CLine ln;
	for(size_t k = 0; k + 1 < m_vecPoints.size(); k += 2)
	{
		p0 = m_vecPoints[k];
		p1 = m_vecPoints[k+1];

		p0.x += ox;p0.y += oy;
		p1.x += ox;p1.y += oy;
		ln.Set(GetColorNo(), 0, p0,p1);
		ln.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
	}
}

void CMyMText::DrawMTextPoints(COLORREF rgb)
{
	if(m_vecPoints.empty()) return;
	const double ox = m_TextStruct.Point0.x;
	const double oy = m_TextStruct.Point0.y;
	glColor3ub(GetRValue(rgb), GetGValue(rgb), GetBValue(rgb));
	glBegin(GL_LINES);
/*	for(size_t k = 0; k + 1 < m_vecPoints.size(); k += 2)
	{
		glVertex3d(m_vecPoints[k  ].x + ox, m_vecPoints[k  ].y + oy, 0.0);
		glVertex3d(m_vecPoints[k+1].x + ox, m_vecPoints[k+1].y + oy, 0.0);
	}
*/
	for(size_t k = 0; k + 1 < m_vecPoints.size(); k += 2)
	{
		glVertex3d(m_vecPoints[k  ].x, m_vecPoints[k  ].y, 0.0);
		glVertex3d(m_vecPoints[k+1].x, m_vecPoints[k+1].y, 0.0);
	}
	glEnd();
}

void CMyMText::SetSecondAlignmentPoint(CDPoint pt)
{
	m_TextStruct.TextData.SecondAlignmentPoint.x = pt.x;
	m_TextStruct.TextData.SecondAlignmentPoint.y = pt.y;
	m_TextStruct.TextData.SecondAlignmentPoint.z = pt.z;
}

CDPoint CMyMText::GetSecondAlignmentPoint()
{
	CDPoint pt;
	pt.x = m_TextStruct.TextData.SecondAlignmentPoint.x;
	pt.y = m_TextStruct.TextData.SecondAlignmentPoint.y;
	pt.z = m_TextStruct.TextData.SecondAlignmentPoint.z;
	return pt;
}

void CMyMText::SetOriginTextPoint(CDPoint pt)
{
	m_TextStruct.Point0.x = pt.x;
	m_TextStruct.Point0.y = pt.y;
	m_TextStruct.Point0.z = pt.z;
}


void CMyMText::Move(CDPoint pt)
{
	CDPoint mpt;
	mpt = GetTextPoint();
	mpt = mpt.Move(pt.x,pt.y);
	SetOriginTextPoint(mpt);
	mpt = GetSecondAlignmentPoint().Move(pt.x,pt.y);
	SetSecondAlignmentPoint(mpt);
	if(!m_vecPoints.empty())
	{

		for(size_t k = 0; k < m_vecPoints.size(); k++)
			m_vecPoints[k] = m_vecPoints[k].Move(pt.x,pt.y);
	}
}

void CMyMText::Move(double x,double y,double z)
{
	CDPoint mpt;
	mpt = CDPoint(x,y,z);
	Move(mpt);
}



double CMyMText::FindItem(int snap, VIEW * pView, double gap,
                           CDPoint pt, CDPoint & ptPick,
                           int nMaxGap, CDPoint * ptBase)
{
	if(m_vecPoints.empty()) return -1;

	// Quick bounding rect pre-filter
	if(!RectIn(CDPoint(m_pRect->left,  m_pRect->bottom),
	           CDPoint(m_pRect->right, m_pRect->top), pt))
		return -1;

	const double ox = 0;//m_TextStruct.Point0.x;
	const double oy = 0;//m_TextStruct.Point0.y;

	double bestDist = (double)nMaxGap * gap;
	double foundDist = -1;

	for(size_t k = 0; k + 1 < m_vecPoints.size(); k += 2)
	{
		CDPoint p0(m_vecPoints[k  ].x + ox, m_vecPoints[k  ].y + oy, 0.0);
		CDPoint p1(m_vecPoints[k+1].x + ox, m_vecPoints[k+1].y + oy, 0.0);
/*
		// --- endpoint snap ---
		double d0 = sqrt((pt.x-p0.x)*(pt.x-p0.x) + (pt.y-p0.y)*(pt.y-p0.y));
		double d1 = sqrt((pt.x-p1.x)*(pt.x-p1.x) + (pt.y-p1.y)*(pt.y-p1.y));
		if(d0 < bestDist) { bestDist = d0; ptPick = p0; foundDist = d0; }
		if(d1 < bestDist) { bestDist = d1; ptPick = p1; foundDist = d1; }

		// --- midpoint snap ---
		CDPoint mid((p0.x+p1.x)*0.5, (p0.y+p1.y)*0.5, 0.0);
		double dm = sqrt((pt.x-mid.x)*(pt.x-mid.x) + (pt.y-mid.y)*(pt.y-mid.y));
		if(dm < bestDist) { bestDist = dm; ptPick = mid; foundDist = dm; }
*/
		// --- nearest point on segment ---
		double dx = p1.x - p0.x;
		double dy = p1.y - p0.y;
		double len2 = dx*dx + dy*dy;
		if(len2 > 1e-20)
		{
			double t = ((pt.x-p0.x)*dx + (pt.y-p0.y)*dy) / len2;
			if(t > 0.0 && t < 1.0)
			{
				CDPoint ptnear(p0.x + t*dx, p0.y + t*dy, 0.0);
				double dn = sqrt((pt.x-ptnear.x)*(pt.x-ptnear.x) + (pt.y-ptnear.y)*(pt.y-ptnear.y));
				if(dn < bestDist) 
					{ bestDist = dn; 
						ptPick = ptnear; 
						foundDist = dn; 
						return 1.;
				}
			}
		}
	}

	return foundDist;
}

BOOL CMyMText::dxfSaveLine(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("MTEXT"));
    dxfSaveHeader(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%s\n"), 100, _T("AcDbMText"));
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, m_TextStruct.Point0.x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, m_TextStruct.Point0.y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, (double)m_TextStruct.Point0.z);
    double ht = m_TextStruct.TextData.Height;
    if(ht <= 0.0) ht = 2.5;
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 40, ht);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 41, 0.0);
    _ftprintf(pFile, _T("%d\n%d\n"), 71, 5); // middle-center attachment
    _ftprintf(pFile, _T("%d\n%d\n"), 72, 1); // left-to-right
    // Encode non-ASCII as \U+XXXX so AutoCAD MTEXT parser handles Korean correctly
    _ftprintf(pFile, _T("%d\n"), 1);
    for(LPTSTR p = m_TextStruct.strText; *p; p++)
    {
        unsigned int ch = (unsigned int)(unsigned short)*p;
        if(ch > 127)
            _ftprintf(pFile, _T("\\U+%04X"), ch);
        else
            _fputtc((_TINT)*p, pFile);
    }
    _ftprintf(pFile, _T("\n"));
    _ftprintf(pFile, _T("%d\n%s\n"), 7, _T("Standard"));
    double ang = m_TextStruct.TextData.RotationAngle * PI / 180.0;
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 11, cos(ang));
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 21, sin(ang));
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 31, 0.0);
    return TRUE;
}

BOOL CMyMText::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("MTEXT"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, m_TextStruct.Point0.x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, m_TextStruct.Point0.y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, (double)m_TextStruct.Point0.z);
    double ht = m_TextStruct.TextData.Height;
    if(ht <= 0.0) ht = 2.5;
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 40, ht);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 41, 0.0);
    _ftprintf(pFile, _T("%d\n%d\n"), 71, 5);
    _ftprintf(pFile, _T("%d\n%d\n"), 72, 1);
    _ftprintf(pFile, _T("%d\n"), 1);
    for(LPTSTR p = m_TextStruct.strText; *p; p++)
    {
        unsigned int ch = (unsigned int)(unsigned short)*p;
        if(ch > 127)
            _ftprintf(pFile, _T("\\U+%04X"), ch);
        else
            _fputtc((_TINT)*p, pFile);
    }
    _ftprintf(pFile, _T("\n"));
    _ftprintf(pFile, _T("%d\n%s\n"), 7, _T("Standard"));
    double ang = m_TextStruct.TextData.RotationAngle * PI / 180.0;
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 11, cos(ang));
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 21, sin(ang));
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 31, 0.0);
    return TRUE;
}