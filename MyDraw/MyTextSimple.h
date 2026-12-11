
//////////////////////////////////
// MyCAMText
////////////////////////////////////
#pragma once
#include "polyline.h"
#include "mymtext.h"

#include <vector>

#define RAD(x) ((x) * 3.1415927 / 180)
#define DEG(x) ((x) * PI_DEG)
//////////////////////////////////
// MyCAMText
////////////////////////////////////
class DRAW_EXPORT CMyTextSimple : public CMyText
{
public:
	CMyTextSimple(void);
	CMyTextSimple(int color,int layer);
	virtual ~CMyTextSimple(void);

	virtual void Serialize(CArchive& ar);
public:
	// Centreline (single-line) stroke endpoints in world coordinates,
	// filled by SetText(). Use GetPoints() / GetPointCount() to read.
	std::vector<CDPoint> m_vecPoints;
	const std::vector<CDPoint>& GetPoints() const;
	int GetPointCount() const;
	CDPoint ptDir;
	void Duplicate(CDraw * pDraw);
	CDraw * CreateEle();
	virtual void SetText(HDC hdc,PVIEW pView,LPTSTR txt=NULL);
	void SetMTextData(LPVOID pEntityData);
	void PlotEntity(VIEW * pView, HDC hdc, COLORREF rgbcolor, int ltype=LINETYPE_CONTINUOS, double x=0, double y=0, double xScale=1, double yScale=1, double Rotation=0,double cx=0,double cy=0);

	void Rotate(CDPoint ptCen,double ang);
	void Scale(CDPoint ptbase,double sx,double sy);
	void Move(double x,double y,double z=0);
	void Move(CDPoint pt);

	DECLARE_SERIAL(CMyTextSimple)
};
