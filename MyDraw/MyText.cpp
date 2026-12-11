#include "StdAfx.h"
#include "MyText.h"

#include "float.h"
#include <wingdi.h>
#include "polyline.h"
#include "line.h"
#include "global_draw.h"

#include <vector>
#include <map>
#include <string>
#include <stdlib.h>
#include <math.h>

namespace {

const double SHX_PI = 3.14159265358979323846;

// 16 standard SHX vector directions: displacement per unit of vector length.
const double kShxDirX[16] = { 1, 1, 1, 0.5, 0, -0.5, -1, -1, -1, -1, -1, -0.5, 0, 0.5, 1, 1 };
const double kShxDirY[16] = { 0, 0.5, 1, 1, 1, 1, 1, 0.5, 0, -0.5, -1, -1, -1, -1, -1, -0.5 };

const int SHX_ARC_STEPS = 8;   // straight segments generated per 90 degrees of arc

// Parsed font: glyph code -> shape byte code, plus font metrics.
std::map<unsigned short, std::vector<unsigned char> > g_shxGlyphs;
double g_shxAbove  = 21.0;      // cap height (ascent), used to scale to text height
double g_shxBelow  = 0.0;       // descender depth
bool   g_shxLoaded = false;
bool   g_shxOK     = false;

// Korean single-stroke font ("Jin-Hangul", whgtxt.shx, AutoCAD BIGFONT layout).
// key = raw EUC-KR/CP949 value (e.g. 0xB0A1 = '??') -> shape byte code in the
// same form ShxRun interprets. Loaded once from <exe>\font\whgtxt.shx.
std::map<int, std::vector<unsigned char> > g_shpKorean;
double g_shpAbove  = 96.0;      // Korean font em height (from SHP header glyph 0)
bool   g_shpLoaded = false;
bool   g_shpOK     = false;

// Folder that contains MyCAM2.exe (trailing backslash).
CString ExeDir()
{
	HMODULE hModule = GetModuleHandle(_T("MYCAM2.EXE"));
	CString strPath;
	GetModuleFileName(hModule, strPath.GetBuffer(MAX_PATH), MAX_PATH);
	strPath.ReleaseBuffer();
	return strPath.Left(strPath.ReverseFind('\\') + 1);
}

// User-selected font path from <exe>\font\textfont.cfg (Settings > Shape tab >
// Font button), stored as a raw TCHAR string. Empty if none / file missing.
CString SelectedFontPath()
{
	CString sel;
	CString strCfg = ExeDir() + _T("font\\textfont.cfg");
	CFile cfg;
	if (cfg.Open(strCfg, CFile::modeRead))
	{
		int chars = (int)(cfg.GetLength() / sizeof(TCHAR));
		if (chars > 0)
		{
			cfg.Read(sel.GetBuffer(chars), chars * sizeof(TCHAR));
			sel.ReleaseBuffer(chars);
			sel.TrimRight();
			if (sel.IsEmpty() || GetFileAttributes(sel) == INVALID_FILE_ATTRIBUTES)
				sel.Empty();
		}
		cfg.Close();
	}
	return sel;
}

// SHX format from the header string: 1=unifont (ASCII line font),
// 2=bigfont (Korean/CJK), 3=shapes, 0=none/unknown.
int ShxTypeOf(const CString& path)
{
	if (path.IsEmpty()) return 0;
	int t = 0;
	CFile f;
	if (f.Open(path, CFile::modeRead))
	{
		char hdr[64];
		UINT n = f.Read(hdr, sizeof(hdr) - 1);
		f.Close();
		hdr[n] = 0;
		if      (strstr(hdr, "unifont")) t = 1;
		else if (strstr(hdr, "bigfont")) t = 2;
		else if (strstr(hdr, "shapes"))  t = 3;
	}
	return t;
}

// ASCII / primary font. The user selection is used only when it is a unifont
// (which is what LoadShxFont parses); a bigfont selection is routed to Korean.
CString ShxFontPath()
{
	CString sel = SelectedFontPath();
	if (ShxTypeOf(sel) == 1)
		return sel;
	return ExeDir() + _T("font\\simplex.shx");
}

// Korean font (bigfont). A bigfont selection overrides the default whgtxt.shx.
CString KoreanFontPath()
{
	CString sel = SelectedFontPath();
	if (ShxTypeOf(sel) == 2)
		return sel;
	return ExeDir() + _T("font\\whgtxt.shx");
}

// Parse the compiled Korean font "whgtxt.shx" once (AutoCAD-86 BIGFONT).
// Layout after the "...bigfont 1.0\r\n" sentinel and 0x1A:
//   uint16 entrysize(=8)   uint16 nchars   uint16 nranges
//   nranges * (uint16 start, uint16 end)          ; lead-byte ranges
//   nchars index entries, each 8 bytes:
//       uint16 code    (raw EUC-KR value, e.g. 0xB0A1 = '??'; 0 = empty slot)
//       uint16 nbytes  (length of the shape definition)
//       uint32 offset  (absolute file offset of the shape bytes)
//   shape data blocks follow the table; those bytes are the same opcode stream
//   ShxRun interprets. Glyph 0 is the font header (name, metrics).
bool LoadKoreanFont()
{
	static CString s_loadedPath;
	CString strFile = KoreanFontPath();
	if (g_shpLoaded && strFile == s_loadedPath)
		return g_shpOK;

	// (re)load when the Korean font path changes (or on first call)
	g_shpKorean.clear();
	g_shpAbove  = 96.0;
	g_shpOK     = false;
	g_shpLoaded = true;
	s_loadedPath = strFile;

	BYTE*  buf = NULL;
	ULONG  len = 0;
	try
	{
		CFile file(strFile, CFile::modeRead);
		len = (ULONG)file.GetLength();
		buf = new BYTE[len];
		file.Read(buf, len);
		file.Close();
	}
	catch (CFileException* e)
	{
		e->Delete();
		if (buf) delete[] buf;
		return false;
	}

	// skip the ASCII sentinel up to 0x1A
	ULONG p = 0;
	while (p < len && buf[p] != 0x1A) p++;
	if (p + 6 >= len) { delete[] buf; return false; }
	p++;                                   // past 0x1A

	int   nchars  = buf[p + 2] | (buf[p + 3] << 8);
	int   nranges = buf[p + 4] | (buf[p + 5] << 8);
	ULONG tbl     = p + 6 + (ULONG)nranges * 4;   // 8-byte index entries start here

	for (int k = 0; k < nchars; k++)
	{
		ULONG e = tbl + (ULONG)k * 8;
		if (e + 8 > len) break;

		int   code = buf[e]     | (buf[e + 1] << 8);
		int   nb   = buf[e + 2] | (buf[e + 3] << 8);
		ULONG off  = (ULONG)buf[e + 4]         | ((ULONG)buf[e + 5] << 8)
		           | ((ULONG)buf[e + 6] << 16)  | ((ULONG)buf[e + 7] << 24);

		if (code == 0 || nb <= 0 || off == 0 || off + (ULONG)nb > len)
			continue;                        // empty slot / header / bad entry

		g_shpKorean[code] = std::vector<unsigned char>(buf + off, buf + off + nb);
	}

	delete[] buf;
	if (g_shpAbove <= 0) g_shpAbove = 96.0;   // Jin-Hangul em height
	g_shpOK = !g_shpKorean.empty();
	return g_shpOK;
}

// Read and parse the unifont SHX once. Layout:
//   "AutoCAD-86 unifont 1.0\r\n" 0x1A
//   uint16 numchars
//   repeat: uint16 code, uint16 nbytes, byte[nbytes] definition
// Glyph 0 is the font header (name\0, above, below, modes).
bool LoadShxFont()
{
	static CString s_loadedPath;
	CString strFile = ShxFontPath();
	if (g_shxLoaded && strFile == s_loadedPath
	    && g_shxGlyphs.find(0xB0) != g_shxGlyphs.end())  // ensure special glyphs loaded
		return g_shxOK;

	// (re)load when the selected font path changes (or on first call)
	g_shxGlyphs.clear();
	g_shxAbove  = 21.0;
	g_shxOK     = false;
	g_shxLoaded = true;
	s_loadedPath = strFile;

	BYTE * buf = NULL;
	ULONG  len = 0;
	try
	{
		CFile file(strFile, CFile::modeRead);
		len = (ULONG)file.GetLength();
		buf = new BYTE[len];
		file.Read(buf, len);
		file.Close();
	}
	catch (CFileException* e)
	{
		e->Delete();
		if (buf) delete [] buf;
		return false;
	}

	ULONG p = 0;
	while (p < len && buf[p] != 0x1A) p++;   // skip the ascii header up to the sentinel
	if (p >= len) { delete [] buf; return false; }
	bool bUnifont = false;
	{ CStringA hdr((char*)buf,(int)p); bUnifont=(hdr.Find("unifont")>=0); }
	p++;                                     // skip 0x1A
	if (p + 2 > len) { delete [] buf; return false; }

	int numchars = buf[p] | (buf[p + 1] << 8);
	p += 2;

	for (int n = 0; n < numchars && p + 4 <= len; n++)
	{
		int code   = buf[p]     | (buf[p + 1] << 8);
		int nbytes = buf[p + 2] | (buf[p + 3] << 8);
		p += 4;
		if (p + (ULONG)nbytes > len) break;
		ULONG ds=p, dl=(ULONG)nbytes;
		if(bUnifont && nbytes>=2 && buf[p]==0x00 && buf[p+1]==0x02){ds+=2;dl-=2;}

		if (n == 0)
		{
			// font info glyph: name, then above / below / modes
			ULONG q = ds;
			while (q < ds+dl && buf[q] != 0) q++;
			q++;
			if (q   < ds+dl) g_shxAbove = buf[q];
			if (q+1 < ds+dl) g_shxBelow = buf[q+1];
			if (g_shxAbove <= 0) g_shxAbove = 21.0;
		}
		else
		{
			g_shxGlyphs[(unsigned short)code] =
				std::vector<unsigned char>(buf+ds, buf+ds+dl);
		}
		p += nbytes;
	}

	delete [] buf;
	g_shxOK = !g_shxGlyphs.empty();
	return g_shxOK;
}

// Pen/interpreter state, all in raw font units.
struct ShxState
{
	double x, y;     // current pen position
	double scale;    // running vector-length scale
	bool   pen;      // pen down (drawing) or up (moving)
	std::vector<double> stkx, stky;   // push/pop position stack
};

inline int ShxSByte(unsigned char b) { return (b > 127) ? (int)b - 256 : (int)b; }

// Centreline (single-line) stroke endpoints collected during one render pass,
// in raw font units. Consumed by SetText and transformed into m_vecPoints.

// Append one straight segment in raw font-unit coords.
// Stored as two consecutive CDPoint entries in m_vecPoints.
// The full transform (scale/justify/rotate/translate) is applied at the
// end of SetText(), so these are temporary raw values.
void ShxEmit(CMyText* self, double x0, double y0, double x1, double y1)
{
	self->m_vecPoints.push_back(CDPoint(x0, y0, 0.0));
	self->m_vecPoints.push_back(CDPoint(x1, y1, 0.0));
}

// Flatten a circular arc (centre cx,cy radius r, from a0 to a1 radians) into
// small straight lines and leave the pen at the arc end.
void ShxArc(CMyText* self, ShxState& st, double cx, double cy, double r, double a0, double a1)
{
	double span  = a1 - a0;
	int    steps = (int)(fabs(span) / (SHX_PI / 2.0) * SHX_ARC_STEPS) + 1;
	if (steps < 1) steps = 1;

	double px = cx + r * cos(a0);
	double py = cy + r * sin(a0);
	for (int k = 1; k <= steps; k++)
	{
		double t  = a0 + span * k / steps;
		double nx = cx + r * cos(t);
		double ny = cy + r * sin(t);
		if (st.pen) ShxEmit(self, px, py, nx, ny);
		px = nx; py = ny;
	}
	st.x = cx + r * cos(a1);
	st.y = cy + r * sin(a1);
}

// Flatten a bulge arc (chord ddx,ddy with signed bulge bu in -127..127).
void ShxBulge(CMyText* self, ShxState& st, double ddx, double ddy, int bu)
{
	double ex = st.x + ddx;
	double ey = st.y + ddy;
	double chord = sqrt(ddx * ddx + ddy * ddy);

	if (bu == 0 || chord < 1e-9)
	{
		if (st.pen) ShxEmit(self, st.x, st.y, ex, ey);
		st.x = ex; st.y = ey;
		return;
	}

	double sag    = (bu / 127.0) * (chord / 2.0);          // signed sagitta
	double mx     = (st.x + ex) / 2.0;
	double my     = (st.y + ey) / 2.0;
	double ux     = -ddy / chord;                          // unit normal, left of chord
	double uy     =  ddx / chord;
	double radius = (chord * chord / 4.0 + sag * sag) / (2.0 * fabs(sag));
	double sign   = (sag > 0) ? 1.0 : -1.0;
	double cenx   = mx + ux * (sag - sign * radius);
	double ceny   = my + uy * (sag - sign * radius);
	double a0     = atan2(st.y - ceny, st.x - cenx);
	double a1     = atan2(ey  - ceny, ex  - cenx);
	if (bu > 0) { if (a1 < a0) a1 += 2.0 * SHX_PI; }
	else        { if (a1 > a0) a1 -= 2.0 * SHX_PI; }

	ShxArc(self, st, cenx, ceny, radius, a0, a1);
	st.x = ex; st.y = ey;                                  // snap to exact endpoint
}

void ShxRun(const std::vector<unsigned char>& d, ShxState& st, CMyText* self, int depth);

// Execute one shape command at index i (advancing i). When exec is false the
// command is parsed but produces no output - used to honour the 0x0E flag,
// which marks the next command as vertical-text only (skipped horizontally).
void ShxOne(const std::vector<unsigned char>& d, size_t& i, ShxState& st, bool exec, CMyText* self, int depth)
{
	if (i >= d.size()) return;
	unsigned char c = d[i++];
	int hi = c >> 4;
	int lo = c & 0x0F;

	if (hi != 0)                                  // single byte vector: length, direction
	{
		double dx = hi * kShxDirX[lo] * st.scale;
		double dy = hi * kShxDirY[lo] * st.scale;
		if (exec)
		{
			if (st.pen) ShxEmit(self, st.x, st.y, st.x + dx, st.y + dy);
			st.x += dx; st.y += dy;
		}
		return;
	}

	switch (c)
	{
	case 0x00:                                    // end of shape (handled by ShxRun)
		return;
	case 0x01:                                    // pen down
		if (exec) st.pen = true;
		return;
	case 0x02:                                    // pen up
		if (exec) st.pen = false;
		return;
	case 0x03:                                    // divide vector scale
	{
		int v = d[i++];
		if (exec && v) st.scale /= v;
		return;
	}
	case 0x04:                                    // multiply vector scale
	{
		int v = d[i++];
		if (exec) st.scale *= v;
		return;
	}
	case 0x05:                                    // push location
		if (exec) { st.stkx.push_back(st.x); st.stky.push_back(st.y); }
		return;
	case 0x06:                                    // pop location
		if (exec && !st.stkx.empty())
		{
			st.x = st.stkx.back(); st.y = st.stky.back();
			st.stkx.pop_back();    st.stky.pop_back();
		}
		return;
	case 0x07:                                    // subshape (unifont: 2 byte code)
	{
		int sub = (d[i] << 8) | d[i + 1];
		i += 2;
		if (exec && depth < 8)
		{
			std::map<unsigned short, std::vector<unsigned char> >::iterator it =
				g_shxGlyphs.find((unsigned short)sub);
			if (it != g_shxGlyphs.end()) ShxRun(it->second, st, self, depth + 1);
		}
		return;
	}
	case 0x08:                                    // signed dx, dy move
	{
		int dx = ShxSByte(d[i]);
		int dy = ShxSByte(d[i + 1]);
		i += 2;
		if (exec)
		{
			double ddx = dx * st.scale, ddy = dy * st.scale;
			if (st.pen) ShxEmit(self, st.x, st.y, st.x + ddx, st.y + ddy);
			st.x += ddx; st.y += ddy;
		}
		return;
	}
	case 0x09:                                    // sequence of dx,dy, ends at 0,0
		for (;;)
		{
			int dx = ShxSByte(d[i]);
			int dy = ShxSByte(d[i + 1]);
			i += 2;
			if (dx == 0 && dy == 0) break;
			if (exec)
			{
				double ddx = dx * st.scale, ddy = dy * st.scale;
				if (st.pen) ShxEmit(self, st.x, st.y, st.x + ddx, st.y + ddy);
				st.x += ddx; st.y += ddy;
			}
		}
		return;
	case 0x0A:                                    // octant arc
	{
		int r = d[i];
		int s = d[i + 1];
		i += 2;
		if (exec)
		{
			double rr  = r * st.scale;
			bool   ccw = (s & 0x80) == 0;
			int    oct = (s & 0x70) >> 4;
			int    cnt = (s & 0x07); if (cnt == 0) cnt = 8;
			double a0  = oct * (SHX_PI / 4.0);
			double a1  = ccw ? a0 + cnt * (SHX_PI / 4.0) : a0 - cnt * (SHX_PI / 4.0);
			double cx  = st.x - rr * cos(a0);
			double cy  = st.y - rr * sin(a0);
			ShxArc(self, st, cx, cy, rr, a0, a1);
		}
		return;
	}
	case 0x0B:                                    // fractional arc
	{
		int so = d[i];
		int eo = d[i + 1];
		int hr = d[i + 2];
		int lr = d[i + 3];
		int s  = d[i + 4];
		i += 5;
		if (exec)
		{
			double rr  = (hr * 256 + lr) * st.scale;
			bool   ccw = (s & 0x80) == 0;
			int    oct = (s & 0x70) >> 4;
			int    cnt = (s & 0x07); if (cnt == 0) cnt = 8;
			double q   = SHX_PI / 4.0;
			double frac = q / 256.0;
			double a0  = oct * q + so * frac;
			double sweep = cnt * q + (eo - so) * frac;
			double a1  = ccw ? a0 + sweep : a0 - sweep;
			double cx  = st.x - rr * cos(a0);
			double cy  = st.y - rr * sin(a0);
			ShxArc(self, st, cx, cy, rr, a0, a1);
		}
		return;
	}
	case 0x0C:                                    // bulge arc
	{
		int dx = ShxSByte(d[i]);
		int dy = ShxSByte(d[i + 1]);
		int bu = ShxSByte(d[i + 2]);
		i += 3;
		if (exec) ShxBulge(self, st, dx * st.scale, dy * st.scale, bu);
		return;
	}
	case 0x0D:                                    // sequence of bulge arcs, ends at 0,0
		for (;;)
		{
			int dx = ShxSByte(d[i]);
			int dy = ShxSByte(d[i + 1]);
			if (dx == 0 && dy == 0) { i += 2; break; }
			int bu = ShxSByte(d[i + 2]);
			i += 3;
			if (exec) ShxBulge(self, st, dx * st.scale, dy * st.scale, bu);
		}
		return;
	case 0x0E:                                    // next command is vertical-text only
		ShxOne(d, i, st, false, self, depth);
		return;
	default:
		return;
	}
}

// Walk a whole glyph definition. Each definition starts with a padding 0x00
// byte and ends with a terminating 0x00.
void ShxRun(const std::vector<unsigned char>& d, ShxState& st, CMyText* self, int depth)
{
	size_t i = 0;
	int size = d.size();
	if (!d.empty() && d[0] == 0x00) i = 1;        // skip leading padding byte
	double startX = st.x, startY = st.y;           // remember start for auto-close
	while (i < d.size())
	{
		if (d[i] == 0x00) break;                  // end of shape
		ShxOne(d, i, st, true, self, depth);
	}
	// If pen is still down at end of glyph, close back to start point.
	if (st.pen && depth == 0)
	{
		ShxEmit(self, st.x, st.y, startX, startY);
		st.x = startX; st.y = startY;
		st.pen = false;
	}
}

} // anonymous namespace



IMPLEMENT_SERIAL(CMyText,CObject,1)

CMyText::CMyText(void)
{
	SetShapeType(ENT_TEXT);
	ZeroMemory(&m_TextStruct,sizeof(ENTTEXT));
	m_TextStruct.TextData.WidthFactor = 1;
/*	m_pRect->left = DBL_MAX;
	m_pRect->right = -DBL_MAX;
	m_pRect->bottom = DBL_MAX;
	m_pRect->top = -DBL_MAX;
*/
	m_TextStruct.TextData.Height = 5;
	m_TextStruct.TextData.RotationAngle = 0;
	m_TextStruct.TextData.WidthFactor = 1;
	m_TextStruct.TextData.Justification = TJ_BOTTOMCENTER;
	m_uFormat = 0;
}

CMyText::CMyText(int color,int layer)
{
	SetShapeType(ENT_TEXT);
	ZeroMemory(&m_TextStruct,sizeof(ENTTEXT));
	SetColor(color);
	SetLayer(layer);
/*	m_pRect->left = DBL_MAX;
	m_pRect->right = -DBL_MAX;
	m_pRect->bottom = DBL_MAX;
	m_pRect->top = -DBL_MAX;
//	m_pFont = NULL;
*/
	m_TextStruct.TextData.Height = 5;
	m_TextStruct.TextData.RotationAngle = 0;
	m_TextStruct.TextData.WidthFactor = 1;
	m_TextStruct.TextData.Justification = TJ_BOTTOMCENTER;
//	m_pFont = NULL;

	m_uFormat = 0;
}

CMyText::~CMyText(void)
{
	m_vecPoints.clear();
}

void CMyText::SetOriginPoint(double x,double y,double z)
{
	m_TextStruct.Point0.x = x;
	m_TextStruct.Point0.y = y;
	m_TextStruct.Point0.z = z;
}

void CMyText::SetOriginPoint(CDPoint pt)
{
	m_TextStruct.Point0.x = pt.x;
	m_TextStruct.Point0.y = pt.y;
	m_TextStruct.Point0.z = pt.z;
}

CDPoint CMyText::GetOriginPoint()
{
	CDPoint pt;
	pt.x = m_TextStruct.Point0.x;
	pt.y = m_TextStruct.Point0.y;
	pt.z = m_TextStruct.Point0.z;
	return pt;
}


void CMyText::Serialize(CArchive& ar)
{
	PreSerialize(ar);
	if (ar.IsStoring())
	{	// storing code
		ar.Write(&m_TextStruct,sizeof(ENTTEXT));
/*		ar << m_TextStruct.Point0.x <<  m_TextStruct.Point0.y << m_TextStruct.Point0.z;
		ar << m_TextStruct.TextData.Height;
		ar << m_TextStruct.TextData.RotationAngle;
		ar << m_TextStruct.TextData.WidthFactor;
		ar << m_TextStruct.TextData.Oblique;
		ar << m_TextStruct.TextData.GenerationFlag;
		ar << m_TextStruct.TextData.Justification;
		ar << m_TextStruct.TextData.SecondAlignmentPoint.x <<  m_TextStruct.TextData.SecondAlignmentPoint.y << m_TextStruct.TextData.SecondAlignmentPoint.z;
		cnt = _tcslen(m_TextStruct.strText);
		ar << cnt;
		for(int i = 0; i <= cnt; i++)
			ar << m_TextStruct.strText[i];
*/		ar << m_lngMax;
	}
	else
	{	// loading code
		ar.Read(&m_TextStruct,sizeof(ENTTEXT));
/*		ar >> m_TextStruct.Point0.x >>  m_TextStruct.Point0.y >> m_TextStruct.Point0.z;
		ar >> m_TextStruct.TextData.Height;
		ar >> m_TextStruct.TextData.RotationAngle;
		ar >> m_TextStruct.TextData.WidthFactor;
		ar >> m_TextStruct.TextData.Oblique;
		ar >> m_TextStruct.TextData.GenerationFlag;
		ar >> m_TextStruct.TextData.Justification;
		ar >> m_TextStruct.TextData.SecondAlignmentPoint.x >>  m_TextStruct.TextData.SecondAlignmentPoint.y>> m_TextStruct.TextData.SecondAlignmentPoint.z;
		ar >> cnt;
		memset(m_TextStruct.strText , 0, (cnt + 1)* sizeof(char) );
		for(int i =0;i<=cnt;i++)
		{
			ar >> txt;
			m_TextStruct.strText[i] = txt;
		}
*/
		SetText(g_hdcDrawView,g_pDrawView,/*(LPTSTR)(LPCTSTR)*/m_TextStruct.strText);
		ar >> m_lngMax;
	}
}

void CMyText::GetRect(REALRECT* pRect)
{
	if(pRect)
		memcpy(pRect, m_pRect, sizeof(REALRECT));
	else
		pRect = m_pRect;
//	return TRUE;
}

CDPoint CMyText::GetPoint(BOOL start)
{
	CDPoint pt;
	pt.x = m_TextStruct.Point0.x;
	pt.y = m_TextStruct.Point0.y;
	pt.z = m_TextStruct.Point0.z;
	return pt;
}

/*-------------------------------------------------------------------*
 |  isTextInViewableArea                                             |
 |  Inputs:                                                          |
 |      PVIEW pView = pointer to the current Drawing View structure  |
 |      RECT *pTextRect = pointer to text boundary rectangle         |
 |  Output:                                                          |
 |      TRUE if text can be shown in viewable area                   |
 *-------------------------------------------------------------------*/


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
UINT CMyText::DecodeText(LPCTSTR TextIn, LPTSTR TextOut)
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

/*-------------------------------------------------------------------*
 |  PlotText                                                         |
 |  Descriptions:                                                    |
 |      Plots a text into given Drawing Context                      |
 |  Inputs:                                                          |
 |      PDRAWING pDrawing = pointer to the current DRAWING structure |
 |      HDC hdc= handle of DC for drawing                            |
 |      PENTITYHEADER pEntityHeader = pointer to entity data header  |
 |      PENTTEXT pText = pointer to text data                        |
 |      double x = x position of insertion point (default = 0)       |
 |      double y = y position of insertion point (default = 0)       |
 |      double xScale = x scale factor (default = 1)                 |
 |      double yScale = y scale factor (default = 1)                 |
 |      double Rotation = rotation angle (default = 0)               |
 |  Output: Nothing                                                  |
 *-------------------------------------------------------------------*/
void CMyText::SetSecondAlignmentPoint(CDPoint pt)
{
	m_TextStruct.TextData.SecondAlignmentPoint.x = pt.x;
	m_TextStruct.TextData.SecondAlignmentPoint.y = pt.y;
	m_TextStruct.TextData.SecondAlignmentPoint.z = pt.z;
}

CDPoint CMyText::GetSecondAlignmentPoint()
{
	CDPoint pt;
	pt.x = m_TextStruct.TextData.SecondAlignmentPoint.x;
	pt.y = m_TextStruct.TextData.SecondAlignmentPoint.y;
	pt.z = m_TextStruct.TextData.SecondAlignmentPoint.z;
	return pt;
}


CDraw * CMyText::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyText();
	pDraw->Duplicate(this);
	return pDraw;
}


void CMyText::ConvertDxf2MyStyle(PENTTEXT pEntityData,PSTYLE pStyle)
{
		m_TextStruct.Point0 = ((PENTTEXT)pEntityData)->Point0;
		//					pDraw->SetOriginPoint(((PENTTEXT)&EntityData)->Point0.x,((PENTTEXT)&EntityData)->Point0.y,((PENTTEXT)&EntityData)->Point0.z);
//		_tcsncpy(m_TextStruct.strText, ((PENTTEXT)pEntityData)->strText,sizeof(((PENTTEXT)pEntityData)->strText));
		_tcscpy(m_TextStruct.strText, ((PENTTEXT)pEntityData)->strText);
		m_TextStruct.TextData.Height = ((PENTTEXT)pEntityData)->TextData.Height;
		m_TextStruct.TextData.RotationAngle = ((PENTTEXT)pEntityData)->TextData.RotationAngle;
		m_TextStruct.TextData.WidthFactor = ((PENTTEXT)pEntityData)->TextData.WidthFactor;
		m_TextStruct.TextData.Oblique = ((PENTTEXT)pEntityData)->TextData.Oblique;
		m_TextStruct.TextData.GenerationFlag = ((PENTTEXT)pEntityData)->TextData.GenerationFlag;
		m_TextStruct.TextData.Justification = ((PENTTEXT)pEntityData)->TextData.Justification;
		m_TextStruct.TextData.SecondAlignmentPoint = ((PENTTEXT)pEntityData)->TextData.SecondAlignmentPoint;
		m_TextStyle.Objhandle = ((PENTTEXT)pEntityData)->TextData.TextStyleObjhandle;
		if(pStyle)
			m_TextStyle = *pStyle;
}

void CMyText::SetRotationAngle(double hg,bool bRad)
{
	if(bRad == true)
		hg *= PI_DEG;
	m_TextStruct.TextData.RotationAngle = hg;
}

void CMyText::SetBlockScale(double mx,double my,double xs,double ys,double zs,double rot)
{
	m_TextStruct.Point0.x += mx;
	m_TextStruct.Point0.y += my;
}

void CMyText::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	m_TextStruct.Point0 = ((CMyText*)pDraw)->m_TextStruct.Point0;
	_tcscpy(m_TextStruct.strText, ((CMyText*)pDraw)->m_TextStruct.strText);
	m_TextStruct.TextData.Height = ((CMyText*)pDraw)->m_TextStruct.TextData.Height;
	m_TextStruct.TextData.RotationAngle = ((CMyText*)pDraw)->m_TextStruct.TextData.RotationAngle;
	m_TextStruct.TextData.WidthFactor = ((CMyText*)pDraw)->m_TextStruct.TextData.WidthFactor;
	m_TextStruct.TextData.Oblique = ((CMyText*)pDraw)->m_TextStruct.TextData.Oblique;
	m_TextStruct.TextData.GenerationFlag = ((CMyText*)pDraw)->m_TextStruct.TextData.GenerationFlag;
	m_TextStruct.TextData.Justification = ((CMyText*)pDraw)->m_TextStruct.TextData.Justification;
	m_TextStruct.TextData.SecondAlignmentPoint = ((CMyText*)pDraw)->m_TextStruct.TextData.SecondAlignmentPoint;
	m_TextStyle.Objhandle = ((CMyText*)pDraw)->m_TextStyle.Objhandle;

	m_TextStyle = ((CMyText*)pDraw)->m_TextStyle;
	SetOriginPoint(CDPoint(m_TextStruct.Point0.x,m_TextStruct.Point0.y,m_TextStruct.Point0.z));
	SetText(g_GetHDC(), g_GetVIEW());
}

void CMyText::SetDXFData(LPVOID pEntityData)
{
	memcpy(&m_TextStruct,((PENTTEXT)pEntityData),sizeof(ENTTEXT));
	return;
		m_TextStruct.Point0 = ((PENTTEXT)pEntityData)->Point0;
		_tcscpy(m_TextStruct.strText,((PENTTEXT)pEntityData)->strText);
		m_TextStruct.TextData.Height = ((PENTTEXT)pEntityData)->TextData.Height;
		m_TextStruct.TextData.RotationAngle = ((PENTTEXT)pEntityData)->TextData.RotationAngle;
		m_TextStruct.TextData.WidthFactor = ((PENTTEXT)pEntityData)->TextData.WidthFactor;
		m_TextStruct.TextData.Oblique = ((PENTTEXT)pEntityData)->TextData.Oblique;
		m_TextStruct.TextData.GenerationFlag = ((PENTTEXT)pEntityData)->TextData.GenerationFlag;
		m_TextStruct.TextData.Justification = ((PENTTEXT)pEntityData)->TextData.Justification;
		m_TextStruct.TextData.SecondAlignmentPoint = ((PENTTEXT)pEntityData)->TextData.SecondAlignmentPoint;
		m_TextStyle.Objhandle = ((PENTTEXT)pEntityData)->TextData.TextStyleObjhandle;
//		SetRect();
}


BOOL CMyText::IsIntersectRect(CDPoint min,CDPoint max,ELEMENT & ele)
{
//	int size = GetTextPLine()->GetSize();
//	return	GetTextPLine()->IsIntersectRect(min,max,ele);
	return FALSE;
}

double CMyText::FindItem(int snap, VIEW * pView, double gap,
                           CDPoint pt, CDPoint & ptPick,
                           int nMaxGap, CDPoint * ptBase)
{
	if(m_vecPoints.empty()) return -1;

	// Quick bounding rect pre-filter
	if(!RectIn(CDPoint(m_pRect->left,  m_pRect->bottom),
	           CDPoint(m_pRect->right, m_pRect->top), pt))
		return -1;

	const double ox = 0;		//m_TextStruct.Point0.x;
	const double oy = 0;    //m_TextStruct.Point0.y;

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

void CMyText::SetMisc(double hg,double ang,double fac)
{
	SetHeight(hg);
	SetRotationAngle(ang);
	SetWidthFactor(fac);
}

REALRECT* CMyText::GetRect()
{
	return m_pRect;
}

void CMyText::SetRect()
{
	if(!m_vecPoints.empty())
	{
		m_pRect->left   = DBL_MAX;
		m_pRect->right  = -DBL_MAX;
		m_pRect->bottom = DBL_MAX;
		m_pRect->top    = -DBL_MAX;
		for(size_t k = 0; k < m_vecPoints.size(); k++)
		{
			if(m_vecPoints[k].x < m_pRect->left)   m_pRect->left   = m_vecPoints[k].x;
			if(m_vecPoints[k].x > m_pRect->right)  m_pRect->right  = m_vecPoints[k].x;
			if(m_vecPoints[k].y < m_pRect->bottom) m_pRect->bottom = m_vecPoints[k].y;
			if(m_vecPoints[k].y > m_pRect->top)    m_pRect->top    = m_vecPoints[k].y;
		}
	}
	else
	{
		m_pRect->left = m_pRect->right  = GetOriginPoint().x;
		m_pRect->bottom = m_pRect->top  = GetOriginPoint().y;
	}
}


LPTSTR CMyText::ConvertSpecialText(LPTSTR str)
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

void CMyText::Scale(CDPoint ptbase,double sx,double sy)
{
	if((sx != 1) || (sy != 1.))
	{
		CDPoint ptS;
		ptS.x = (GetOriginPoint().x - ptbase.x) * fabs(sx) + ptbase.x;
		ptS.y = (GetOriginPoint().y - ptbase.y) * fabs(sy) + ptbase.y;
		SetOriginPoint(ptS);
		ptS.x = (GetSecondAlignmentPoint().x - ptbase.x) * fabs(sx) + ptbase.x;
		ptS.y = (GetSecondAlignmentPoint().y - ptbase.y) * fabs(sy) + ptbase.y;
		SetSecondAlignmentPoint(ptS);
		if(!m_vecPoints.empty())
		{
			for(size_t k = 0; k < m_vecPoints.size(); k++)
				m_vecPoints[k] = m_vecPoints[k].Scale(ptbase,sx,sy);
			SetRect();
		}
		SetHeight(GetHeight()*sx);
	}
	return;
}

void CMyText::Rotate(CDPoint ptCen,double ang)
{
	CDPoint mpt;
	mpt = GetOriginPoint().Rotate(ptCen,ang);
	SetOriginPoint(mpt);
	mpt = GetSecondAlignmentPoint().Rotate(ptCen,ang);
	SetSecondAlignmentPoint(mpt);
	if(ang != 0.)
	{
		if(!m_vecPoints.empty())
		{
			SGLMatrix44  pMat;
			pMat.identity();
			pMat.accumTranslate(ptCen.x,ptCen.y,0);
			pMat.accumRotateZ(ang);
			pMat.accumTranslate(-ptCen.x,-ptCen.y,0);
			for(size_t k = 0; k < m_vecPoints.size(); k++)
				m_vecPoints[k] = pMat.Apply(&m_vecPoints[k]);
			SetRect();
		}
		double a = GetAngle();
		SetAngle(a+(ang*180/PI));
	}
}
void CMyText::Move(CDPoint pt)
{
	CDPoint mpt;
	mpt = GetOriginPoint().Move(pt.x,pt.y);
	SetOriginPoint(mpt);
	mpt = GetSecondAlignmentPoint().Move(pt.x,pt.y);
	SetSecondAlignmentPoint(mpt);
	if(!m_vecPoints.empty())
	{
		for(size_t k = 0; k < m_vecPoints.size(); k++)
			m_vecPoints[k] = m_vecPoints[k].Move(pt.x,pt.y);
	}
}

void CMyText::Move(double x,double y,double z)
{
	CDPoint mpt;
	mpt = CDPoint(x,y,z);
	Move(mpt);
}

CSize CMyText::GetSizeWidth(HDC hdc,CString str)
{
	CSize size;
	GetTextExtentPoint32(hdc, str, str.GetLength(), &size);
	return size;
}

UINT CMyText::GetTextAglin(BOOL bPrint,HDC hdc, short justfication,CPoint ptBase,LPCTSTR szText,UINT szLen,REALRECT &rect)
{
	CSize size;
	UINT uFormat = 0;
	CPoint pt;
	pt.x = (int)ptBase.x;
	pt.y = (int)ptBase.y;
	rect.left = ptBase.x;
	rect.bottom = ptBase.y;
	GetTextExtentPoint32(hdc, szText, szLen, &size);
	switch(justfication)
	{
	case TJ_CENTER:
		uFormat |= TA_BOTTOM | TA_CENTER;
		rect.left = int(pt.x
						+(size.cy*2)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							+(size.cy*2)*cos(GetAngleRadian()));
		break;
	case TJ_RIGHT:
		uFormat |= TA_TOP | TA_LEFT;
		break;
	case TJ_MIDDLE:
		uFormat |= TA_TOP | TA_LEFT;
		rect.left = int(pt.x-(size.cx/2)*cos(GetAngleRadian())
			                  -(size.cy/2)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y+(size.cx/2)*sin(GetAngleRadian())
													-(size.cy/2)*cos(GetAngleRadian()));
		break;
	case TJ_MIDDLELEFT:
		uFormat |= TA_TOP | TA_LEFT;
		rect.left = int(pt.x
						-(size.cy/2)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							-(size.cy/2)*cos(GetAngleRadian()));
		break;
	case TJ_MIDDLECENTER:
		m_uFormat |= TA_TOP | TA_CENTER;
		rect.left = int(pt.x
						-(size.cy/2)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							-(size.cy/2)*cos(GetAngleRadian()));
		break;
	case TJ_MIDDLERIGHT:
		uFormat |= TA_TOP | TA_RIGHT;
		rect.left = int(pt.x
						-(size.cy/2)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							-(size.cy/2)*cos(GetAngleRadian()));
		break;
	case TJ_TOPLEFT:
		uFormat |= TA_TOP | TA_LEFT;
		rect.left = int(pt.x
						-(size.cy*0.17)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							-(size.cy*0.17)*cos(GetAngleRadian()));
		break;
	case TJ_TOPCENTER:
		uFormat |= TA_TOP | TA_CENTER;
		rect.left = int(pt.x
						-(size.cy*0.17)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							-(size.cy*0.17)*cos(GetAngleRadian()));
		break;
	case TJ_TOPRIGHT:
		uFormat |= TA_TOP | TA_RIGHT;
		rect.left = int(pt.x
						-(size.cy*0.17)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y
							-(size.cy*0.17)*cos(GetAngleRadian()));
		break;
	case TJ_BOTTOMLEFT:
	{
		uFormat |= TA_BOTTOM | TA_LEFT;
		if(bPrint)
		{
			rect.left = int(pt.x-(size.cy*0.55)*sin(GetAngleRadian()));
			rect.bottom = int(pt.y-(size.cy*0.17)*cos(GetAngleRadian()));
		}
		else
		{
			rect.left = int(pt.x);
			rect.bottom = int(pt.y);
		}
	}break;
	case TJ_BOTTOMCENTER:
	{
		uFormat |= TA_BOTTOM | TA_CENTER;
		if(bPrint)
		{
			rect.left = (size.cy*0.5)*sin(GetAngleRadian());
			rect.left += pt.x;
			rect.bottom = (size.cy*0.5)*cos(GetAngleRadian());
			rect.bottom = pt.y - rect.bottom;
		}
		else
		{
			rect.left = (size.cy*0.5)*sin(GetAngleRadian());
			rect.left += pt.x;
			rect.bottom = pt.y;
//			rect.bottom = (size.cy*0.5)*cos(GetAngleRadian());
//			rect.bottom += pt.y;
		}
	}break;
	case TJ_BOTTOMRIGHT:
	{
		uFormat |= TA_BOTTOM | TA_RIGHT;
		rect.left = int(pt.x-(size.cy*0.55)*sin(GetAngleRadian()));
		rect.bottom = int(pt.y+(size.cy*0.55)*cos(GetAngleRadian()));
	}break;
	default:
	{
		uFormat |= TA_BOTTOM | TA_LEFT;
		if(bPrint)
		{
			rect.left = int(pt.x-(size.cy*0.55)*sin(GetAngleRadian()));
			rect.bottom = int(pt.y-(size.cy*0.17)*cos(GetAngleRadian()));
		}
		else
		{
			rect.left = int(pt.x+(size.cy*0.2)*sin(GetAngleRadian()));
			rect.bottom = int(pt.y+(size.cy*0.2)*cos(GetAngleRadian()));
		}
	}break;
	}
	rect.right = rect.left;
	rect.top = rect.bottom;
	return uFormat;
}

void CMyText::OnPrint(HDC hdc,CDC* pDC, CPrintInfo* pInfo,VIEW * pView,CDPoint ptBase,REALRECT rect,COLORREF color,int ltype,int penwidth, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	if(m_vecPoints.empty()) return;
	const double ox = m_TextStruct.Point0.x;
	const double oy = m_TextStruct.Point0.y;
	CDPoint p0,p1;
	static CLine ln;
	for(size_t k = 0; k+1 < m_vecPoints.size(); k += 2)
	{
		p0 = m_vecPoints[k];
		p1 = m_vecPoints[k+1];
    ln.Set(GetColorNo(), 0, p0, p1);
    ln.OnPrint(hdc,pDC,pInfo,pView,ptBase,rect,color,ltype,penwidth);
	}
}

void CMyText::glPlotEntity(HDC hdc, HGLRC hRC,VIEW * pView, COLORREF rgbcolor, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
  HDC oldhDC = wglGetCurrentDC();
  HGLRC oldhglRC = wglGetCurrentContext();
	wglMakeCurrent(hdc, hRC);

  glDrawBuffer(GL_FRONT);

	if((GetNoGenList() == 0) || (m_bDirty == true))
	{
    if(s_bInListCompile) return;  // ?????? ?? -> ????? ???? ????
		Display(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else if(GetColorRGB() != rgbcolor)
	{
		DisplaySub(pView,rgbcolor,GetLineType(),x,y,xScale,yScale,Rotation,cx,cy);
	}
	else
		DefineDisplay();

	glFlush();

	glDrawBuffer(GL_BACK);

	wglMakeCurrent(oldhDC, oldhglRC);

}

int UnicodeToUtf8(TCHAR* pUnicode, char** pUtf8)
{
 int len = ::WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)pUnicode, -1, NULL, 0, NULL, NULL); 
 *pUtf8 = new char[len];
 ::WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)pUnicode, -1, *pUtf8, len, NULL, NULL);

 return len;
}

BOOL CMyText::dxfSaveLine(FILE* pFile,LPTSTR pLType)
{
	_ftprintf( pFile, _T("%d\n%s\n"), 0, _T("TEXT"));
	dxfSaveHeader(pFile,pLType);
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbText"));
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 10, GetPoint().x);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 20, GetPoint().y);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 30, GetPoint().z);
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 40, GetHeight());
	_ftprintf( pFile, _T("%d\n%0.16f\n"), 50, GetAngle());
	_ftprintf( pFile, _T("%d\n%s\n"), 1, GetText());
	_ftprintf( pFile, _T("%d\n%s\n"), 100, _T("AcDbText"));
	//UTF8??????
/*
CString str;
	str = GetText();
	char *pUtf8 = NULL;
	int nLen = UnicodeToUtf8(str.GetBuffer(), &pUtf8);

	delete pUtf8;
*/
	return TRUE;
}

void CMyText::Display(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
//	   GLfloat white[3] = { 1.0, 1.0, 1.0 };
//    glColor3fv(white);
			if(GetNoGenList() == 0)
			{
		    if(s_bInListCompile) return;  // ?????? ?? -> ????? ???? ????
				SetNoGenList(glGenLists(2));
				m_bDirty = true;
			}

			if(m_bDirty == true)
			{
				BeginList(GetNoGenList(),GL_COMPILE);
					glDisable(GL_LINE_STIPPLE);   // text is always solid
					DrawStrokes(rgbcolor);
				EndList();

				BeginList(GetNoGenList()+1,GL_COMPILE);
					glDisable(GL_LINE_STIPPLE);   // text is always solid
					DrawStrokes(CadColor[g_Color_Select()]);
				EndList();
				m_bDirty = false;
			}
			glCallList(GetNoGenList());
#ifdef _DEBUG
  glPointSize(2);
	glBegin(GL_POINTS);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(GetOriginPoint().x,GetOriginPoint().y,GetOriginPoint().z);
	glEnd();

#endif
}

void CMyText::DrawStrokes(COLORREF rgb)
{
	if(m_vecPoints.empty()) return;

	CDPoint pt1,pt2;
//	ConvertMatrix(pt1,pt1.x,pt1.y,pt1.z);
//	ConvertMatrix(pt2,pt2.x,pt2.y,pt2.z);
	glBegin(GL_LINES);
	glColor3ub(GetRValue(rgb), GetGValue(rgb), GetBValue(rgb));
	glSetLineType(LINETYPE_CONTINUOS,g_GetVIEW()->ZoomLevel);
	for(size_t k = 0; k + 1 < m_vecPoints.size(); k += 2)
	{
		ConvertMatrix(m_vecPoints[k  ],pt1.x,pt1.y,pt1.z);
		ConvertMatrix(m_vecPoints[k+1],pt2.x,pt2.y,pt2.z);
		glVertex3d(pt1.x, pt1.y, 0.0);
		glVertex3d(pt2.x, pt2.y, 0.0);
//		glVertex3d(m_vecPoints[k  ].x, m_vecPoints[k  ].y, 0.0);
//		glVertex3d(m_vecPoints[k+1].x, m_vecPoints[k+1].y, 0.0);
	}
	glEnd();
}

void CMyText::DisplaySub(VIEW * pView, COLORREF rgbcolor,int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	DrawStrokes(rgbcolor);
#ifdef _DEBUG
	CDPoint ptm;
	ConvertMatrix(GetOriginPoint(),ptm.x,ptm.y,ptm.z);
  glPointSize(2);
	glBegin(GL_POINTS);		//LINE_STRIP So that it will be common for Open and Closed Curves
		glVertex3d(ptm.x,ptm.y,ptm.z);
	glEnd();
#endif
}


void CMyText::getBitmap(BITMAP *bmp, LONG width, LONG height)
{
    FillMemory(bmp, sizeof(*bmp), 0);
    bmp->bmWidth = width;
    bmp->bmHeight = height;
    bmp->bmWidthBytes = ((width + 7) / 8 + 1) & (~1);
    bmp->bmPlanes = 1;
    bmp->bmBitsPixel = 1;
    bmp->bmBits = GlobalAlloc(GMEM_FIXED, bmp->bmWidthBytes*height);
}


char * CMyText::getGLmonoBits(HDC hDC, HBITMAP hBmp, int* size)
{
    BITMAP bi;
    char   *bits;
    struct {
        BITMAPINFOHEADER bih;
        RGBQUAD col[2];
    }bic;
    BITMAPINFO *binf = (BITMAPINFO *)&bic;

    GetObject(hBmp, sizeof(bi), &bi);
    *size = bi.bmHeight*(((bi.bmWidth + 31) & (~31)) / 8);
    bits = (char *)GlobalAlloc(GPTR, *size);

    binf->bmiHeader.biSize = sizeof(binf->bmiHeader);
    binf->bmiHeader.biWidth = bi.bmWidth;
    binf->bmiHeader.biHeight = bi.bmHeight;
    binf->bmiHeader.biPlanes = 1;
    binf->bmiHeader.biBitCount = 1;
    binf->bmiHeader.biCompression = BI_RGB;
    binf->bmiHeader.biSizeImage = *size;
    binf->bmiHeader.biXPelsPerMeter = 1;
    binf->bmiHeader.biYPelsPerMeter = 1;
    binf->bmiHeader.biClrUsed = 0;
    binf->bmiHeader.biClrImportant = 0;

    GetDIBits(hDC, hBmp, 0, bi.bmHeight, bits, binf, DIB_RGB_COLORS);

    return bits;
}


char * CMyText::createStringBitmapFont(HDC hDC, HFONT hFont, TCHAR *str, PSIZEL size)
{
    BITMAP  bmp;
    HBITMAP hbmp;
    char    *pbm=NULL;
    int     len = _tcslen(str);
    HFONT   hFontOld = (HFONT)SelectObject(hDC, hFont);

    GetTextExtentPoint32(hDC, str, len, size);
    getBitmap(&bmp, size->cx, size->cy);
    hbmp = CreateBitmapIndirect(&bmp);
    GlobalFree(bmp.bmBits);
    if(hbmp){
        HDC hMemDC = CreateCompatibleDC(hDC);
        if(hMemDC){
            HBITMAP hPrevBmp = (HBITMAP)SelectObject(hMemDC, hbmp);
            HFONT   hPrevFont;
            int     size0;
            BITMAP  bi;

            SetBkColor(hMemDC, RGB(0,0,0));
            SetTextColor(hMemDC, RGB(255,255,255));
            SetBkMode(hMemDC, OPAQUE);
            hPrevFont = (HFONT)SelectObject(hMemDC, hFont);
            TextOut(hMemDC, 0, 0, str, len);

            GetObject(hbmp, sizeof(bi), &bi);
            pbm = getGLmonoBits(hMemDC, hbmp, &size0);
            size->cx = ((bi.bmWidth+31)&(~31));
            size->cy = bi.bmHeight;

            SelectObject(hMemDC, hPrevFont);
           SelectObject(hMemDC, hPrevBmp);
            DeleteDC(hMemDC);
        }
        else{
            DeleteObject(hbmp);
        }
    }
    SelectObject(hDC, hFontOld);
    return pbm;
}

void CMyText::makeStringFont(TCHAR *str,float ht,GLuint &noList)
{
    SIZE    size;
    LOGFONT lf;
    HFONT   hFont;
    char    *lpBitmap;
    HDC     hDC = GetDC(GetFocus());

    FillMemory(&lf, sizeof(lf), 0);
    lf.lfHeight = (LONG)(ht * GetDeviceCaps(hDC, LOGPIXELSY) / 72);
    lf.lfCharSet = HANGUL_CHARSET;
    lf.lfWeight = FW_BOLD;
    lf.lfOutPrecision = OUT_STROKE_PRECIS;
    lf.lfClipPrecision = CLIP_CHARACTER_PRECIS;
    _tcscpy(lf.lfFaceName, _T("????"));
    hFont = CreateFontIndirect(&lf);

    lpBitmap = createStringBitmapFont(hDC, hFont, str, &size);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		noList = glGenLists(1);
		glColor3ub(255, 255, 255);
    BeginList(noList, GL_COMPILE);
    glBitmap(size.cx, size.cy, 0, 0, 0.0, 0.0, (GLubyte*)lpBitmap);
    EndList();

    GlobalFree(lpBitmap);
}


CString CMyText::Delete_Zero(CString str)
{
	int lng = str.GetLength();
	for(int i =0; i < lng; i++)
	{
		TCHAR ch = str.GetAt(lng-1);
		if(ch == '0')
		{
			str=str.Left(--lng);
		}
		else if(ch == '.')
			break;
	}
		return str;
//	str.ReverseFind
}

const std::vector<CDPoint>& CMyText::GetPoints() const
{
	return m_vecPoints;
}

int CMyText::GetPointCount() const
{
	return (int)m_vecPoints.size();
}

void CMyText::SetText(LPCTSTR txt)
{
	if(txt)
		_tcscpy( m_TextStruct.strText , txt );
}

void CMyText::SetText(HDC hdc,PVIEW pView,LPCTSTR txt)
{
	if(txt)
		_tcscpy( m_TextStruct.strText , txt );

	LoadShxFont();
	LoadKoreanFont();

	// Reset the centreline point collection for this render pass.
	m_vecPoints.clear();

	int size = _tcslen(m_TextStruct.strText);

	// Walk each character and collect its strokes as CLine segments (font units).
	// ASCII glyphs come from simplex.shx; Korean glyphs from whgtxt.shx (scaled
	// to the simplex cap height). The pen x position carries over between glyphs.
	ShxState st;
	st.x = 0.0; st.y = 0.0; st.scale = 1.0; st.pen = false;
	for(int j = 0; j < size; j++)
	{
		// Handle %% escape sequences inline
		if(j + 2 < size
		   && m_TextStruct.strText[j]   == _T('%')
		   && m_TextStruct.strText[j+1] == _T('%'))
		{
			TCHAR esc = m_TextStruct.strText[j+2];
			unsigned short esc_code = 0;
			if     (esc==_T('d')||esc==_T('D')) esc_code = 0xB0;
			else if(esc==_T('p')||esc==_T('P')) esc_code = 0xB1;
			else if(esc==_T('c')||esc==_T('C')) esc_code = 0xD8;
			if(esc_code != 0)
			{
				std::map<unsigned short,std::vector<unsigned char> >::iterator eit
					= g_shxGlyphs.find(esc_code);
				if(eit != g_shxGlyphs.end())
					ShxRun(eit->second, st, this, 0);
				j += 2;
				continue;
			}
		}

		// Resolve this character to an ASCII simplex code or a Korean EUC-KR code.
		unsigned short code   = 0;   // ASCII glyph code (simplex.shx)
		int            krCode = 0;   // non-zero => Korean EUC-KR value (whgtxt.shx)
#ifdef _UNICODE
		wchar_t wc = m_TextStruct.strText[j];
		if      (wc==0x0001||wc==0x00B0) { code=0xB0; } // degree
		else if (wc==0x0002||wc==0x00B1) { code=0xB1; } // plusminus
		else if (wc==0x0003||wc==0x00D8||wc==0x2205) { code=0xD8; } // diameter
		else if (wc < 0x80)
			code = (unsigned short)wc;
		else
		{
			char mb[4] = {0};
			int nb = WideCharToMultiByte(949, 0, &wc, 1, mb, sizeof(mb), NULL, NULL);
			if (nb == 2)      krCode = ((unsigned char)mb[0] << 8) | (unsigned char)mb[1];
			else if (nb == 1) code   = (unsigned char)mb[0];
		}
#else
		unsigned char c0 = (unsigned char)m_TextStruct.strText[j];
		if (c0 == 0x01) { code = 0xB0; }        // degree marker
		else if (c0 == 0x02) { code = 0xB1; }   // plusminus marker
		else if (c0 == 0x03) { code = 0xD8; }   // diameter marker
		else if (c0 >= 0x81 && j + 1 < size)
		{
			unsigned char c1 = (unsigned char)m_TextStruct.strText[++j];
			krCode = ((int)c0 << 8) | (int)c1;   // EUC-KR lead+trail
		}
		else
			code = c0;
#endif

		double penX = st.x;
		st.y = 0.0; st.scale = 1.0; st.pen = false;
		st.stkx.clear(); st.stky.clear();

		if (krCode != 0)
		{
			// Korean single-stroke glyph, scaled so its em maps to simplex cap height.
			std::map<int, std::vector<unsigned char> >::iterator kit = g_shpKorean.find(krCode);
			if (kit != g_shpKorean.end())
			{
				double em  = (g_shpAbove > 0) ? g_shpAbove : 96.0;
				double ksc = g_shxAbove / em;
				st.scale = ksc;
				ShxRun(kit->second, st, this, 0);
				st.scale = 1.0;
				st.x = penX + em * ksc;          // fixed full-width advance
			}
			else
				st.x = penX + g_shxAbove;        // unknown Korean glyph: em blank
			st.y = 0.0;
		}
		else
		{
			std::map<unsigned short, std::vector<unsigned char> >::iterator it = g_shxGlyphs.find(code);
			if(it != g_shxGlyphs.end())
				ShxRun(it->second, st, this, 0);
			else
				st.x = penX + g_shxAbove * 0.6;   // unknown glyph: blank advance
		}
	}

	// Scale the font-unit strokes to the requested text height. The cap height
	// of the font maps to GetHeight(); width factor stretches x only.
	double cap = g_shxAbove; if(cap <= 0) cap = 21.0;
	double sy = GetHeight() / cap;
	double sx = sy * GetWidthFactor();

	double mx,my,tx,ty;
	mx = 0;my = 0.625;
	tx = GetTextPoint().x;
	ty = GetTextPoint().y;
	double xMax = 0.0;
	for(size_t k = 0; k < m_vecPoints.size(); k++)
			if(m_vecPoints[k].x > xMax) xMax = m_vecPoints[k].x;
	m_lngMax = xMax * sx;   // font-unit -> world ???? ???

	switch(m_TextStruct.TextData.Justification)
	{
	case TJ_CENTER:
		m_uFormat |= TA_BOTTOM | TA_CENTER;
		mx = -m_lngMax / 2;
		tx = GetSecondAlignmentPoint().x;
		ty = GetSecondAlignmentPoint().y;
		break;
	case TJ_RIGHT:
		m_uFormat |= TA_TOP | TJ_RIGHT;
		mx = -m_lngMax;
		break;
	case TJ_MIDDLE:

		break;
	case TJ_BOTTOMLEFT:
		m_uFormat |= TA_BOTTOM | TA_LEFT;
		break;
	case TJ_BOTTOMCENTER:
		m_uFormat |= TA_BOTTOM | TA_CENTER;
		mx = -m_lngMax / 2;
		break;
	case TJ_BOTTOMRIGHT:
		m_uFormat |= TA_BOTTOM | TA_RIGHT;
		mx = -m_lngMax;
		break;
	case TJ_MIDDLELEFT:
		m_uFormat |= TA_TOP | TA_LEFT;
		my = -GetHeight()/2;
		break;
	case TJ_MIDDLECENTER:
		m_uFormat |= TA_TOP | TA_CENTER;
		mx = -m_lngMax/2;
		my = -GetHeight()/2;
		break;
	case TJ_MIDDLERIGHT:
		m_uFormat |= TA_TOP | TA_RIGHT;
		mx = -m_lngMax;
		my = -GetHeight()/2;
		break;
	case TJ_TOPLEFT:
		m_uFormat |= TA_TOP | TA_LEFT;
		my = -GetHeight();
		break;
	case TJ_TOPCENTER:
		m_uFormat |= TA_TOP | TA_CENTER;
		mx = -m_lngMax / 2;
		my = -GetHeight();
		break;
	case TJ_TOPRIGHT:
		m_uFormat |= TA_TOP | TA_RIGHT;
		mx = -m_lngMax;
		my = -GetHeight();
		break;
	default:
		m_uFormat |= TA_BOTTOM | TA_LEFT;
	}

	// ------------------------------------------------------------------
	// Apply transform pipeline to raw font-unit coords stored in m_vecPoints
	// by ShxEmit: scale -> justify -> rotate -> translate.
	{
		double ang  = GetAngleRadian();
		double cosA = cos(ang);
		double sinA = sin(ang);
		for(size_t k = 0; k < m_vecPoints.size(); k++)
		{
			double px = m_vecPoints[k].x * sx + mx;  // scale + justify
			double py = m_vecPoints[k].y * sy + my;
			m_vecPoints[k].x = px * cosA - py * sinA + tx;  // rotate + translate
			m_vecPoints[k].y = px * sinA + py * cosA + ty;
		}
	}
	SetRect();
}

BOOL CMyText::dxfSaveLineAC1014(FILE* pFile, LPTSTR pLType)
{
    _ftprintf(pFile, _T("%d\n%s\n"), 0, _T("TEXT"));
    dxfSaveHeaderAC1014(pFile, pLType);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 10, GetPoint().x);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 20, GetPoint().y);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 30, GetPoint().z);
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 40, GetHeight());
    _ftprintf(pFile, _T("%d\n%0.16f\n"), 50, GetAngle());
    _ftprintf(pFile, _T("%d\n%s\n"), 1, GetText());
    return TRUE;
}