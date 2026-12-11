#ifndef __READDXF__
#define __READDXF__
// ReadDxf.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CReadDxf dialog
#include "Draw.h"
#include "DrawLinkArray.h"
#include "DrawLink.h"
#include "drawlinkarray.h"
#define BUFSIZE 2048
#define LWPLINE "LWPOLYLINE"
#include "..\Interface\vc\drawingdef.h"
class DRAW_EXPORT CReadExport
{

public:
	CReadExport();
	~CReadExport();

public:
	void LoadDxf(CString stFileName,CDrawLinkArray * pDocArr);
	void ProcessDxf(CString stFileName,CDrawLinkArray * pDocArr);
	void WriteDxf(CString stFileName,CDrawLinkArray * pArr);
private:
  FILE * infile;
	char linbuf[BUFSIZE];
	int nGroupCode;
	CString curobj,oldobj;
	int m_curcolor;
	double xcoords[10];
	double ycoords[10];
	double zcoords[10];
	double floats[10];
	double angles[10];
	double m_Thick;
	CArray <double,double> m_NoKont;
  int ints[10];

	CStringList m_strList;
	CDraw * m_pDraw;
	BOOL m_bPolyFirst;
	BOOL m_bPolyClose,m_bPolyline;
	int m_layer;
	BOOL m_bUCS;
	BOOL m_bBlocks,m_bBlock;
	CDrawLinkArray * m_pArray,* m_pDocArr;
	CString m_str;
	CString m_strText;
	BOOL m_bSpecialCode;
	HMODULE m_hMod;
protected:
	BOOL OpenFile(CDrawLinkArray * pArr);
  BOOL getline();
  void AddEntities();
	void GetColor(CDrawLinkArray * pArr);
	void AddPolyLine(CDrawLinkArray * pArr);
	int AddLayer(CString str);
	void OriginLayer();
	void Reset();
	void AppendLayer();
	int GetNURBSStyle(){return ints[0];}
	int GetNoKnots(){return ints[2];}
	int GetDegreeSpline(){return ints[1];}
	int GetNoCtrlPoint(){return ints[3];}
	int GetNoFitPoint(){return ints[4];}
	double GetPolyLineWidth();
	void SetPolyLineWidth(double dd){floats[3] = dd;}

	int GetEntitiyAndBlock();
	CString GetKindofEntitiy();

};
#endif