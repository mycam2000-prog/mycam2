#include "StdAfx.h"
#include "MyTextSimple.h"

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

// ===========================================================================
// CMyTextSimple
//
// Renders single-line text using the AutoCAD SHX font "gothice.shx"
// (AutoCAD-86 unifont 1.0 format). Every glyph stroke is turned into straight
// CLine segments that are collected through AddTextData(), the same way the
// MyMText outline is built. Curved spans in the SHX shape code (octant arcs,
// fractional arcs and bulge arcs) are flattened into small straight lines.
// ===========================================================================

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
// key = raw EUC-KR/CP949 value (e.g. 0xB0A1 = '가') -> shape byte code in the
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
//       uint16 code    (raw EUC-KR value, e.g. 0xB0A1 = '가'; 0 = empty slot)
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
	if (g_shxLoaded && strFile == s_loadedPath)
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

		if (n == 0)
		{
			// font info glyph: name, then above / below / modes
			ULONG q = p;
			while (q < p + (ULONG)nbytes && buf[q] != 0) q++;
			q++;                             // skip the name terminator
			if (q     < p + (ULONG)nbytes) g_shxAbove = buf[q];
			if (q + 1 < p + (ULONG)nbytes) g_shxBelow = buf[q + 1];
			if (g_shxAbove <= 0) g_shxAbove = 21.0;
		}
		else
		{
			g_shxGlyphs[(unsigned short)code] =
				std::vector<unsigned char>(buf + p, buf + p + nbytes);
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
struct ShxPoint
{
	double x, y;
	ShxPoint(double _x, double _y) : x(_x), y(_y) {}
};
static std::vector<ShxPoint> g_shxPoints;

// Append one straight segment to the entity, keeping the text colour.
// Both endpoints are also recorded as centreline points.
void ShxEmit(CMyTextSimple* self, double x0, double y0, double x1, double y1)
{
	CDraw* pLine = new CLine(self->GetColorNo(), 0, CDPoint(x0, y0), CDPoint(x1, y1));
	self->AddTextData(pLine);

	g_shxPoints.push_back(ShxPoint(x0, y0));
	g_shxPoints.push_back(ShxPoint(x1, y1));
}

// Flatten a circular arc (centre cx,cy radius r, from a0 to a1 radians) into
// small straight lines and leave the pen at the arc end.
void ShxArc(CMyTextSimple* self, ShxState& st, double cx, double cy, double r, double a0, double a1)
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
void ShxBulge(CMyTextSimple* self, ShxState& st, double ddx, double ddy, int bu)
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

void ShxRun(const std::vector<unsigned char>& d, ShxState& st, CMyTextSimple* self, int depth);

// Execute one shape command at index i (advancing i). When exec is false the
// command is parsed but produces no output - used to honour the 0x0E flag,
// which marks the next command as vertical-text only (skipped horizontally).
void ShxOne(const std::vector<unsigned char>& d, size_t& i, ShxState& st, bool exec, CMyTextSimple* self, int depth)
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
void ShxRun(const std::vector<unsigned char>& d, ShxState& st, CMyTextSimple* self, int depth)
{
	size_t i = 0;
	if (!d.empty() && d[0] == 0x00) i = 1;        // skip leading padding byte
	while (i < d.size())
	{
		if (d[i] == 0x00) break;                  // end of shape
		ShxOne(d, i, st, true, self, depth);
	}
}

} // anonymous namespace


IMPLEMENT_SERIAL(CMyTextSimple,CObject,1)

CMyTextSimple::CMyTextSimple(void)
{
	SetShapeType(ENT_TEXTSIMPLE);
	m_TextStruct.TextData.WidthFactor = 1;
	m_pRect->left = DBL_MAX;
	m_pRect->right = -DBL_MAX;
	m_pRect->bottom = DBL_MAX;
	m_pRect->top = -DBL_MAX;


	m_TextStruct.TextData.WidthFactor = 1;
	m_TextStruct.TextData.Justification = TJ_TOPLEFT;
	m_pEnt = new CPolyLine();
	m_uFormat = 0;
}

CMyTextSimple::CMyTextSimple(int color,int layer)
{
	SetShapeType(ENT_TEXTSIMPLE);
	SetColor(color);
	SetLayer(layer);
	m_pRect->left = DBL_MAX;
	m_pRect->right = -DBL_MAX;
	m_pRect->bottom = DBL_MAX;
	m_pRect->top = -DBL_MAX;

	m_pEnt = new CPolyLine();
}

CMyTextSimple::~CMyTextSimple(void)
{
		delete m_pEnt;
		m_pEnt = NULL;
}


void CMyTextSimple::Serialize(CArchive& ar)
{
	int cnt;
	char txt;
	PreSerialize(ar);
	if (ar.IsStoring())
	{	// storing code
		ar << m_TextStruct.Point0.x <<  m_TextStruct.Point0.y << m_TextStruct.Point0.z;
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
		ar << ptDir.x << ptDir.y << ptDir.z;
	}
	else
	{	// loading code
		ar >> m_TextStruct.Point0.x >>  m_TextStruct.Point0.y >> m_TextStruct.Point0.z;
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
		ar >> ptDir.x >> ptDir.y >> ptDir.z;
	}
}

void CMyTextSimple::Rotate(CDPoint ptCen,double ang)
{
}
void CMyTextSimple::Scale(CDPoint ptbase,double sx,double sy)
{
	CDPoint pt;
	pt.x = m_TextStruct.Point0.x;
	pt.y = m_TextStruct.Point0.y;
	pt = pt.Scale(ptbase,sx,sy);
	m_TextStruct.Point0.x = pt.x;
	m_TextStruct.Point0.y = pt.y;
	m_pEnt->Scale(ptbase,sx,sy);
}

void CMyTextSimple::Move(CDPoint pt)
{
	Move(pt.x,pt.y);
}

void CMyTextSimple::Move(double x,double y,double z)
{
	m_TextStruct.Point0.x += x;
	m_TextStruct.Point0.y += y;
	m_TextStruct.TextData.SecondAlignmentPoint.x += x;
	m_TextStruct.TextData.SecondAlignmentPoint.y += y;
	m_pEnt->Move(x,y);
}

void CMyTextSimple::SetText(HDC hdc,PVIEW pView,LPTSTR txt)
{
	if(txt)
		_tcscpy( m_TextStruct.strText , txt );

	LoadShxFont();
	LoadKoreanFont();

	// Reset the centreline point collection for this render pass.
	g_shxPoints.clear();
	m_vecPoints.clear();

	int size = _tcslen(m_TextStruct.strText);

	// Walk each character and collect its strokes as CLine segments (font units).
	// ASCII glyphs come from simplex.shx; Korean glyphs from whgtxt.shx (scaled
	// to the simplex cap height). The pen x position carries over between glyphs.
	ShxState st;
	st.x = 0.0; st.y = 0.0; st.scale = 1.0; st.pen = false;
	for(int j = 0; j < size; j++)
	{
		// Resolve this character to an ASCII simplex code or a Korean EUC-KR code.
		unsigned short code   = 0;   // ASCII glyph code (simplex.shx)
		int            krCode = 0;   // non-zero => Korean EUC-KR value (whgtxt.shx)
#ifdef _UNICODE
		wchar_t wc = m_TextStruct.strText[j];
		if (wc < 0x80)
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
		if (c0 >= 0x81 && j + 1 < size)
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
	m_pEnt->Scale(CDPoint(0,0), sx, sy);

	double mx,my,tx,ty;
	mx = 0;my = 0.625;
	tx = GetTextPoint().x;
	ty = GetTextPoint().y;
	m_lngMax =	m_pEnt->GetLngRect_X();
	switch(m_TextStruct.TextData.Justification)
	{
	case TJ_CENTER:
		m_uFormat |= TA_BOTTOM | TA_CENTER;
//			mx = m_pEnt->GetLngRect_X() / 2;
//			tx = GetSecondAlignmentPoint().x;
//			ty = GetSecondAlignmentPoint().y;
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
	m_pEnt->Move(mx,my);
	m_pEnt->Rotate(CDPoint(0,0),GetAngleRadian());
//	m_pEnt->Move(GetOriginPoint().x,GetOriginPoint().y);
	m_pEnt->Move(tx,ty);
	m_pEnt->SetRectAll();
	SetRect();

	// ------------------------------------------------------------------
	// Transform the raw font-unit centreline points by the same pipeline
	// applied to the stroke geometry above
	// (scale -> justification offset -> rotation -> move to insertion point)
	// and store them in m_vecPoints.
	// ------------------------------------------------------------------
	{
		double ang  = GetAngleRadian();
		double cosA = cos(ang);
		double sinA = sin(ang);

		m_vecPoints.reserve(g_shxPoints.size());
		for(size_t k = 0; k < g_shxPoints.size(); k++)
		{
			double px = g_shxPoints[k].x * sx;   // 1. scale (font units -> world)
			double py = g_shxPoints[k].y * sy;
			px += mx;                            // 2. justification offset
			py += my;
			double rx = px * cosA - py * sinA;   // 3. rotation about origin
			double ry = px * sinA + py * cosA;
			rx += tx;                            // 4. translate to insertion point
			ry += ty;
			m_vecPoints.push_back(CDPoint(rx, ry));
		}
		g_shxPoints.clear();
	}
}

void CMyTextSimple::Duplicate(CDraw * pDraw)
{
	PreDuplicate(pDraw);
	m_TextStruct.Point0 = ((CMyTextSimple*)pDraw)->m_TextStruct.Point0;
	_tcscpy(m_TextStruct.strText, ((CMyTextSimple*)pDraw)->m_TextStruct.strText);
	m_TextStruct.TextData.Height = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.Height;
	m_TextStruct.TextData.RotationAngle = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.RotationAngle;
	m_TextStruct.TextData.WidthFactor = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.WidthFactor;
	m_TextStruct.TextData.Oblique = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.Oblique;
	m_TextStruct.TextData.GenerationFlag = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.GenerationFlag;
	m_TextStruct.TextData.Justification = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.Justification;
	m_TextStruct.TextData.SecondAlignmentPoint = ((CMyTextSimple*)pDraw)->m_TextStruct.TextData.SecondAlignmentPoint;
	m_TextStyle.Objhandle = ((CMyTextSimple*)pDraw)->m_TextStyle.Objhandle;

	m_TextStyle = ((CMyTextSimple*)pDraw)->m_TextStyle;

	SetOriginPoint(CDPoint(m_TextStruct.Point0.x,m_TextStruct.Point0.y,m_TextStruct.Point0.z));
//	m_lngMax = ((CMyTextSimple*)pDraw)->m_lngMax;
// add text data
	CDraw * pText,* pAdd;
	pText = ((CMyTextSimple*)pDraw)->m_pEnt->GetHead();
	while(pText)
	{
		pAdd = pText->CreateEle();
		AddTextData(pAdd);
		pText = pText->m_pNext;
	}
}



CDraw * CMyTextSimple::CreateEle()
{
	CDraw * pDraw;
	pDraw = new CMyTextSimple();
	pDraw->Duplicate(this);
	return pDraw;
}



void CMyTextSimple::PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype, double x, double y, double xScale, double yScale, double Rotation,double cx,double cy)
{
	m_pEnt->PlotEntity(pView,hdc,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
}

// ---------------------------------------------------------------------------
// Centreline stroke endpoints (world coordinates), filled by SetText().
// ---------------------------------------------------------------------------
const std::vector<CDPoint>& CMyTextSimple::GetPoints() const
{
	return m_vecPoints;
}

int CMyTextSimple::GetPointCount() const
{
	return (int)m_vecPoints.size();
}
