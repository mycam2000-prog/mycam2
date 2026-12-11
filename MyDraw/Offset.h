// Offset.h: interface for the COffset class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OFFSET_H__6155DCA5_509F_11D8_8F3C_0048546AEF49__INCLUDED_)
#define AFX_OFFSET_H__6155DCA5_509F_11D8_8F3C_0048546AEF49__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stdafx.h"
#include "Tree.h"
#include <math.h>

#define ZERO_OFF	1e-7
#define ZERO_JOIN	1e-4
#define ZERO_REMOVE	1e-3


class COffsetPt
{
public:
	COffsetPt() {x=0; y=0;};
	COffsetPt(double x0, double y0) {x=x0; y=y0;};
	
public:
	double x;
	double y;

public:
	double Len(COffsetPt pt){COffsetPt v; v.x = x - pt.x;v.y = y-pt.y;return sqrt(v.x*v.x+v.y*v.y);};
	double Angle(COffsetPt pt);
	COffsetPt GetStartPoint();
	COffsetPt& operator=(COffsetPt& v) {x=v.x;y=v.y;return *this;};
	friend COffsetPt operator+(COffsetPt& v1, COffsetPt& v2) {COffsetPt v;v.x=v1.x+v2.x;v.y=v1.y+v2.y; return v;};
	friend COffsetPt operator-(COffsetPt& v1, COffsetPt& v2) {COffsetPt v;v.x=v1.x-v2.x;v.y=v1.y-v2.y; return v;};
	friend COffsetPt operator-(COffsetPt& v1) {COffsetPt v;v.x=-v1.x;v.y=-v1.y; return v;};
	friend COffsetPt operator*(COffsetPt& v1, double s) {COffsetPt v;v.x=v1.x*s;v.y=v1.y*s; return v;};
	friend COffsetPt operator*(double s, COffsetPt& v1) {return v1*s;};
	friend BOOL operator==(COffsetPt& v1, COffsetPt& v2) {return (fabs(v1.x-v2.x)<ZERO_OFF && fabs(v1.y-v2.y)<ZERO_OFF);};
	friend BOOL operator!=(COffsetPt& v1, COffsetPt& v2) {return !(fabs(v1.x-v2.x)<ZERO_OFF && fabs(v1.y-v2.y)<ZERO_OFF);};
};

class COffsetSection
{
public:
	COffsetSection() {};
	COffsetSection(int t) {type=t; base = FALSE;}
	COffsetSection(COffsetPt s);
	COffsetSection(COffsetPt s, COffsetPt e);
	COffsetSection(double x1, double y1,double x2,double y2); 
	COffsetSection(COffsetPt c, double r, COffsetPt s, COffsetPt e, BOOL d=TRUE);
	COffsetSection(COffsetPt c, double r, double s, double e, BOOL d=TRUE);
	COffsetPt GetStartPoint();
//	COffsetSection(double x1, double y1,double x2,double y2);
//	COffsetSection(COffsetPt c, double r, COffsetPt s, COffsetPt e, BOOL d=TRUE);

public:
	int type; // 0:point 1:Line, 2:Arc
	COffsetPt	start;
	COffsetPt	end;
	COffsetPt	center;
	double	radius;
	BOOL	dir; // true = ccw false = cw  FALSE면 시계방향 ARC
	int	chain; //1 시작점 2 끝점
	BOOL base; //1 시작점 2 끝점
	int offdir;
	double offsetlength;

public:
	double Len() {COffsetPt v=end-start; return sqrt(v.x*v.x+v.y*v.y);};
	double Length();
	double LengthBetween(COffsetPt v1);
	double FromStartLength(COffsetPt pt);
	double BetweenAng(double a1, double a2);
	double Angle(double x1,double y1,double x2,double y2);
	double GetAngle(double x1,double y1,double x2,double y2);
	BOOL	IsPtOnLine(COffsetPt& v);
	BOOL IsPtInLine(COffsetPt& v);
	BOOL IsPtOnArc(COffsetPt& v);
	COffsetPt GetNearPoint(COffsetPt pt);
	void Reverse();
	void SetOffsetLength(double lng){offsetlength = lng;}
	double GetOffsetLength(){return offsetlength;}
	void SetOffsetDir(int lng){offdir = lng;}
	int GetOffsetDir(){return offdir;}
public:
	virtual COffsetSection& operator=(COffsetSection& v) 
	{
		center=v.center; 
		radius=v.radius; 
		start = v.start; 
		end = v.end;	
		dir=v.dir; 
		type=v.type; 
		base = v.base; 
		offdir = v.offdir;
		offsetlength = v.offsetlength;
		return *this;
	};
};

class COffsetPolygon : public CArray<COffsetSection,COffsetSection&>
{
public:
	COffsetPolygon() {m_nIsland = m_nParent = 0; m_noSqc = -1;m_noStart = 0;}
	int m_nIsland,m_nParent,m_noSqc,m_noStart;

public:
	BOOL IsPolygon_In(COffsetPt pt);
	double GetLengthAt(int cnt);
	double GetLength();
	void GetReverseExtraction(COffsetPolygon & apg,int cnt);
	void GetExtraction(COffsetPolygon & apg,int cnt);
	int COffsetPolygon::SearchNearPoint(COffsetPolygon& npg,int no,COffsetPolygon& apg);
	int SearchNextMovementPosition(COffsetPolygon& npg,int no_st,int no,COffsetPolygon& apg,COffsetPt & pts);
	int SearchNearPoint(COffsetPt pt);
	COffsetSection GetLast() {return GetAt(GetSize()-1);};
	COffsetPt GetStartpoint() {return GetAt(0).start;}
	void LineEquation(COffsetSection& l1, double& a, double& b, double& c);
	BOOL GetLineCircleIntersection(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2);
	BOOL IsLineArcIntersection(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2);
	BOOL IsValidLineArcIntersection(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2);
	BOOL IsIntLineArc(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2);
	BOOL IsLineArcInt(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2);
	BOOL IsLineCircleInt(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2);
	BOOL IsCircleCircleInt(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2);
	BOOL JointLineLine(COffsetSection s1, COffsetSection s2, COffsetPt& v, COffsetPt& v1, COffsetPt& v2);
	BOOL JointLineArc(COffsetSection s1, COffsetSection s2, COffsetPt& v,BOOL bRevers = FALSE);
	BOOL JointLineCircle(COffsetSection s1, COffsetSection s2, COffsetPt& v);
	BOOL JointArcArc(COffsetSection s1, COffsetSection s2, COffsetPt& v);
	BOOL JointArcCircle(COffsetSection s1, COffsetSection s2, COffsetPt& v);
	BOOL IsVertexOnLinesection(COffsetSection& l1, double a, double b, double c, COffsetPt& p);
	double LenPointPoint(COffsetPt& p1, COffsetPt& p2);
	BOOL IsValidPointToLinesection(COffsetSection& l1, COffsetPt& p, double offsetlen);
	BOOL IsValidPointToArcsection(COffsetSection& l1, COffsetPt& p, double offsetlen);
	BOOL IsValidLinesectionToLinesection(COffsetSection& i1, COffsetSection& i2, double offsetlen);
	BOOL IsValidLinesectionToArcsection(COffsetSection& i1, COffsetSection& i2, double offsetlen);
	BOOL IsValidArcsectionToArcsection(COffsetSection& i1, COffsetSection& i2, double offsetlen);
	BOOL IsValidArcPoints(COffsetSection& i1, COffsetSection& i2, double offsetlen);
	int IsIntersection(COffsetSection& i1,COffsetPt & v1,COffsetPt & v2,int cnt_start=0);
	void CrossAdd(COffsetSection& i1, COffsetPt& v, COffsetPt& v1);
	void CrossRepleace(COffsetSection& i1, COffsetPt& v, COffsetPt& v1,BOOL bStart);
	void EqToPara(double sa,double sb,double sc,COffsetPt& lxy, COffsetPt& lfg);
	BOOL GetLineArcInt(COffsetSection s1, COffsetSection s2, COffsetPt& v);
	COffsetPt Resort(COffsetPt pt);
	void EqualCondition(COffsetPolygon& v)
	{
		m_nIsland = v.m_nIsland;
		m_nParent = v.m_nParent;
		m_noSqc = v.m_noSqc;
		m_noStart = v.m_noStart;
	}


public:
	COffsetPolygon& operator=(COffsetPolygon& v)
	{
		int cnt = v.GetSize();
		RemoveAll();
		for(int i=0; i<cnt; i++)
			Add(v[i]);

		m_nIsland = v.m_nIsland;
		m_nParent = v.m_nParent;
		m_noSqc = v.m_noSqc;
		m_noStart = v.m_noStart;
		return *this;
	};
};

class COffsetPolygonArray : public CArray<COffsetPolygon,COffsetPolygon&>
{
public:
		int m_nIsland,m_nParent,m_noSqc,m_bSort;
public:
	COffsetPolygonArray& operator=(COffsetPolygonArray& v)
	{
		int cnt = v.GetSize();
		RemoveAll();
		for(int i=0; i<cnt; i++)
			Add(v[i]);

		m_nIsland = v.m_nIsland;
		m_nParent = v.m_nParent;
		m_noSqc = v.m_noSqc;

		return *this;
	};
	void Resort(COffsetPt & pt);
//	void InsertIsland(COffsetPolygon pg){};
};

class COffsetOutputArray : public CArray<COffsetPolygonArray,COffsetPolygonArray&>
{
public:
	double x, y;

	COffsetOutputArray& operator=(COffsetOutputArray& v)
	{
		int cnt = v.GetSize();
		RemoveAll();
		for(int i=0; i<cnt; i++)
			Add(v[i]);

		return *this;
	};
};



class COffset  
{
public:
	COffset();
	virtual ~COffset();

protected:
	BOOL m_bCloseCut;
	BOOL m_bPathLeft;
public:
	COffsetPolygon pg;
	Node * m_root[1000];	
	COffsetPolygonArray m_pgboundary;
	COffsetOutputArray m_pgOutput;
  double scale;
	double x_offset;
	double y_offset;
	COffsetSection m_ptBase;
	int m_offsetcnt;
	BOOL m_bIsland;
	double m_dCutter , m_dOffsetLen;
	int m_nStart_cnt;  // 시작점에서 시작 요소까지 옵셋 횟수
	HDC m_hDC;				// Device Context

public:
	void SetViewDC (HDC hdc);
	void SetCloseCut(BOOL bb){m_bCloseCut = bb;}
	BOOL IsCloseCut(){return m_bCloseCut;}
	void SetPathLeft(BOOL bb){m_bPathLeft = bb;}
	BOOL IsPathLeft(){return m_bPathLeft;}
	double GetStep(){return m_dOffsetLen;}
	static double GetAngle(double x1,double y1,double x2,double y2);
	static double GetAngleAbs(double x1,double y1,double x2,double y2);

public:
	BOOL RemoveEleInBaseHole(COffsetPt ptBase,double rad);
	int Island_Sort(COffsetPt pt,int no_bnd,int no_island);
	void Draw(CDC* pDC);
	COffsetPt ResortArray(COffsetPolygonArray& parr,COffsetPt pt);
	COffsetPt ResortArrayZero(COffsetPolygonArray& parr,COffsetPt pt);
	void GetApproachTrace(COffsetPolygonArray & parr,COffsetPolygon & apg);
	int FindNextPosition(COffsetPolygonArray & parr,COffsetPolygon & bpg,COffsetPolygon & apg,COffsetPt & pt);
	void UnderCutOffset(double offsetlen,COffsetPt ptOrg,COffsetPolygon &spg,COffsetPolygon &cpg);
	BOOL NormalOffset(double cutterdia, double offsetlen,COffsetSection ptOrg, int offsetnum);
	void NormalOffsetTree(double cutterdia, double offsetlen,COffsetSection ptOrg, int offsetnum);
	void SimpleOffset(double offsetlen,BOOL bOffset_All);
	BOOL SingleOffset(double offsetlen, int offsetnum,COffsetPt ptBase,COffsetPolygon &spg,COffsetPolygon &cpg,BOOL bArc = TRUE);
	void GetShiftSection(COffsetPolygon& npg, double offsetlen,BOOL bOffset_all=TRUE);
	void SplitCrossSection(COffsetPolygon& npg, COffsetPolygon& cpg, COffsetPolygon& spg);
	void SimpleCrossSection(COffsetPolygon& npg,double offlng);
	void PreSplitCrossSection(COffsetPolygon& npg);
	int SingleCrossSection(COffsetPolygon& sspg1, COffsetPolygon& sspg2);
	int SingleLineCrossSection(COffsetPolygon& sspg1, COffsetSection offbase,COffsetPt & ptInt);// 한 직선과 다른 요소와 교점을 찾아낸다
	int SingleCircleCrossSection(COffsetPolygon& sspg1, COffsetSection cir,COffsetPt & ptInt);// 한 원과 다른 요소와 교점을 찾아낸다
	void RemovePreInvalidLine(COffsetPolygon& spg, double offsetlen);
	void MakeCornerArc(COffsetPolygon& npg, COffsetPolygon& cpg, double offsetlen);
	void RemoveInvalidArc(COffsetPolygon& spg, COffsetPolygon& cpg, double offsetlen);
	int SingleCrossArc(COffsetPolygon& spg, COffsetPolygon& cpg, double offsetlen);
	void RemovePostInvalidLine(COffsetPolygon& spg, COffsetPolygon& cpg, double offsetlen);
	void RemoveInvalidSection(COffsetPolygon& spg, double offsetlen);
	void RemoveInBaseHole(COffsetPolygon& spg,COffsetSection base);
	BOOL SortAndAdd(COffsetPolygon& spg,COffsetPolygon& lpg,COffsetPt ptBase);
	void InsertRapidTrace(COffsetPt start,COffsetPolygon& spg,COffsetPolygon& ipg);
	int GetStartSection(COffsetPolygon& spg);
	void GetStartApproachSection(COffsetPolygonArray& pgarr,COffsetPt ptstart,COffsetPolygon& spg);
	void ChangeScale();
	void RevertScale();
	void ChainSection(COffsetPolygon& spg);
	void ReverseAndSort();
	int GetNearPoint(COffsetPolygon& sspg, COffsetPt pt,int & dir);
	void AddIsland(COffsetPolygon& spg);
	void NormalSort();
	void SetCountStart(double dia,double offlng,double totallng);
	void DiaCompensation_Offset();
	void GetShiftDiaComSection(COffsetPolygon& npg);
	void SimpleCrossDiaComSection(COffsetPolygon& npg);

//	int SingleCrossSection(COffsetPolygon& sspg1, COffsetSection offcorss);
};

#endif // !defined(AFX_OFFSET_H__6155DCA5_509F_11D8_8F3C_0048546AEF49__INCLUDED_)
