// Offset.cpp: implementation of the COffset class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "OffsetTest.h"
#include "..\interface\vc\drawingdef.h"
#include "Offset.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


COffset::COffset()
{
	m_offsetcnt=0;
	m_bIsland = FALSE;
	m_bCloseCut = TRUE;
	m_bPathLeft = TRUE;
}

COffset::~COffset()
{
}

void COffset::SetViewDC(HDC hdc)
{
	m_hDC = hdc;
}

void COffset::Draw(CDC *pDC)
{
}

void COffset::ChangeScale()
{
	int i, j, cnt_pg = pg.GetSize();
	double c_x=0, c_y=0;
	double l;

	for (i=0; i<cnt_pg; i++)
	{
		c_x += pg[i].start.x;
		c_y += pg[i].start.y;
	}	
	x_offset = c_x/cnt_pg;
	y_offset = c_y/cnt_pg;

	scale=0.1;
	for (i=0; i<cnt_pg-1; i++)
	for (j=i+1; j<cnt_pg; j++)
	{
		l = pg.LenPointPoint(pg[i].start, pg[j].start);
		if (l > scale)
			scale = l;
	}
	for (i=0; i<cnt_pg; i++)
	{
		pg[i].start.x -= x_offset;
		pg[i].start.y -= y_offset;
		pg[i].end.x -= x_offset;
		pg[i].end.y -= y_offset;
		pg[i].center.x -= x_offset;
		pg[i].center.y -= y_offset;

		pg[i].start.x /= scale;
		pg[i].start.y /= scale;
		pg[i].end.x /= scale;
		pg[i].end.y /= scale;
		pg[i].center.x /= scale;
		pg[i].center.y /= scale;
		pg[i].radius /= scale;
	}	
	
}

void COffset::RevertScale()
{
	int i,j,k;

	for (k=0; k<m_pgOutput.GetSize(); k++)
		for (j=0; j<m_pgOutput[k].GetSize(); j++)
			for (i=0; i<m_pgOutput[k][j].GetSize(); i++)
			{
				m_pgOutput[k][j][i].start.x *= scale;
				m_pgOutput[k][j][i].start.y *= scale;
				m_pgOutput[k][j][i].end.x *= scale;
				m_pgOutput[k][j][i].end.y *= scale;
				m_pgOutput[k][j][i].center.x *= scale;
				m_pgOutput[k][j][i].center.y *= scale;
				m_pgOutput[k][j][i].radius *= scale;

				m_pgOutput[k][j][i].start.x += x_offset;
				m_pgOutput[k][j][i].start.y += y_offset;
				m_pgOutput[k][j][i].end.x += x_offset;
				m_pgOutput[k][j][i].end.y += y_offset;
				m_pgOutput[k][j][i].center.x += x_offset;
				m_pgOutput[k][j][i].center.y += y_offset;
			}	
	pg = m_pgOutput[0][0];
}

void COffset::UnderCutOffset(double offsetlen,COffsetPt ptOrg,COffsetPolygon &spg,COffsetPolygon &cpg)
{
	BOOL rt;
	COffsetPolygon npg;
	int size;

	GetShiftSection(npg, offsetlen);
	size = npg.GetSize();
//	pgarr.Add(npg);
//	return TRUE;
	

//	MakeCornerArc(npg, cpg, offsetlen);
//	size = cpg.GetSize();

//		pgarr.Add(cpg);
//		return TRUE;
			SplitCrossSection(npg, cpg, spg);
			size = spg.GetSize();

			RemoveInvalidSection(spg, offsetlen);
			size = spg.GetSize();

//			size = spg.GetSize();
//		pgarr.Add(spg);
//		return TRUE;

		rt =SortAndAdd(spg,cpg,ptOrg);
		size = spg.GetSize();

}

void COffset::NormalOffsetTree(double cutterdia, double offsetlen,COffsetSection ptOrg, int offsetnum)
{
	int cnt;
	COffsetPt ptInt,ptBase;
	COffsetPolygon spg,cpg;
	BOOL rt;
	m_dCutter = cutterdia;
	m_dOffsetLen = offsetlen;
	cpg.RemoveAll();
	spg.RemoveAll();
	m_ptBase = ptOrg;
	ptBase = m_ptBase.center;

	if(cutterdia <= 0)
	{
		cutterdia = 0.01;
	}
	cnt = pg.GetSize();
	cnt = cpg.GetSize();
	cnt = spg.GetSize();
	rt=SingleOffset(cutterdia , m_offsetcnt++,ptBase,spg,cpg);
	cnt = cpg.GetSize();
	cnt = spg.GetSize();
	int id = 0;
	int parent = -1;
//	Node * root = CreateNode(&cpg);
	m_root[0] = CreateNode(id,parent,&cpg);
	cnt = pg.GetSize();
	pg.RemoveAll();
	pg = cpg;
	cnt = pg.GetSize();
	rt=SingleOffset(offsetlen, m_offsetcnt++,ptBase,spg,cpg);
	cnt = spg.GetSize();
	cnt = cpg.GetSize();
	parent = id;
	id++;
	m_root[id] = CreateNode(id,parent,&cpg);
	cpg.RemoveAll();
	while(spg.GetSize())
	{
		rt =SortAndAdd(spg,cpg,ptBase);
		cnt = spg.GetSize();
		cnt = cpg.GetSize();
		id++;
		m_root[id] = CreateNode(id,parent,&cpg);
		cpg.RemoveAll();
//		spg.RemoveAll();
//		rt=SingleOffset(offsetlen, m_offsetcnt++,ptBase,spg,cpg);
		cnt = spg.GetSize();
		cnt = cpg.GetSize();
	}
	cnt = spg.GetSize();
	cnt = cpg.GetSize();
}

BOOL COffset::NormalOffset(double cutterdia, double offsetlen,COffsetSection ptOrg, int offsetnum)
{
	int i,j,k,cnt;
	COffsetPt ptInt,ptBase;
	COffsetPolygon spg,cpg;
	COffsetPolygonArray ncarr;
	BOOL rt;
	m_dCutter = cutterdia;
	m_dOffsetLen = offsetlen;

//	ChangeScale();


//	double offlng;
//	int sz;
/*
	COffsetSection ptOrg;
	ptOrg.center = pg.GetAt(0).start;
	ptOrg.radius = 3.;
	pg.RemoveAt(0);
*/
	cnt = pg.GetSize();
	cpg.RemoveAll();
	spg.RemoveAll();
	m_ptBase = ptOrg;
	ptBase = m_ptBase.center;

//	cutterdia += 0.001;
	if(offsetlen == 0)
		offsetlen = 0.25;
	rt=SingleOffset(cutterdia, m_offsetcnt++,ptBase,spg,cpg);
	cnt = pg.GetSize();
	if(spg.GetSize()> 0)
	{
		while(spg.GetSize() > 0)
		{
			cnt = spg.GetSize();
			rt =SortAndAdd(spg,cpg,ptBase);
			cnt = cpg.GetSize();
			cnt = spg.GetSize();
//			m_pgboundary.Add(cpg);
//			cpg.RemoveAll();
		}
	}
	BOOL brestart;
	cpg.m_nParent = -1;
	ncarr.m_nIsland = 0;
	cnt = cpg.GetSize();
	if(cnt == 0) return FALSE;
	m_pgboundary.Add(cpg);
	ptInt = cpg[0].start;
	cnt = m_pgboundary.GetSize();
	double doff = 0;
	for (j=0; j<m_pgboundary.GetSize(); j++)
	{
		cnt = m_pgboundary.GetSize();
		pg = m_pgboundary[j];
		ptInt = pg[0].start;
		cnt = pg.GetSize();
		brestart = FALSE;
		for (i=0; i<offsetnum; i++)
		{
			int sizespg = spg.GetSize();
			int sizecpg = cpg.GetSize();
			rt = SingleOffset(doff/*-0.0001*/, m_offsetcnt++,ptBase,spg,cpg);//2018/03/25
//			rt = SingleOffset(offsetlen*i/*-0.0001*/, m_offsetcnt++,ptBase,spg,cpg);
			sizespg = spg.GetSize();
			sizecpg = cpg.GetSize();
			cpg.m_nParent = j;
			if(cpg.GetSize() <= 1)
			{
				doff = 0.;
				break;
			}
			else if((cpg.GetSize() > 0) && (spg.GetSize() == 0))
			{
				ptInt = cpg[0].start;
				ncarr.m_nIsland = j;
				ncarr.Add(cpg);
				pg = cpg; //2018/03/25
				cpg.RemoveAll();
				cnt = pg.GetSize();
			}
			else if((cpg.GetSize() > 0) && (spg.GetSize() > 1))
			{
				cpg.m_nParent = j;
				if(j == 0)
				{ // 최초 island는 바로 추가
					cpg.m_noSqc = 0;
					ptInt = cpg[0].start;
					m_pgboundary.Add(cpg);
					cnt = cpg.GetSize();
					cnt = spg.GetSize();
					cpg.RemoveAll();
					brestart= TRUE;
					while(spg.GetSize() > 0)
					{
						cnt = spg.GetSize();
						rt =SortAndAdd(spg,cpg,ptBase);
						ptInt = cpg[0].start;
						cpg.m_nParent = j;
						cpg.m_noSqc = -1;
						cnt = cpg.GetSize();
						m_pgboundary.InsertAt(1,cpg);
//					m_pgboundary.Add(cpg);
						cpg.RemoveAll();
					}
				}
				else
				{// Island안에 Island 삽입
					k = j + 1;
					cpg.m_nParent = j;
					cpg.m_noSqc = 0;
					ptInt = cpg[0].start;
					m_pgboundary.InsertAt(k,cpg);
					cnt = cpg.GetSize();
					cpg.RemoveAll();
					brestart= TRUE;
					while(spg.GetSize() > 0)
					{ 
						rt =SortAndAdd(spg,cpg,ptBase);
//						k++;
						cpg.m_nParent = j;
						cpg.m_noSqc = -1;
						ptInt = cpg[0].start;
						m_pgboundary.InsertAt(k,cpg);
						cnt = cpg.GetSize();
						cpg.RemoveAll();
					}
				}
			}
			if(brestart)
			{ // island가 생기면 다시 시작 
				doff = 0.;
				break;
//				pgarr.Add(pgboundary[1]);
//				pgarr.Add(pgboundary[2]);
//				return;
			}
			doff = offsetlen;
		}
		ncarr.m_nParent = m_pgboundary[j].m_nParent;
		ncarr.m_noSqc = m_pgboundary[j].m_noSqc;
		ncarr.m_bSort = FALSE;
		m_pgOutput.Add(ncarr);
		pg.RemoveAll();
		spg.RemoveAll();
		cpg.RemoveAll();
		ncarr.RemoveAll();
	}
	Island_Sort(ptBase,0,0);
	return TRUE;
}

BOOL COffset::RemoveEleInBaseHole(COffsetPt ptBase,double rad)
{
	if(rad <= 0)
		return FALSE;
	int cnt_output = m_pgOutput.GetSize();
	COffsetPolygonArray arr_ele;
	COffsetPolygon bnd_pg;
	COffsetSection ele;
	for(int k = 0;k<cnt_output;k++)
	{
		int cnt_ar;
		arr_ele = m_pgOutput[k];
		cnt_ar = 	arr_ele.GetSize();
		for(int i =cnt_ar-1; i>= 0 ; i--)
		{
			bnd_pg = arr_ele[i];
			int cnt_pg = bnd_pg.GetSize();
			double lng;
			for(int j=0; j < cnt_pg; j++)
			{
				ele = bnd_pg[j];
				lng = ptBase.Len(ele.start);
				if(lng > rad)
				{
					int cnt_del = cnt_ar - i -1;
					for(int ii = 0; ii < cnt_del; ii++)
						m_pgOutput[k].RemoveAt(i+1);
					TRACE("RemoveEleInBaseHole %d\n",j);
					return TRUE;
				}
			}
		}
	}
	return TRUE;
}

int COffset::Island_Sort(COffsetPt pt,int no_bnd,int no_island)
{
	int cnt_output = m_pgOutput.GetSize();
	if(cnt_output == 1)
		return -1;
	int k,cnt_ar,jjj;
	int no_prt = 0;
	COffsetPolygonArray temp;
	COffsetPolygon bnd_pg;
	COffsetPt pt1;
	int arr_prt[100];
	for(int iii = 0; iii< 100;iii++)
		arr_prt[iii]=-1;
	int size = 0;
	for(k = 1;k<cnt_output;k++)
	{
		cnt_ar = m_pgOutput[k].m_nParent;
		for(jjj =0; jjj<100;jjj++)
		{
			if(arr_prt[jjj] == cnt_ar)
				break;
		}
		if(jjj == 100)
			arr_prt[size++] = cnt_ar;
	}


	int ii,cnt_min,cnt_isd,jj;
	COffsetPt pt_start,pt_bnd;
	double lng,mlng;

	for(jjj=0;jjj<size;jjj++)
	{
		no_bnd = arr_prt[jjj];
		temp = m_pgOutput[no_bnd];
		bnd_pg = temp[temp.GetSize()-1];
		int bnd_cnt = bnd_pg.GetSize();
		for(int kk = 1;kk<cnt_output;kk++)
		{
			mlng = 999.;
			cnt_min = 9999;
			if((m_pgOutput[kk].m_nParent == no_bnd) && (m_pgOutput[kk].m_noSqc < 0))
			{
				cnt_isd = m_pgOutput[kk][0].GetSize();
				for(jj = 0; jj < cnt_isd; jj++)
				{
					pt_start = m_pgOutput[kk][0][jj].start;
					for(ii=0; ii < bnd_cnt; ii++)
					{
						pt_bnd = bnd_pg[ii].start;
						lng = pt_bnd.Len(pt_start);
						if(lng < (mlng+fabs(m_dOffsetLen)))
						{
							if(fabs(lng-mlng) > fabs(m_dOffsetLen))
							{
								mlng=lng;
								m_pgOutput[kk].m_noSqc = ii;
								cnt_min = ii;
							}
							else if(ii < cnt_min)
							{
								mlng=lng;
								m_pgOutput[kk].m_noSqc = ii;
								cnt_min = ii;
							}
						}
					}
					TRACE("count %d\n",cnt_min);
				}
			}
		}
	}

#ifdef _DEBUG
	for(k = 0; k < cnt_output;k++)
	{
		temp = m_pgOutput[k];
	}
#endif
	for(jjj=0;jjj<size;jjj++)
	{
		no_bnd = arr_prt[jjj];
		 for(int i=1; i< (cnt_output -1); i++)    // element to be compared
		{
					for(int j = (i+1); j < cnt_output; j++)   // rest of the elements
				 {
						if((m_pgOutput[i].m_nParent == no_bnd) && (m_pgOutput[j].m_nParent == no_bnd))
								if (m_pgOutput[i].m_noSqc < m_pgOutput[j].m_noSqc)          // descending order
							 {
												temp= m_pgOutput[i];          // swap
												m_pgOutput[i] = m_pgOutput[j];
												m_pgOutput[j] = temp;
							 }
					}
		 }
	 }
#ifdef _DEBUG
	for(k = 0; k < m_pgOutput.GetSize();k++)
	{
		temp = m_pgOutput[k];
	}
#endif
	if(m_pgOutput.GetSize() == cnt_output)
		return -1;
	return cnt_output-1;
}


void COffset::DiaCompensation_Offset()
{
	COffsetPolygon npg;
	GetShiftDiaComSection(npg);
	SimpleCrossDiaComSection(npg);
	m_pgboundary.Add(npg);
}

void COffset::SimpleOffset(double offsetlen,BOOL bOffset_All)
{
	COffsetPolygon npg;
	if(IsPathLeft())
		GetShiftSection(npg, offsetlen,bOffset_All);
	else
		GetShiftSection(npg, -offsetlen,bOffset_All);

	SimpleCrossSection(npg,offsetlen);
	m_pgboundary.Add(npg);
}

BOOL COffset::SingleOffset(double offsetlen, int offsetnum,COffsetPt ptBase,COffsetPolygon& spg,COffsetPolygon& cpg,BOOL bArc)
{
	BOOL rt = TRUE;
	COffsetPolygon npg,apg;

//	offsetlen /= scale;
	int size;
	if(offsetlen == 0)
	{
		cpg = pg;
//		spg.RemoveAll();
		return rt;
	}
	if(IsPathLeft())
		GetShiftSection(npg, offsetlen);
	else
		GetShiftSection(npg, -offsetlen);
	size = npg.GetSize();
	size = spg.GetSize();
	size = cpg.GetSize();
	
	PreSplitCrossSection(npg);
	size = npg.GetSize();
//	pgarr.Add(npg);
//	pgarr.Add(cpg);
//		return TRUE;

	if(bArc)
		MakeCornerArc(npg, apg, offsetlen);

	size = apg.GetSize();
//	pgarr.Add(npg);
//	pgarr.Add(apg);
//		return TRUE;



			SplitCrossSection(npg, apg, spg);
			size = spg.GetSize();
//		pgarr.Add(spg);
//		return TRUE;


			RemoveInvalidSection(spg, offsetlen);
			size = spg.GetSize();
//		pgarr.Add(spg);
//		return TRUE;

			rt =SortAndAdd(spg,cpg,ptBase);
			size = cpg.GetSize();
			size = spg.GetSize();

//		pgarr.Add(spg);
//		return TRUE;

#ifdef _DEBUG
		int kk;
		COffsetSection off;
		int i;
		kk = spg.GetSize();
		for (i=0; i<kk; i++)
		{
			off = spg[i];
			if(off.type == 1)
				TRACE("no=%d type %d s(%f,%f) e(%f,%f)\n",i,off.type,off.start.x,off.start.y,off.end.x,off.end.y);
			else
				TRACE("no=%d type %d s(%f,%f) e(%f,%f) c(%f,%f) rad(%f) dir(%d)\n",i,off.type,off.start.x,off.start.y,off.end.x,off.end.y,
																					off.center.x,off.center.y,off.radius,off.dir );
		}
		kk = cpg.GetSize();
		for (i=0; i<kk; i++)
		{
			off = cpg[i];
			if(off.type == 1)
				TRACE("no=%d type %d s(%f,%f) e(%f,%f)\n",i,off.type,off.start.x,off.start.y,off.end.x,off.end.y);
			else
				TRACE("no=%d type %d s(%f,%f) e(%f,%f) c(%f,%f) rad(%f) dir(%d)\n",i,off.type,off.start.x,off.start.y,off.end.x,off.end.y,
																					off.center.x,off.center.y,off.radius,off.dir );
		}
#endif

	return rt;

/*
	COffsetPolygon spg; //split line
	SplitCrossSection(npg, spg);
	RemovePreInvalidLine(spg, offsetlen);
//	pgarr.Add(spg);
	TRACE("spg size:%d\n", spg.GetSize());

	COffsetPolygon cpg;	//corner arc
	MakeCornerArc(npg, cpg, offsetlen);
	RemoveInvalidArc(spg, cpg, offsetlen);
	pgarr.Add(cpg);
	TRACE("cpg size:%d\n", cpg.GetSize());

	RemovePostInvalidLine(spg, cpg, offsetlen);
	pgarr.Add(spg);
*/
}



// cpg와 접하지 않는 invalid 선분 모두 제거
void COffset::RemovePostInvalidLine(COffsetPolygon& spg, COffsetPolygon& cpg, double offsetlen)
{
	int i,j,k;
	int cnt_pg = pg.GetSize();
	int cnt_cpg = cpg.GetSize();
	double a1, b1, c1, x1, y1, r1;
	double a, b, c, d;
	double X, Y, X1, X2, Y1, Y2;
	double sa, ea, ang1, ang2;
	BOOL isCross;

	for (i=0; i<cnt_pg; i++)
	for (j=0; j<spg.GetSize(); j++)
	{
		if (!spg.IsValidLinesectionToLinesection(pg[i], spg[j], offsetlen))
		{
			spg.LineEquation(spg[j], a1, b1, c1);
			for(k=0; k<cnt_cpg; k++)
			{
				isCross = FALSE;

				if ((spg.LenPointPoint(cpg[k].center, spg[j].start) > cpg[k].radius)
						&& (spg.LenPointPoint(cpg[k].center, spg[j].end) > cpg[k].radius))
					break;

				x1 = cpg[k].center.x;
				y1 = cpg[k].center.y;
				r1 = cpg[k].radius;
				a = b1*b1/a1*a1+1;
				b = 2*(b1*c1/(a1*a1)-y1);
				c = c1*c1/(a1*a1) + x1*x1 + y1*y1 - r1*r1;

				d = b*b-4*a*c;
				if (d > 0.0)
				{
					Y1 = (-b+sqrt(d))/(2*a)+cpg[i].center.y;
					Y2 = (-b-sqrt(d))/(2*a)+cpg[i].center.y;
					X1 = -(b1/a1)*Y1 -(c1/a1); 
					X2 = -(b1/a1)*Y2 -(c1/a1); 
					
					sa = GetAngle(cpg[k].center.x, cpg[k].center.y, cpg[k].start.x, cpg[k].start.y);
					ea = GetAngle(cpg[k].center.x, cpg[k].center.y, cpg[k].end.x, cpg[k].end.y);
					ang1 = GetAngle(cpg[k].center.x, cpg[k].center.y, X1, Y1);
					ang2 = GetAngle(cpg[k].center.x, cpg[k].center.y, X2, Y2);
					if (sa < ea)
					{
						if (sa+ZERO_OFF < ang1 && ang1 < ea-ZERO_OFF)
						{
							X = X1; Y = Y1; isCross=TRUE;
						}
						else if (sa+ZERO_OFF < ang2 && ang2 < ea-ZERO_OFF)
						{
							X = X2; Y = Y2; isCross=TRUE;
						}
					}
					else
					{
						if (sa+ZERO_OFF > ang1 && ang1 < ea-ZERO_OFF)
						{
							X = X1; Y = Y1; isCross=TRUE;
						}
						else if (sa+ZERO_OFF > ang2 && ang2 < ea-ZERO_OFF)
						{
							X = X2; Y = Y2; isCross=TRUE;
						}
					}
					
					if (isCross)
					{
						//
						break;
					}

				}		
			}

			if (!isCross)
			{
				spg.RemoveAt(j); j--;
			}
		}
	}
}

void COffset::RemoveInvalidArc(COffsetPolygon& spg, COffsetPolygon& cpg, double offsetlen)
{
	int cntCross=1, cntCrossPrev=0;

	while (cntCross)
	{
		cntCross = SingleCrossArc(spg, cpg, offsetlen);
		TRACE("cntCrossArc=%d\n", cntCross);
		if (cntCross == cntCrossPrev)
			break;
		cntCrossPrev = cntCross;
	}

	// cpg내의 연결점 없는 ARC는 모두 제거
	int i,j;
	BOOL b1,b2,b3,b4;
	COffsetPolygon tpg;
	int cnt_cpg = cpg.GetSize();
	int cnt_spg = spg.GetSize();

	for(i=0; i<cnt_spg; i++)
		tpg.Add(spg[i]); // spg를 tpg에 카피
	for(i=0; i<cnt_cpg; i++)
		tpg.Add(cpg[i]); // cpg를 tpg에 카피

	int cnt_tpg = tpg.GetSize();

	for(i=0; i<cpg.GetSize(); i++)
	{
		for(j=0; j<cnt_tpg; j++)
		{
			b1 = (fabs(cpg[i].start.x-tpg[j].start.x) < ZERO_OFF && fabs(cpg[i].start.y-tpg[j].start.y) < ZERO_OFF);
			b2 = (fabs(cpg[i].start.x-tpg[j].end.x) < ZERO_OFF && fabs(cpg[i].start.y-tpg[j].end.y) < ZERO_OFF);
			b3 = (fabs(cpg[i].end.x-tpg[j].start.x) < ZERO_OFF && fabs(cpg[i].end.y-tpg[j].start.y) < ZERO_OFF);
			b4 = (fabs(cpg[i].end.x-tpg[j].end.x) < ZERO_OFF && fabs(cpg[i].end.y-tpg[j].end.y) < ZERO_OFF);
			if (!(b1&&b4) && (b1||b2||b3||b4)) // 자기 자신 제외하고 다른 선분 또는 곡선과 연결되면...
				break;
		}

		if (j==cnt_tpg)
		{
			TRACE("cpg.RemoveAt(%d)\n", i);
			cpg.RemoveAt(i); 
			i--;
		}
	}
}

// 두 ARC의 교점 구하기
int COffset::SingleCrossArc(COffsetPolygon& spg, COffsetPolygon& cpg, double offsetlen)
{
	int i,j,k;
	double x2, y2, r1, r2;
	double a, b, c, d;
	double X, Y, X1, X2, Y1, Y2;
	double sa, ea, ang1, ang2;
	int cnt_cpg = cpg.GetSize();		
	int cnt_spg = spg.GetSize();
	int cnt_pg = pg.GetSize();
	BOOL isCross=FALSE;
	int cntCross=0;


	for (i=0; i<cnt_cpg-1; i++)
	{
		for (j=i+1; j<cnt_cpg; j++)
		{
			x2=cpg[j].center.x-cpg[i].center.x;
			y2=cpg[j].center.y-cpg[i].center.y;
			r1=cpg[i].radius;
			r2=cpg[j].radius;

			a = (y2/x2)*(y2/x2)+1;
			b = -(y2*(x2*x2+y2*y2))/(x2*x2);
			c = (x2*x2+y2*y2)*(x2*x2+y2*y2)/(4*x2*x2)-r1*r1;
			d = b*b-4*a*c;
			if (d > 0.0)
			{
				Y1 = (-b+sqrt(d))/(2*a)+cpg[i].center.y;
				Y2 = (-b-sqrt(d))/(2*a)+cpg[i].center.y;
				X1 = -(y2/x2)*Y1 + (x2*x2+y2*y2)/(2*x2)+cpg[i].center.x; 
				X2 = -(y2/x2)*Y2 + (x2*x2+y2*y2)/(2*x2)+cpg[i].center.x; 
				
				sa = GetAngle(cpg[i].center.x, cpg[i].center.y, cpg[i].start.x, cpg[i].start.y);
				ea = GetAngle(cpg[i].center.x, cpg[i].center.y, cpg[i].end.x, cpg[i].end.y);
				ang1 = GetAngle(cpg[i].center.x, cpg[i].center.y, X1, Y1);
				ang2 = GetAngle(cpg[i].center.x, cpg[i].center.y, X2, Y2);
				if (sa < ea)
				{
					if (sa+ZERO_OFF < ang1 && ang1 < ea-ZERO_OFF)
					{
						X = X1; Y = Y1; isCross=TRUE; cntCross++;
					}
					else if (sa+ZERO_OFF < ang2 && ang2 < ea-ZERO_OFF)
					{
						X = X2; Y = Y2; isCross=TRUE; cntCross++;
					}
					else
						isCross = FALSE;
				}
				else
				{
					if (sa+ZERO_OFF > ang1 && ang1 < ea-ZERO_OFF)
					{
						X = X1; Y = Y1; isCross=TRUE; cntCross++;
					}
					else if (sa+ZERO_OFF > ang2 && ang2 < ea-ZERO_OFF)
					{
						X = X2; Y = Y2; isCross=TRUE; cntCross++;
					}
					else
						isCross = FALSE;
				}

				if (isCross)
				{
					TRACE("SingleCrossArc (i,j)=(%d,%d), d=%f\n", i,j,d);
					for (k=0; k<cnt_pg; k++)
						if (!pg.IsValidPointToLinesection(pg[k], cpg[i].start, offsetlen))
							break;
					if (k<cnt_pg)
					{
						cpg[i].start.x = X; cpg[i].start.y = Y;
					}
					else
					{
						cpg[i].end.x = X; cpg[i].end.y = Y;
					}

					for (k=0; k<cnt_pg; k++)
						if (!pg.IsValidPointToLinesection(pg[k], cpg[j].start, offsetlen))
							break;
					if (k<cnt_pg)
					{
						cpg[j].start.x = X; cpg[j].start.y = Y;
					}
					else
					{
						cpg[j].end.x = X; cpg[j].end.y = Y;
					}
					break;
				}
			}
		}
	}
	
	return cntCross;
}

double COffset::GetAngleAbs(double x1,double y1,double x2,double y2)
{
  double  Zx,Zy,vec,angle;
	angle = 0;

   Zx = x2 - x1;
   Zy = y2 - y1;
   if (Zx != 0)
    {
	    vec = atan(Zy/Zx);
	    if ((Zx > 0) && (Zy >= 0))
	      { angle = vec; }
      else if ((Zx < 0) && (Zy >= 0)) 
				  { angle = PI + vec;  }
	    else if ((Zx < 0) && (Zy < 0))
				  { angle = PI + vec; }
      else 
			{angle = vec;}
	  }
	 else
	{	
	  if (Zx == 0 && Zy >= 0) 
			  { angle = PI / 2;}
	  else if (Zx == 0 && Zy < 0)
				{ angle = PI / 2 + PI;}
	}
	
	 if ((angle+ZERO_OFF) < 0) 
	      {angle = (PI * 2) + angle;}

	 return angle;
}

double COffset::GetAngle(double x1,double y1,double x2,double y2)
{
/*
    double dx,dy,da;

    dx=x2-x1;
    dy=y2-y1;

    if (fabs(dx)<ZERO_OFF)
		{
			return PI/2.;
		}

    da=atan2(dy,dx);

    return da;
 */
	double  Zx,Zy,vec,angle;
	angle = 0;

   Zx = x2 - x1;
   Zy = y2 - y1;
   if (Zx != 0)
     {
	     vec = atan(Zy/Zx);
	     if ((Zx > 0) && (Zy >= 0))
	        { angle = vec; }
        else if ((Zx < 0) && (Zy >= 0)) 
				   { angle = PI + vec;  }
	      else if ((Zx < 0) && (Zy < 0))
				   { angle = PI + vec; }
        else 
				{angle = vec;}
	   }
	 else
		{	
	    if (Zx == 0 && Zy >= 0) 
			    { angle = PI / 2;}
	    else if (Zx == 0 && Zy < 0)
				  { angle = PI / 2 + PI;}
		}
	
	 if ((angle+ZERO_OFF) < 0) 
	      {angle = (PI * 2) + angle;}

	 return angle;
}

void COffset::RemovePreInvalidLine(COffsetPolygon& spg, double offsetlen)
{
	int i,j;
	BOOL isValid = TRUE;
	int cnt_pg = pg.GetSize();

	for (i=0; i<spg.GetSize(); i++)
	{
		isValid = TRUE;
		for (j=0; j<cnt_pg; j++)
		{
			if (!spg.IsValidPointToLinesection(pg[j],spg[i].start,offsetlen))
			{
				isValid = FALSE;
				break;
			}
		}
		if (!isValid)
		{
			for (j=0; j<cnt_pg; j++)
			{
				if (!spg.IsValidPointToLinesection(pg[j],spg[i].end,offsetlen))
				{
					isValid = FALSE;
					break;
				}
			}
			if (!isValid)
			{
				spg.RemoveAt(i); i--;
			}
		}
	}
}

void COffset::GetShiftSection(COffsetPolygon& npg, double offsetlen,BOOL bOffset_all)
{
	COffsetSection s;
	int cnt_pg = pg.GetSize();
	int i = 0;
	if(!bOffset_all)
	{
		i=1;
		cnt_pg -= 1;
		npg.Add(pg[0]);
	}
	int od;
	BOOL boff = TRUE;
	while(i<cnt_pg)
	{
		od = pg[i].offdir;
/*		if(boff)
		{
			if(od == 40)
				boff = FALSE;
		}
		else
		{
			if(od > 40)
				boff = TRUE;
		}
*/
		if(boff)
		{
			boff = TRUE;
			if (pg[i].type == 1)
			{
				double l=pg[i].Len();
				COffsetPt v=pg[i].end-pg[i].start;
				COffsetPt n(-offsetlen*v.y/l,offsetlen*v.x/l);
				s.start = pg[i].start+n;
				s.end = pg[i].end+n;
				s.type = pg[i].type;
				npg.Add(s);
			}
			else
			{
				s.center = pg[i].center;
				s.radius = (pg[i].dir) ? pg[i].radius-offsetlen : pg[i].radius+offsetlen;
				double ang1 = COffset::GetAngle(pg[i].center.x, pg[i].center.y, pg[i].start.x, pg[i].start.y);
				double ang2 = COffset::GetAngle(pg[i].center.x, pg[i].center.y, pg[i].end.x, pg[i].end.y);
				s.start.x = pg[i].center.x + s.radius*cos(ang1);
				s.start.y = pg[i].center.y + s.radius*sin(ang1);
				s.end.x = pg[i].center.x + s.radius*cos(ang2);
				s.end.y = pg[i].center.y + s.radius*sin(ang2);
				s.dir = pg[i].dir;
				s.type = pg[i].type;
				npg.Add(s);
			}
		}
		else
		{
			s = pg[i];
			npg.Add(s);
		}
		i++;
	}
	if(!bOffset_all)
	{
		npg.Add(pg[pg.GetSize()-1]);
	}
}


void COffset::GetShiftDiaComSection(COffsetPolygon& npg)
{
	COffsetSection s;
	int cnt_pg = pg.GetSize();
	int i = 0;
	BOOL boff = TRUE;
	double lngoff;
	while(i<cnt_pg)
	{
		s = pg[i];
		if(s.offsetlength != 0.)
		{
			if(s.offdir == 1)
				lngoff = s.offsetlength;
			else
				lngoff = -s.offsetlength;

			if (pg[i].type == 1)
			{
				double l=s.Len();
				COffsetPt v=s.end-s.start;
				COffsetPt n( (-lngoff * v.y) / l,(lngoff*v.x)/l);
				s.start = pg[i].start+n;
				s.end = pg[i].end+n;
				s.type = pg[i].type;
				npg.Add(s);
			}
			else
			{
				s.center = pg[i].center;
				s.radius = (pg[i].dir) ? pg[i].radius-lngoff : pg[i].radius+lngoff;
				double ang1 = COffset::GetAngle(pg[i].center.x, pg[i].center.y, pg[i].start.x, pg[i].start.y);
				double ang2 = COffset::GetAngle(pg[i].center.x, pg[i].center.y, pg[i].end.x, pg[i].end.y);
				s.start.x = pg[i].center.x + s.radius*cos(ang1);
				s.start.y = pg[i].center.y + s.radius*sin(ang1);
				s.end.x = pg[i].center.x + s.radius*cos(ang2);
				s.end.y = pg[i].center.y + s.radius*sin(ang2);
				s.dir = pg[i].dir;
				s.type = pg[i].type;
				npg.Add(s);
			}
		}
		else
		{
			s = pg[i];
			npg.Add(s);
		}
		i++;
	}
}


void COffset::MakeCornerArc(COffsetPolygon& npg, COffsetPolygon& cpg, double offsetlen)
{
	int cnt_npg = pg.GetSize();
	int i,j;
	COffsetPt s, e, v;
	COffsetSection off;
	double lng;
	if(IsCloseCut())
		j = 0;
	else
		j = 1;
	for (i=j; i<cnt_npg; i++)
	{
		off = npg[i];
		if (i==0)
		{
			s=npg[i].start; e=npg[cnt_npg-1].end;
		}
		else
		{
			s=npg[i].start; e=npg[i-1].end;
		}
		lng = s.Len(e);
		if(s.Len(e) > ZERO_OFF*100)
		{
				off = COffsetSection(pg[i].start, offsetlen, e, s,!IsPathLeft());
				cpg.Add(off);
		}
	}


//	cpg.Add(COffsetSection(pg[cnt_npg-1].start, offsetlen, npg[cnt_npg-1].start, npg[cnt_npg-2].end));
//	cpg.Add(COffsetSection(pg[0].start, offsetlen, npg[0].start, npg[cnt_npg-1].end));
}

void COffset::SimpleCrossSection(COffsetPolygon& npg,double offlng)
{
	int i;
	BOOL bskip;
	COffsetPt v, v1, v2;
	COffsetSection off,off1;
	for(i=0; i<npg.GetSize()-1; i++)
	{
		bskip = FALSE;
		off = npg[i];
		if (npg[i].type==1 && npg[i+1].type==1)
		{
			if(npg[i].start.Len(npg[i+1].start) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].start.Len(npg[i+1].end) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].end.Len(npg[i+1].start) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].end.Len(npg[i+1].end) < ZERO_JOIN)
				bskip = TRUE;
			else
				bskip = FALSE;
//					TRACE("line st(%f,%f)-end(%f,%f)  line st(%f,%f)-end(%f,%f)\n  ", sspg1[i].start.x,sspg1[i].start.y,sspg1[i].end.x,sspg1[i].end.y,sspg1[j].start.x,sspg1[j].start.y,sspg1[j].end.x,sspg1[j].end.y);

			if(!bskip)
			{
				if(npg.JointLineLine(npg[i], npg[i+1], v, v1, v2))
				{
					npg[i].end = v;
					npg[i+1].start = v;
				}
				else
				{
					npg[i].end = v;
					npg[i+1].start = v;
				}
			}
		}
		else if (npg[i].type+npg[i+1].type==3)
		{
			double lng = npg[i].end.Len(npg[i+1].start);
			off1 = npg[i+1];
			if(npg[i].end.Len(npg[i+1].start) > 0.002)
			{
				if (npg[i].type==1)
				{
					npg.JointLineArc(npg[i], npg[i+1], v);
					npg[i].end = v;
					npg[i+1].start = v;
				}
				else
				{
					npg.JointLineArc(npg[i+1], npg[i], v,TRUE);
					npg[i].end = v;
					npg[i+1].start = v;
				}
			}
//			else if(npg[i+1].radius < 0)
//			{
//					npg[i+1].radius = fabs(npg[i+1].radius);
//			}
		}
		else if (npg[i].type==2 && npg[i+1].type==2)
		{
			if(npg[i].end.Len(npg[i+1].start) > 0.002)
			{
				if (npg.JointArcArc(npg[i], npg[i+1], v))
				{
						npg[i].end = v;
						npg[i+1].start = v;
				}
				else
				{
						npg[i].end = v;
						npg[i+1].start = v;
/*
					double ang;
					if(npg[i].center.Len(npg[i+1].center) > 0.005)
					{
						COffsetSection off;
						COffsetPt s;
						off = npg[i];
						ang = off.center.Angle(off.end);
						if(npg[i].dir == 1)
						{
							s.x = off.center.x + cos(ang) * (off.radius + offlng);
							s.y = off.center.y + sin(ang) * (off.radius + offlng);
							off = COffsetSection(s, fabs(offlng), npg[i].end, npg[i+1].start,FALSE);
						}
						else
						{
							s.x = off.center.x + cos(ang) * (off.radius - offlng);
							s.y = off.center.y + sin(ang) * (off.radius - offlng);
							off = COffsetSection(s, fabs(offlng), npg[i].end, npg[i+1].start,FALSE);
						}
							npg.InsertAt(i+1,off);
							i++;
					}
*/
				}
			}
		}
	}
}



void COffset::SimpleCrossDiaComSection(COffsetPolygon& npg)
{
	int i;
	BOOL bskip;
	COffsetPt v, v1, v2;
	COffsetSection off,off1;
	for(i=0; i<npg.GetSize()-1; i++)
	{
		bskip = FALSE;
		off = npg[i];
		if (npg[i].type==1 && npg[i+1].type==1)
		{
			if(npg[i].start.Len(npg[i+1].start) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].start.Len(npg[i+1].end) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].end.Len(npg[i+1].start) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].end.Len(npg[i+1].end) < ZERO_JOIN)
				bskip = TRUE;
			else
				bskip = FALSE;
//					TRACE("line st(%f,%f)-end(%f,%f)  line st(%f,%f)-end(%f,%f)\n  ", sspg1[i].start.x,sspg1[i].start.y,sspg1[i].end.x,sspg1[i].end.y,sspg1[j].start.x,sspg1[j].start.y,sspg1[j].end.x,sspg1[j].end.y);

			if(!bskip)
			{
				if(npg.JointLineLine(npg[i], npg[i+1], v, v1, v2))
				{
					npg[i].end = v;
					npg[i+1].start = v;
				}
				else
				{
					if(npg[i].offsetlength == 0)
					{
							npg[i].end = npg[i+1].start;
					}
					else
					{
							npg[i].end = v;
							npg[i+1].start = v;
					}
				}
			}
		}
		else if (npg[i].type+npg[i+1].type==3)
		{
			double lng = npg[i].end.Len(npg[i+1].start);
			off1 = npg[i+1];
			if(npg[i].end.Len(npg[i+1].start) > 0.002)
			{
				if (npg[i].type==1)
				{
					if(npg.JointLineArc(npg[i], npg[i+1], v) == TRUE)
					{
						npg[i].end = v;
						npg[i+1].start = v;
					}
					else
					{
						if(npg[i].offsetlength == 0)
						{
							npg[i].end = npg[i+1].start;
						}
					}
				}
				else
				{
					if(npg.JointLineArc(npg[i+1], npg[i], v,TRUE) == TRUE)
					{
						npg[i].end = v;
						npg[i+1].start = v;
					}
					else
					{
						if(npg[i+1].offsetlength == 0)
						{
							npg[i+1].start = npg[i].end;
						}
					}
				}
			}
//			else if(npg[i+1].radius < 0)
//			{
//					npg[i+1].radius = fabs(npg[i+1].radius);
//			}
		}
		else if (npg[i].type==2 && npg[i+1].type==2)
		{
			if(npg[i].end.Len(npg[i+1].start) > 0.002)
			{
				if (npg.JointArcArc(npg[i], npg[i+1], v))
				{
						npg[i].end = v;
						npg[i+1].start = v;
				}
				else
				{
						npg[i].end = v;
						npg[i+1].start = v;
/*
					double ang;
					if(npg[i].center.Len(npg[i+1].center) > 0.005)
					{
						COffsetSection off;
						COffsetPt s;
						off = npg[i];
						ang = off.center.Angle(off.end);
						if(npg[i].dir == 1)
						{
							s.x = off.center.x + cos(ang) * (off.radius + offlng);
							s.y = off.center.y + sin(ang) * (off.radius + offlng);
							off = COffsetSection(s, fabs(offlng), npg[i].end, npg[i+1].start,FALSE);
						}
						else
						{
							s.x = off.center.x + cos(ang) * (off.radius - offlng);
							s.y = off.center.y + sin(ang) * (off.radius - offlng);
							off = COffsetSection(s, fabs(offlng), npg[i].end, npg[i+1].start,FALSE);
						}
							npg.InsertAt(i+1,off);
							i++;
					}
*/
				}
			}
		}
	}
}




void COffset::PreSplitCrossSection(COffsetPolygon& npg)
{
	int i,cnt;
	BOOL bskip;
	COffsetPt v, v1, v2;
	cnt = npg.GetSize();
	for(i=0; i<cnt-1; i++)
	{
		bskip = FALSE;
		if (npg[i].type==1 && npg[i+1].type==1)
		{
			if(npg[i].start.Len(npg[i+1].start) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].start.Len(npg[i+1].end) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].end.Len(npg[i+1].start) < ZERO_JOIN)
				bskip = TRUE;
			else if(npg[i].end.Len(npg[i+1].end) < ZERO_JOIN)
				bskip = TRUE;
			else
				bskip = FALSE;
//					TRACE("line st(%f,%f)-end(%f,%f)  line st(%f,%f)-end(%f,%f)\n  ", sspg1[i].start.x,sspg1[i].start.y,sspg1[i].end.x,sspg1[i].end.y,sspg1[j].start.x,sspg1[j].start.y,sspg1[j].end.x,sspg1[j].end.y);

			if(!bskip)
			{
				if (npg.JointLineLine(npg[i], npg[i+1], v, v1, v2))
				{

					npg.CrossRepleace(npg[i], v, v1,TRUE);
					npg.CrossRepleace(npg[i+1], v, v2,FALSE);
				}
			}
		}
		else if (npg[i].type+npg[i+1].type==3)
		{
			if (npg[i].type==1)
			{
				if(npg.JointLineArc(npg[i], npg[i+1], v))
				{
					npg[i].end = v;
					npg[i+1].start = v;
				}
			}
			else
			{
				if(npg.JointLineArc(npg[i+1], npg[i], v))
				{
					npg[i].end = v;
					npg[i+1].start = v;
				}
			}
		}
		else // if (sspg1[i].type==2 && sspg1[j].type==2)
		{
			if (npg.JointArcArc(npg[i], npg[i+1], v))
			{
					npg[i].end = v;
					npg[i+1].start = v;
			}
		}
	}
}


void COffset::SplitCrossSection(COffsetPolygon& npg, COffsetPolygon& cpg, COffsetPolygon& spg)
{
	int i, rt=1;
	spg.RemoveAll();
	COffsetPolygon sspg1, sspg2;	
	int cnt_cpg;
	COffsetSection off;

	cnt_cpg = npg.GetSize();
	for (i=0; i<npg.GetSize(); i++)
	{
		if((npg[i].type == 2) && (npg[i].radius <= 0))
		{
			npg.RemoveAt(i);i--;
		}
	}

	sspg1 = npg;
	cnt_cpg = cpg.GetSize();
	for (i=0; i<cnt_cpg; i++)
		sspg1.Add(cpg[i]);

	while (rt)
	{
		rt = SingleCrossSection(sspg1, sspg2);
/*
// 길이가 넘 짧으면 지운다.
	int cnt = sspg2.GetSize();
	double lng;
	for(i=0; i < cnt; i++)
	{
		off = sspg2.GetAt(i);
		lng = off.Length();
		if(lng > 1e-4)
			spg.Add(off);
	}
//
*/
		sspg1.RemoveAll();
		sspg1 = sspg2;
		TRACE("cross count:%d, ", rt);
		TRACE("spg size:%d\n", sspg2.GetSize());
//		rt=FALSE;
	}
	spg.RemoveAll();
	spg = sspg2;
}

int COffset::FindNextPosition(COffsetPolygonArray & parr,COffsetPolygon & bpg,COffsetPolygon & apg,COffsetPt & pt)
{
	int no;
	COffsetSection off;
	COffsetPt nearpt,bndpt;
	int cnt = bpg.GetSize();
	int cntapp = 0;
	double minlng = 9999.;
	double lng;
	for(no = 0; no < cnt; no++)
	{
		off = bpg[no];
		lng = pt.Len(off.start);
		if((lng + 0.01) < minlng)
		{
			minlng = lng;
			cntapp = no;
			nearpt = off.start;
		}
	}

	int cnt_bnd,	size_chd;
	size_chd = parr.GetSize();
/*	COffsetPolygon pl;
	for(no=0; no < size_chd; no++)
	{
		pl = m_pgboundary[no];
		cnt = pl.GetSize();
		for(int k=0;k<cnt;k++)
		{
			nearpt = pl[k].start;
		}
	}
*/
	minlng = 9999.;
	nearpt = parr[0][0].start;
	int j;
	for(j = 0; j< cnt; j++)
	{
		bndpt = bpg[j].start;
		lng = nearpt.Len(bndpt);
		if((lng + 0.01) < minlng)
		{
			minlng = lng;
			cnt_bnd = j;
		}
	}
	for(j=0; j < cnt_bnd; j++)
	{
		off = bpg[j];
		apg.Add(off);
	}
	return no;
}

void COffset::GetApproachTrace(COffsetPolygonArray & parr,COffsetPolygon & apg)
{
	COffsetSection as,off;
	COffsetPt pts,pte;
	int cnt,size;
	size = parr.GetSize();
	cnt = apg.GetSize();
	pts = apg[cnt-1].end;
//	for(int i= size-1; i >= 0; i--)
	for(int i= 0; i < size; i++)
	{
		pte = parr[i].Resort(pts);
		off =COffsetSection(pts,pte);
		apg.Add(off);
		pts = pte;
	}

	cnt = apg.GetSize();
//	pt = parr[parr.GetSize()-1].Resort(pt);
}

int COffset::GetNearPoint(COffsetPolygon& sspg, COffsetPt pt,int & dir)
{ 
	int i,size,cnt;
	size = sspg.GetSize();
	double lng,sortlng;
	sortlng = 1e6;
	cnt = -1;
	for(i= 0; i < size; i++)
	{
		lng = pt.Len(sspg[i].start);
		if(lng+0.1 < sortlng)
		{
			cnt = i;
			dir = 0;
			sortlng = lng;
		}

		lng = pt.Len(sspg[i].end);
		if(lng+0.1 < sortlng)
		{
			cnt = i;
			dir = 1;
			sortlng = lng;
		}
	}
	return cnt;
}
int COffset::SingleCircleCrossSection(COffsetPolygon& sspg1, COffsetSection cir,COffsetPt & ptInt)
{ 
	int i,j,size;
	size = sspg1.GetSize();
	COffsetPt v, v1, v2;
	j=0;
	for (i=0; i<size; i++)
	{
		if (sspg1[i].type == 1)  // line & arc 
		{
			if(sspg1.JointLineCircle(sspg1[i], cir,v))
			{
				j++;
			}
		}
		else if (sspg1[i].type == 2)  // line & arc 
		{
			if(sspg1.JointArcCircle(sspg1[i], cir,v))
			{
				j++;
			}
		}
	}
	return j;
}

int COffset::SingleLineCrossSection(COffsetPolygon& sspg1, COffsetSection linesec,COffsetPt & ptInt)
{ 
	int i,j,size;
	j = -1;
	size = sspg1.GetSize();
	COffsetPt v, v1, v2;
	double lng,shotlng;
	shotlng = 1e5;
	for (i=0; i<size; i++)
	{
		lng = 1e6;
		if(sspg1[i].type==1) //  line & line
		{
			if(sspg1.JointLineLine(sspg1[i], linesec, v, v1, v2))
			{
				if(sspg1.LenPointPoint(linesec.start, v) > ZERO_OFF)
				{
					lng = linesec.start.Len(v);
				}
			}
		}
		else if (sspg1[i].type == 2)  // line & arc 
		{
			if(sspg1.GetLineArcInt(linesec,sspg1[i], v))
			{
				lng = linesec.start.Len(v);
			}
		}
		if(lng < shotlng)
		{
			j = i;
			shotlng = lng;
			ptInt = v;
		}
	}
	return j;
}

int COffset::SingleCrossSection(COffsetPolygon& sspg1, COffsetPolygon& sspg2)
{
	// 도형의 교차점을 찾아서 선분 어레이 생성
	int cnt_vector, i, j, ti, tj;
	COffsetPt v, v1, v2;
	int cntCross=0;
	COffsetSection off1,off2;
	sspg2.RemoveAll();
	cnt_vector = sspg1.GetSize();
	BOOL *arrCrossCheck = new BOOL[cnt_vector];
	BOOL bskip;

	for (i=0; i<cnt_vector; i++)
		arrCrossCheck[i] = FALSE;

	for (i=0; i<cnt_vector-1; i++)
	{
		for (j=i+1; j<cnt_vector; j++)
		{
			if (!arrCrossCheck[i] && !arrCrossCheck[j])
			{
				bskip = FALSE;
				if (sspg1[i].type==1 && sspg1[j].type==1)
				{
					if(sspg1[i].start.Len(sspg1[j].start) < ZERO_OFF)
						bskip = TRUE;
					else if(sspg1[i].start.Len(sspg1[j].end) < ZERO_OFF)
						bskip = TRUE;
					else if(sspg1[i].end.Len(sspg1[j].start) < ZERO_OFF)
						bskip = TRUE;
					else if(sspg1[i].end.Len(sspg1[j].end) < ZERO_OFF)
						bskip = TRUE;
					else
						bskip = FALSE;
//					TRACE("line st(%f,%f)-end(%f,%f)  line st(%f,%f)-end(%f,%f)\n  ", sspg1[i].start.x,sspg1[i].start.y,sspg1[i].end.x,sspg1[i].end.y,sspg1[j].start.x,sspg1[j].start.y,sspg1[j].end.x,sspg1[j].end.y);

					if(!bskip)
					{
						if (sspg1.JointLineLine(sspg1[i], sspg1[j], v, v1, v2))
						{
	//						TRACE("JointLineLine (i,j)=(%d,%d) ", i,j);
	//						TRACE("cross point(x,y)=(%f,%f)\n", v.x,v.y);

							sspg2.CrossAdd(sspg1[i], v, v1);
							sspg2.CrossAdd(sspg1[j], v, v2);
							arrCrossCheck[i] = TRUE; arrCrossCheck[j] = TRUE;
							cntCross++;
							i++;
							break;
						}
					}
				}
				else if (sspg1[i].type+sspg1[j].type==3)
				{
					if (sspg1[i].type==2)
					{ ti=j; tj=i; }
					else
					{ ti=i; tj=j; }
/*
					if (i==0 && j==13)
						TRACE("JointLineArc(0,13)->(%d,%d)\n", ti,tj);
*/
//						TRACE("line st(%f,%f)-end(%f,%f)", sspg1[ti].start.x,sspg1[ti].start.y,sspg1[ti].end.x,sspg1[ti].end.y);
//						TRACE("arc(cen(%f,%f) st(%f,%f) end(%f,%f)\n", sspg1[tj].center.x,sspg1[tj].center.y,sspg1[tj].start.x,sspg1[tj].start.y,sspg1[tj].end.x,sspg1[tj].end.y);
					if (sspg1.JointLineArc(sspg1[ti], sspg1[tj], v))
					{
//						TRACE("JointLineArc (i,j)=(%d,%d) ", i,j);
//						TRACE("cross point(x,y)=(%f,%f)\n", v.x,v.y);
//						lng = sspg1[ti].start.Len(v);
//						lng = sspg1[ti].end.Len(v);
//						lng = sspg1[tj].start.Len(v);
//						lng = sspg1[tj].end.Len(v);

						if((fabs(sspg1[ti].start.Len(v)) > ZERO_OFF) && (fabs(sspg1[ti].end.Len(v)) > ZERO_OFF))
						{
							sspg2.Add(COffsetSection(sspg1[ti].start, v));
							sspg2.Add(COffsetSection(v, sspg1[ti].end));
							arrCrossCheck[ti] = TRUE;
						}

						if((fabs(sspg1[tj].start.Len(v)) > ZERO_OFF) && (fabs(sspg1[tj].end.Len(v)) > ZERO_OFF))
						{
							sspg2.Add(COffsetSection(sspg1[tj].center,sspg1[tj].radius,sspg1[tj].start,v,sspg1[tj].dir));
							sspg2.Add(COffsetSection(sspg1[tj].center,sspg1[tj].radius,v,sspg1[tj].end,sspg1[tj].dir));
						  arrCrossCheck[tj] = TRUE;
						}

						if((arrCrossCheck[ti] & arrCrossCheck[tj]) > 0)
						{
							cntCross++;
							i++;
							break;
						}
					}
				}
				else // if (sspg1[i].type==2 && sspg1[j].type==2)
				{
//						TRACE("SqctArcArc (i,j)=(%d,%d) \n", i,j);
					off1 = sspg1[i];
					off2 = sspg1[j];
					if (sspg1.JointArcArc(sspg1[i], sspg1[j], v))
					{
//						TRACE("JointArcArc (i,j)=(%d,%d) ", i,j);
//						TRACE("cross point(x,y)=(%f,%f)\n", v.x,v.y);
//						lng = sspg1[i].start.Len(v);
//						lng = sspg1[i].end.Len(v);
//						lng = sspg1[j].start.Len(v);
//						lng = sspg1[j].end.Len(v);
//
						if((fabs(sspg1[i].start.Len(v)) > ZERO_OFF) && (fabs(sspg1[i].end.Len(v)) > ZERO_OFF))
						{
							sspg2.Add(COffsetSection(sspg1[i].center,sspg1[i].radius,sspg1[i].start,v,sspg1[i].dir));
							sspg2.Add(COffsetSection(sspg1[i].center,sspg1[i].radius,v,sspg1[i].end,sspg1[i].dir));
							arrCrossCheck[i] = TRUE;
						}

						if((fabs(sspg1[j].start.Len(v)) > ZERO_OFF) && (fabs(sspg1[j].end.Len(v)) > ZERO_OFF))
						{
							sspg2.Add(COffsetSection(sspg1[j].center,sspg1[j].radius,sspg1[j].start,v,sspg1[j].dir));
							sspg2.Add(COffsetSection(sspg1[j].center,sspg1[j].radius,v,sspg1[j].end,sspg1[j].dir));
						  arrCrossCheck[j] = TRUE;
						}
						if((arrCrossCheck[i] & arrCrossCheck[j]) > 0)
						{
							cntCross++;
							i++;
							break;
						}
					}
				}
			}
		}
	}

	for (i=0; i<cnt_vector; i++)
	{
		if (arrCrossCheck[i] == FALSE)
			sspg2.Add(sspg1[i]);
	}


	delete [] arrCrossCheck;

	return cntCross;
}

void COffset::ChainSection(COffsetPolygon& spg)
{
	int i,j,k,cnt;
	for (i=0; i<spg.GetSize(); i++)
	{
		spg[i].chain = 0;
	}
	COffsetPt ptold = spg[0].end;
	CWordArray arr;
	for (i=1; i<spg.GetSize()-1; i++)
	{
		arr.RemoveAll();
		for (j=1+i; j<spg.GetSize()-1; j++)
		{
			if(ptold.Len(spg[j].start) < ZERO_OFF)
			{
				spg[j].chain = 1;
				arr.Add(j);
			}
			else if(ptold.Len(spg[j].end) < ZERO_OFF)
			{
				spg[j].chain = 2;
				arr.Add(j);
			}
		}
		cnt = arr.GetSize();
		for(k = 0; k < cnt; k++)
		{
		}
	}
}

void COffset::RemoveInBaseHole(COffsetPolygon& spg,COffsetSection base)
{
	BOOL bRemove = FALSE;
	double rad = base.radius;
	rad = 3.;
	int cnt = spg.GetSize();
	int i;
	double lng,lng2;
	for (i=0; i< cnt;i++)
	{
		if (spg[i].type==1)
		{
			lng = base.start.Len(spg[i].start);
			lng2 = base.start.Len(spg[i].end);
			if((base.start.Len(spg[i].start) <= (rad+ZERO_OFF)) && (base.start.Len(spg[i].end) <= (rad+ZERO_OFF)))
			{
				spg.RemoveAt(i);
				cnt--;
				i--;
			}
		}
		else
		{
			if((base.start.Len(spg[i].start) <= (rad+ZERO_OFF)) && (base.start.Len(spg[i].end) <= (rad+ZERO_OFF)))
			{
				lng = base.start.Len(spg[i].start);
				lng2 = base.start.Len(spg[i].end);
				if((base.start.Len(spg[i].center) > ZERO_OFF) || (fabs(rad-spg[i].radius) > ZERO_OFF))
				{
					spg.RemoveAt(i);
					cnt--;
					i--;
				}
			}
		}
	}
}
			
void COffset::RemoveInvalidSection(COffsetPolygon& spg, double offsetlen)
{
	int cnt_pg = pg.GetSize();
	int i,j;
	COffsetSection off;
	COffsetPt pt;
/*
	for (i=0; i<spg.GetSize(); i++)
	{
		if (spg[i].type==1)
		{
			if(spg[i].Len() < ZERO_REMOVE)
			{
				spg.RemoveAt(i);
				i--;
			}
		}
		else
		{
			TRACE("radius %f\n",spg[i].radius);
			if(spg[i].radius <= (ZERO_OFF*100))
			{
				spg.RemoveAt(i); i--;
			}
			else
			{
				ang1=GetAngle(spg[i].center.x, spg[i].center.y, spg[i].start.x, spg[i].start.y);
				ang2=GetAngle(spg[i].center.x, spg[i].center.y, spg[i].end.x, spg[i].end.y);
				if (ang1 < 0)
					ang1 += (2*PI);
				if (ang2 < 0)
					ang2 += (2*PI);
				if (spg[i].Length() < (ZERO_OFF*100))
				{
					spg.RemoveAt(i); i--;
				}
			}
		}
	}
*/	
	int k = spg.GetSize();
	double lng;
	for (i=0; i<spg.GetSize(); i++)
	{
			lng = spg[i].Len();
		for (j=0; j<cnt_pg; j++)
		{
			if (pg[j].type+spg[i].type==2)
			{
				if (!pg.IsValidLinesectionToLinesection(pg[j], spg[i], offsetlen))
					break;

			}
			else if (pg[j].type+spg[i].type==3)
			{
				if (pg[j].type==2)
				{
					if (!pg.IsValidLinesectionToArcsection(spg[i], pg[j], offsetlen))
						break;
				}
				else
				{
					if (!pg.IsValidLinesectionToArcsection(pg[j], spg[i], offsetlen))
						break;
				}

			}
			else
			{
				if (!pg.IsValidArcsectionToArcsection(pg[j], spg[i], offsetlen))
						break;

			}
		}

		TRACE("RemoveInvalidSection i,j(%d,%d),total no = %0.5f\n",i,j,offsetlen);
		if (j<cnt_pg)
		{
			TRACE("remove i,j(%d,%d),total no = %d\n",i,j,cnt_pg);
			off = spg.GetAt(i);
			spg.RemoveAt(i);i--; 
		}
		k++;
	}
}

void COffset::GetStartApproachSection(COffsetPolygonArray& pgarr, COffsetPt ptstart,COffsetPolygon& spg)
{
/*
	int starr[10];
	int i,j,noparent,cnt,sarr,s,maxno;
	double lng = 9999.;
	COffsetSection off;
	maxno = -1;
	sarr = 0;	
	for(i=0; i < 10; i++)
	{
		starr[i] = -1;
	}
	cnt = m_pgOutput.GetSize();
	noparent = m_pgOutput[cnt-1].m_nIsland;
	starr[0] = noparent;
	if(m_pgOutput.GetSize() > 1)
	{
		for(i=1; i < 100; i++)
		{
			noparent = m_pgOutput[starr[i-1]].m_nParent;
			starr[i] = noparent;
			maxno = i;
			if(noparent == 0)
				break;
		}
	}

	for(i=0; i <= maxno; i++)
	{
		pgarr = m_pgOutput[starr[i]];
		cnt = pgarr.GetSize();
		for(j=0; j < cnt; j++)
		{
			if(ptstart.Len(pgarr[j][0].start) < lng)
			{
				lng = ptstart.Len(pgarr[j][0].start);
				sarr =i;
				s = j;
			}
		}
	}

	pgarr = m_pgOutput[starr[sarr]];
	cnt = pgarr.GetSize();
	if(cnt > s)
	{
		for(j=s+1; j < cnt; j++)
		{
			off = COffsetSection(pgarr[j][0].start);
			spg.Add(off);
		}
	}
	
	for(i=sarr-1; i >= 0; i--)
	{
		pgarr = m_pgOutput[starr[i]];
		cnt = pgarr.GetSize();
		for(j=0; j < cnt; j++)
		{
			off = COffsetSection(pgarr[j][0].start);
			spg.Add(off);
		}
	}
*/
	int i,cnt,cnt_st,k;
	int cnt_arr = m_pgOutput.GetSize();
	COffsetSection off;
	cnt = pgarr.GetSize();
	COffsetPt pts,pte,int1,int2;
	double lng,old_lng;
	pts = ptstart;
	old_lng = 999.;
	BOOL bParent = FALSE;
	for(i=0; i < cnt; i++)
	{
		pte = pgarr[i][0].start;
		lng = ptstart.Len(pte);
		if(lng < old_lng)
		{
			old_lng = lng;
			cnt_st = i;
		}
	}
	if(!pgarr[0].IsPolygon_In(ptstart))
	{
		bParent = TRUE;
		int zz = pgarr.m_nParent;
		if(zz < 0)
		{
			pte = pgarr[0][0].start;
			off = COffsetSection(pts,pte);
			spg.Add(off);
			GetApproachTrace(pgarr,spg);
			return;
		}
		else
			GetStartApproachSection(m_pgOutput[pgarr.m_nParent],ptstart,spg);
	}

	if(bParent)
	{
		int size = m_pgOutput[pgarr.m_nParent].GetSize();
//		COffsetPolygon bnd_pg;
//		bnd_pg = m_pgOutput[pgarr.m_nParent][size-1];
		k = m_pgOutput[pgarr.m_nParent][size-1].SearchNearPoint(pgarr[0],0,spg);
		GetApproachTrace(pgarr,spg);
	}
	else
	{
		if(cnt_st == cnt-1)
		{
			off = COffsetSection(pts,pte);
			spg.Add(off);
			pts = pte;
			return;
		}
		pts = pgarr[cnt_st][0].start;
		off = COffsetSection(ptstart,pts);
		spg.Add(off);
		for(i=cnt_st+1; i < cnt; i++)
		{
			pte = pgarr[i][0].start;
			off = COffsetSection(pts,pte);
			k = pgarr[i-1].IsIntersection(off,int1,int2,0);
			if(k < 0)
				spg.Add(off);
			else
			{
				k = pgarr[i-1].SearchNearPoint(pgarr[i],0,spg);
				pts = pgarr[i-1][k].start;
				pte = pgarr[i][0].start;
				off = COffsetSection(pts,pte);
				spg.Add(off);
			}
			pts = pte;
		}
	}

}

int COffset::GetStartSection(COffsetPolygon& spg)
{
	int i, s=0;
	double ls, l;

	ls=pg.LenPointPoint(pg[0].start, spg[0].start);
	for(i=1; i<spg.GetSize(); i++)
	{
		l = pg.LenPointPoint(pg[0].start, spg[i].start);
		if (l < ls)
		{
			s = i;
			ls = l;
		}
	}

	return s;
}

COffsetPt COffset::ResortArray(COffsetPolygonArray& parr,COffsetPt pt)
{
	COffsetPt ptold;
	ptold = pt;
	for(int i =parr.GetSize()-1; i >= 0;i--)
		ptold = parr[i].Resort(ptold);
	return ptold;
}

COffsetPt COffset::ResortArrayZero(COffsetPolygonArray& parr,COffsetPt pt)
{
	COffsetPt ptold;
	ptold = pt;
	for(int i =0;i<parr.GetSize();i++)
		ptold = parr[i].Resort(ptold);
	return ptold;
}

void COffset::InsertRapidTrace(COffsetPt start,COffsetPolygon& spg,COffsetPolygon& ipg)
{
	COffsetSection l,l2;
	COffsetPt v,v1,v2;
	int size = ipg.GetSize();
	if(size == 0)
		return;

	l.type = 1;l.start = start;l.end=ipg[0].start;
	l2.start=start;
	for(int i = 0; i < size; i++)
	{
		TRACE("ipg.type = (%d,%d)\n",i,ipg[i].type);
		if(ipg[i].type==1)
		{
			if (ipg.JointLineLine(l, ipg[i], v, v1, v2))
			{
/*
				sspg2.CrossAdd(sspg1[i], v, v1);
				sspg2.CrossAdd(sspg1[j], v, v2);
				arrCrossCheck[i] = TRUE; arrCrossCheck[j] = TRUE;
				cntCross++;
				i++;
				break;
*/
			}
		}
		else
		{
			if (ipg.JointLineArc(l, ipg[i], v))
			{
				int cnt = spg.GetSize();
				l2.end=v;
				l2.type = 1;
				spg.Add(l2);
				l2=ipg[i];
				l2.start=v;
				spg.Add(l2);
				i++;
				for(int j = i; j < size-1; j++)
				{
					l2=ipg[j];
					spg.Add(l2);
				}
			}
		}

	}
	
}
void COffset::SetCountStart(double dia,double offlng,double totallng)
{
	m_dCutter = dia;
	m_dOffsetLen = offlng;
	double lg = totallng - dia;
	m_nStart_cnt = int(lg / offlng);
//	div_t div_result;
//	div_result = div(lg,offlng);
}



BOOL COffset::SortAndAdd(COffsetPolygon& spg,COffsetPolygon& lpg,COffsetPt ptBase)
{
	int j, s, cnt_spg,nsmall;
	BOOL rt = TRUE;
	BOOL bisland = FALSE;
	double l1, l2,smallng;
	COffsetPt pt,ptold,ptstart;
	COffsetSection off;
	BOOL bok;
	smallng = 999.;
	lpg.RemoveAll();
	if(spg.GetSize() <= 1)
	{
		lpg = spg;
		spg.RemoveAll();
		return rt;
	}
	s = GetStartSection(spg);
	TRACE("GetStartSection(spg)=%d\n", s);
	lpg.Add(spg.GetAt(s));
	ptstart = spg.GetAt(s).start;
	ptold = spg.GetAt(s).end;
	spg.RemoveAt(s);

	nsmall = s;

	while (1)
	{
		cnt_spg = spg.GetSize();
		TRACE("cnt_spg=%d\n", cnt_spg);
		bok = FALSE;
		for(j=0; j<cnt_spg; j++)
		{
			off = spg[j];
			l1 = ptold.Len(spg[j].start);
			l2 = ptold.Len(spg[j].end);
			if (l1 <= l2)
			{
				if(l1 < smallng)
				{
					smallng = l1;
					pt = spg[j].end;
					nsmall = j;
					bok = TRUE;
				}
			}
			else
			{
				if(l2 < smallng)
				{
					smallng = l2;
					pt = spg[j].start;
					nsmall = j;
					bok = TRUE;
				}
			}
			if(smallng < ZERO_OFF)
			{
				break;
			}
		}

		if(bok)
		{
			cnt_spg = spg.GetSize();
			ptold = pt;
			lpg.Add(spg.GetAt(nsmall));
			spg.RemoveAt(nsmall);
			smallng = 999.;
			if((ptstart.Len(ptold) < ZERO_OFF) || (spg.GetSize() == 0))
				break;
		}
		else
			rt = 0;
	}
	cnt_spg = spg.GetSize();
	cnt_spg = lpg.GetSize();
	return rt;
}


/*
BOOL COffset::SortAndAdd(COffsetPolygon& spg)
{
	int i, j, s, cnt_spg;
	COffsetPolygon lpg;
	BOOL rt = FALSE;
	double l1, l2;
	BOOL dir,bisland;
	bisland = FALSE;
	int islandsize = 0;
	COffsetPt pt;
	COffsetSection pt1,pt2,pt3,off,off1st;
	int k;
	BOOL u,bok,olddir;
	int cnt_lpg;
	cnt_spg = spg.GetSize();
	while (spg.GetSize()>0)
	{
		s = GetStartSection(spg);
		TRACE("GetStartSection(spg)=%d\n", s);
		off = spg.GetAt(s);
		lpg.Add(spg.GetAt(s));
		spg.RemoveAt(s);
		dir=TRUE;
		bok = FALSE;

		i=0;
		while (1)
		{
reSearch:
			cnt_spg = spg.GetSize();
			TRACE("cnt_spg=%d\n", cnt_spg);
			for(j=0; j<cnt_spg; j++)
			{
				if (dir)
				{
					off = lpg.GetAt(i);
					l1 = spg.LenPointPoint(lpg[i].end,spg[j].start);
					l2 = spg.LenPointPoint(lpg[i].end,spg[j].end);
		TRACE("lpg(%f,%f)  spg start=(%f,%f) spg end=(%f,%f)  lng1 = %f  lng2 = %f\n",lpg[i].end.x,lpg[i].end.y,spg[j].start.x,spg[j].start.y,spg[j].end.x,spg[j].end.y,l1,l2);
				}
				else
				{
					off = lpg.GetAt(i);
					l1 = spg.LenPointPoint(lpg[i].start,spg[j].start);
					l2 = spg.LenPointPoint(lpg[i].start,spg[j].end);
		TRACE("lpg(%f,%f)  spg start=(%f,%f) spg end=(%f,%f)  lng1 = %f  lng2 = %f\n",lpg[i].start.x,lpg[i].start.y,spg[j].start.x,spg[j].start.y,spg[j].end.x,spg[j].end.y,l1,l2);
				}


//				TRACE("l(%f,%f) %f=\n", l1,l2,lngsmall);
				if (l1 < 0.001)
				{
					TRACE("SortAndAdd(i,j)=(%d,%d)\n", i,j);
					off = spg.GetAt(j);
					lpg.Add(spg[j]);
					i++;
					spg.RemoveAt(j);
					olddir = dir;
					dir = TRUE;
					bok = TRUE;
					rt = TRUE;
					break;
				}
				else if (l2 < 0.001)
				{
					TRACE("SortAndAdd(i,j)=(%d,%d)\n", i,j);
					off = spg.GetAt(j);
					lpg.Add(spg[j]);
					i++;
					spg.RemoveAt(j);
					olddir = dir;
					dir = FALSE;
					bok = TRUE;
					rt = TRUE;
					break;
				}
			}
			
			k = spg.GetSize();
			if (cnt_spg==spg.GetSize())
			{
				if(cnt_spg != 0)
				{
					if(bok)
					{
						cnt_lpg = lpg.GetSize();
						off1st = lpg.GetAt(0);
						off = lpg.GetAt(cnt_lpg-1);
						l1 = (off1st.start.Len(off.start));
						l2 = (off1st.start.Len(off.end));
						if((off1st.start.Len(off.start) < 0.001))
						{
							bisland = TRUE;
							pgarr.Add(lpg);
							return rt;
						}
						else if((off1st.start.Len(off.end) < 0.001))
						{
							bisland = TRUE;
							pgarr.Add(lpg);
							return rt;
						}

//						spg.Add(off);
						lpg.RemoveAt(cnt_lpg-1);
						i--;
						dir = olddir;
						bok = FALSE;
						goto reSearch;
					}
					else
					{
						bisland = TRUE;
						pgarr.Add(lpg);
						return rt;
					}
				}
				else
				{
					bisland = TRUE;
				}

				if (lpg.GetSize() > 1)
				{
					TRACE("lpg added, size=%d\n", lpg.GetSize());
					if(bisland)
						islandsize++;
					else
						islandsize = 0;
					lpg.m_offsetnum = islandsize;

					if(islandsize > 1)
					{
						if(pgarr.GetSize() > 1)
						{
							pt1.start = pgarr[pgarr.GetSize()-1][0].start;
							pt2.start = pgarr[pgarr.GetSize()-2][0].start;
							pt3 = lpg[0];

							pt3.end = pt1.start;
							pt1.end = pt2.start;

							

							TRACE("lng size = %d\n",lpg.GetSize());
							if(pt3.Len() < pt1.Len())
								pgarr.InsertAt(pgarr.GetSize()-1,lpg);
							else
								pgarr.Add(lpg);

						}
						else
							pgarr.Add(lpg);
					}
					else
					{
						pgarr.Add(lpg);
						lpg.RemoveAll();
						i=0;
						rt = TRUE;
						break;
					}
				}
				else
				{
					TRACE("lpg adding failed, size=%d\n", lpg.GetSize());
					return rt;
				}
			}
		}
	}

	return rt;
}
*/

///////////////////////////////////////////////////////////////////////////////////////////
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////COffsetPolygon 시작
////////////////////////////////////////////////////////////
void COffsetPolygon::LineEquation(COffsetSection& l1, double& a, double& b, double& c)
{

	// v1 과 v2로 이루어진 직선의 방정식 : ax+by+c=0
/*
	double d;
	c = 1;
	d = 1/(l1.start.x*l1.end.y - l1.start.y*l1.end.x);
	a = d*l1.end.y*(-c) - d*l1.start.y*(-c);
	b = -d*l1.end.x*(-c) + d*l1.start.x*(-c);
*/

 double ax,ay,rr;

  ax = l1.start.x - l1.end.x;
  ay = l1.start.y - l1.end.y;
  rr = ax*ax+ay*ay;
  if (rr > 1e-7)
	{
    rr = 1. /sqrt(rr);
	  a = -ay * rr;
	  b = ax * rr;
	  c = (l1.end.x*l1.start.y-l1.start.x*l1.end.y)*rr;
	}

}

BOOL COffsetPolygon::IsVertexOnLinesection(COffsetSection& l1, double a, double b, double c, COffsetPt& p)
{
	double x1, x2, y1, y2;
	BOOL rt;

	if (fabs(b) > fabs(a))
	{
		x1 = (l1.start.x < l1.end.x) ? l1.start.x : l1.end.x;
		x2 = (l1.start.x < l1.end.x) ? l1.end.x : l1.start.x;
// 정확히 계산 (수정본)
// 수정전: 
		rt = (x1+ZERO_OFF < p.x && p.x < x2-ZERO_OFF) ? TRUE:FALSE;
	}
	else
	{
		y1 = (l1.start.y < l1.end.y) ? l1.start.y : l1.end.y;
		y2 = (l1.start.y < l1.end.y) ? l1.end.y : l1.start.y;
// 정확히 계산 (수정본)
// 수정전: 	
		rt = (y1+ZERO_OFF < p.y && p.y < y2-ZERO_OFF) ? TRUE:FALSE;
//		rt = (y1-ZERO_REMOVE/10 < p.y && p.y < y2+ZERO_REMOVE/10) ? TRUE:FALSE;
	}	

	return rt;
}

double COffsetPolygon::LenPointPoint(COffsetPt& p1, COffsetPt& p2)
{
	return sqrt((p1.x-p2.x)*(p1.x-p2.x)+(p1.y-p2.y)*(p1.y-p2.y));
}

BOOL COffsetPolygon::IsPolygon_In(COffsetPt pt)
{
	BOOL rt = FALSE;
	int i,size;
	size = GetSize();
	COffsetSection off;
	double a1,b1,c1,a2,b2,c2,d_1,d,d1,d2,d3;
	a2 = 0;b2=1;c2=-pt.y;
	COffsetPt v;
	div_t div_s;
	int no_int = 0;
	for(i=0;i<size;i++)
	{
		off = GetAt(i);
		switch(off.type)
		{
			case 1:
			case 2:
			{
				LineEquation(off, a1, b1, c1);
				d_1 = a1*b2-b1*a2;
				if (fabs(d_1) > ZERO_OFF)
				{
					d = 1/d_1;
					v.x = d*(-b2*c1+b1*c2);
					v.y = d*(a2*c1-a1*c2);

					d1 = v.Len(off.start);
					d2 = v.Len(off.end);
					d3 = off.Length();
					if((d3 + ZERO_OFF) >= (d1 + d2))
					{
						if(v.x <= pt.x)
							no_int++;
					}
				}
			}break;
//			case 2:
//			{
//			}break;
		}
	}
	div_s = div( no_int, 2);
	rt = div_s.rem;
	return rt;
}

int COffsetPolygon::SearchNearPoint(COffsetPt pt)
{
	int j,cnt;
	double lng = 9999;
	double lg;
	for(j=0;j<GetSize();j++)
	{
		lg = GetAt(j).start.Len(pt);
		if(lg < lng)
		{
			lng = lg;
			cnt = j;
		}
	}
	return cnt;
}
/*
	int i,j,cnt,cnt_next;
	cnt=GetSize();
	cnt_next = npg.GetSize();
	COffsetSection isec,asec;
	COffsetPt pt;
	asec.end =  GetAt(0).start;
	double lng = 9999;
	double lg;
	for(i=0;i<cnt;i++)
	{
		for(j=0;j<cnt_next;j++)
		{
			lg = GetAt(i).start.Len(npg[j].start);
			if(lg < lng)
			{
				lng = lg;
				no = i;
			}
		}
	}

	lng = GetLength();
	lg = GetLengthAt(no);
	if(lg < (lng/2))
	{ //forward
		for(i=0;i<no;i++)
		{
			asec = GetAt(i);
			apg.Add(asec);
		}
	}
	else
	{//backward
		for(i=GetSize()-1;i>=no;i--)
		{
			asec = GetAt(i);
			asec.Reverse();
			apg.Add(asec);
		}
	}
	npg.Resort(asec.end);
	pt = asec.end;
	return pt;
*/
int COffsetPolygon::SearchNearPoint(COffsetPolygon& npg,int no,COffsetPolygon& apg)
{
	int i,j,cnt,cnt_next,size;
	cnt=GetSize();
	cnt_next = npg.GetSize();
	COffsetSection asec;
	COffsetPt pti,ptb;
	double lng = 9999;
	double lg;
	for(i=no;i<cnt;i++)
	{
		for(j=0;j<cnt_next;j++)
		{
			pti = GetAt(i).start;
			ptb = npg[j].start;
			lg = GetAt(i).start.Len(npg[j].start);
			if((lg + 0.1) < lng)
			{
				lng = lg;
				size = i;
			}
		}
	}

	for(i=no;i<size;i++)
	{
		asec = GetAt(i);
		apg.Add(asec);
	}
	m_noStart = size;
	pti = GetAt(size).start;
	npg.Resort(GetAt(size).start);
	return size;
}

int COffsetPolygon::SearchNextMovementPosition(COffsetPolygon& npg,int no_st,int no,COffsetPolygon& apg,COffsetPt & pts)
{
//	apg.RemoveAll();
	int size = GetSize();
	COffsetSection off;
	off = GetAt(no_st);
	if(pts.Len(GetAt(m_noStart).start) < pts.Len(GetAt(m_noStart).end))
		off = COffsetSection(pts,GetAt(m_noStart).start);
	else
		off = COffsetSection(pts,GetAt(m_noStart).end);

	apg.Add(off);
	for(int i=m_noStart;i<no;i++)
	{
		apg.Add(GetAt(i));
	}
	pts = GetAt(no).start;
	m_noStart = no;
//	npg.Resort(GetAt(no).start);
	return no;
}
void COffsetPolygon::CrossAdd(COffsetSection& i1, COffsetPt& v, COffsetPt& v1)
{
	if (LenPointPoint(i1.start, v) > ZERO_OFF)
		Add(COffsetSection(i1.start, v));
	if (LenPointPoint(i1.end, v) > ZERO_OFF)
		Add(COffsetSection(v, i1.end));
}

void COffsetPolygon::CrossRepleace(COffsetSection& i1, COffsetPt& v, COffsetPt& v1,BOOL bStart)
{
	if(bStart)
	{
		i1.end = v-v1;
	}
	else
	{
		i1.start = v+v1;
	}
}

BOOL COffsetPolygon::JointLineLine(COffsetSection s1, COffsetSection s2, COffsetPt& v, COffsetPt& v1, COffsetPt& v2)
{
	double a1, a2, b1, b2, c1, c2, d, d_1;
	BOOL rt;
	double l1, l2;

//	LineEquation((*this)[i1], a1, b1, c1);
//	LineEquation((*this)[i2], a2, b2, c2);
	LineEquation(s1, a1, b1, c1);
	LineEquation(s2, a2, b2, c2);
//	TRACE("(a1,b1,c1)=(%f,%f,%f)\n", a1, b1, c1);
//	TRACE("(a2,b2,c2)=(%f,%f,%f)\n", a2, b2, c2);

	d_1 = a1*b2-b1*a2;
	if (fabs(d_1) > ZERO_OFF)
	{
		d = 1/d_1;
		v.x = d*(-b2*c1+b1*c2);
		v.y = d*(a2*c1-a1*c2);
//		TRACE("(d,x,y)=(%f,%f,%f)\n", d, v.x, v.y);
		rt=(IsVertexOnLinesection(s1, a1, b1, c1, v)) ? IsVertexOnLinesection(s2, a2, b2, c2, v):FALSE;
		if(!rt)
		{
			l1 = v.Len(s1.start) + v.Len(s1.end);
			l2 = s1.Length();
			if(fabs(l1-l2) < ZERO_OFF)
			{
				l1 = v.Len(s2.start) + v.Len(s2.end);
				l2 = s2.Length();
				if(fabs(l1-l2) < ZERO_OFF)
				{
					rt = TRUE;
				}
			}
		}
	}
	else
	{
		rt = FALSE;
	}

	if (rt)
	{
		// v1, v2는 각각 i1과 i2의 vector이고 길이가 ZERO_OFF*0.3 이다.

		l1 = s1.Len();
		l2 = s2.Len();
		v1 = s1.end-s1.start;
		v2 = s2.end-s2.start;
		v1.x = (v1.x/l1)*ZERO_OFF*0.3;
		v1.y = (v1.y/l1)*ZERO_OFF*0.3;
		v2.x = (v2.x/l1)*ZERO_OFF*0.3;
		v2.y = (v2.y/l1)*ZERO_OFF*0.3;
	}

	return rt;
}


BOOL COffsetPolygon::JointArcArc(COffsetSection s1, COffsetSection s2, COffsetPt& v)
{
	COffsetPt ptInt1,ptInt2;
	BOOL rt = FALSE;
	if(IsCircleCircleInt(s1,s2,ptInt1,ptInt2))
	{
		double lng1,lng2,lng11,lng21,lng12,lng22;

		lng1 = s1.Length();
		lng2 = s2.Length();
		lng11 = s1.FromStartLength(COffsetPt(ptInt1.x,ptInt1.y));
		lng21 = s2.FromStartLength(COffsetPt(ptInt1.x,ptInt1.y));
		lng12 = s1.FromStartLength(COffsetPt(ptInt2.x,ptInt2.y));
		lng22 = s2.FromStartLength(COffsetPt(ptInt2.x,ptInt2.y));

/*
		if(s1.IsPtOnArc(ptInt1) && (s1.IsPtOnArc(ptInt2)))
		{
			if((lng1 >= lng11+ZERO_OFF) && (lng2 >= lng21+ZERO_REMOVE))
			{
				if((lng11 > ZERO_REMOVE) || (lng21 > ZERO_REMOVE))
				{
					v.x = ptInt1.x; v.y = ptInt1.y; rt=TRUE;
				}
			}
		}
		else if(s2.IsPtOnArc(ptInt1) && (s2.IsPtOnArc(ptInt2)))
		{
			if((lng1 >= lng12+ZERO_OFF) && (lng2 >= lng22+ZERO_OFF))
			{
				if((lng12 > ZERO_REMOVE) || (lng22 > ZERO_REMOVE))
				{
					v.x = ptInt2.x; v.y = ptInt2.y; rt=TRUE;
				}
			}
		}
*/
		if((lng1 >= lng11+ZERO_OFF) && (lng2 >= lng21+ZERO_REMOVE))
		{
			if((lng11 > ZERO_REMOVE) || (lng21 > ZERO_REMOVE))
			{
				v.x = ptInt1.x; v.y = ptInt1.y; rt=TRUE;
			}
		}
		else if((lng1 >= lng12+ZERO_OFF) && (lng2 >= lng22+ZERO_OFF))
		{
			if((lng12 > ZERO_REMOVE) || (lng22 > ZERO_REMOVE))
			{
				v.x = ptInt2.x; v.y = ptInt2.y; rt=TRUE;
			}
		}
		else
		{
			if(s1.end.Len(ptInt1) < s1.end.Len(ptInt2))
			{	
				v.x = ptInt1.x;
				v.y = ptInt1.y;
			}
			else
			{
				v.x = ptInt2.x;
				v.y = ptInt2.y;
			}
		}
	}
	return rt;
}
BOOL COffsetPolygon::JointArcCircle(COffsetSection s1, COffsetSection s2, COffsetPt& v)
{
	COffsetPt ptInt1,ptInt2;
	BOOL rt = FALSE;
	if(IsCircleCircleInt(s1,s2,ptInt1,ptInt2))
	{
		double lng1,lng2,lng11,lng21,lng12,lng22;

		lng1 = s1.Length();
		lng2 = 2 * PI * s2.radius;
		lng11 = s1.FromStartLength(COffsetPt(ptInt1.x,ptInt1.y));
		lng21 = s2.FromStartLength(COffsetPt(ptInt1.x,ptInt1.y));
		lng12 = s1.FromStartLength(COffsetPt(ptInt2.x,ptInt2.y));
		lng22 = s2.FromStartLength(COffsetPt(ptInt2.x,ptInt2.y));

		if((lng1 >= lng11+ZERO_OFF) && (lng2 >= lng21+ZERO_OFF))
		{
			if((lng11 > ZERO_REMOVE) || (lng21 > ZERO_REMOVE))
			{
				v.x = ptInt1.x; v.y = ptInt1.y; rt=TRUE;
			}
		}
		else if((lng1 >= lng12+ZERO_OFF) && (lng2 >= lng22+ZERO_OFF))
		{
			if((lng12 > ZERO_REMOVE) || (lng22 > ZERO_REMOVE))
			{
				v.x = ptInt2.x; v.y = ptInt2.y; rt=TRUE;
			}
		}
	}
	return rt;
}


void COffsetPolygon::EqToPara(double sa,double sb,double sc,COffsetPt& lxy, COffsetPt& lfg)
{
  double sector,root;

  root = (sa*sa)+(sb*sb);
  root = 1.0/root;
  sector=-sc*root;
  root=sqrt(root);
  lxy.x = sa*sector;
  lxy.y = sb*sector;
  lfg.x = sb*root;
  lfg.y = -sa*root;
}

void COffsetPolygon::GetReverseExtraction(COffsetPolygon & apg,int cnt)
{
	COffsetSection s;
	for(int i = GetSize()-1; i >= cnt; i--)
	{
		s =GetAt(i);
		s.Reverse();
		apg.Add(s);
	}
}

void COffsetPolygon::GetExtraction(COffsetPolygon & apg,int cnt)
{
	for(int i = 0; i <= cnt; i++)
	{
		apg.Add(GetAt(i));
	}
}

double COffsetPolygon::GetLength()
{
	double lng = 0;
	for(int i = 0; i < GetSize(); i++)
	{
		lng += GetAt(i).Length();
	}
	return lng;
}

double COffsetPolygon::GetLengthAt(int cnt)
{
	double lng = 0;
	for(int i = 0; i < cnt; i++)
	{
		lng += GetAt(i).Length();
	}
	return lng;
}

BOOL COffsetPolygon::GetLineCircleIntersection(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2)
{
	BOOL rt=FALSE;
	double a1, b1, c1;


	COffsetPt lxy,lfg;
  double fsq,gsq,fgsq,fygx,fxgy,fginv;
	double xj0,yj0,root,t1,t2;

	LineEquation(i1, a1, b1, c1);
  EqToPara(a1,b1,c1,lxy,lfg);
  fsq = lfg.x*lfg.x;
  gsq = lfg.y*lfg.y;					 
  fgsq = fsq + gsq;
  if(fgsq<ZERO_OFF) 
		return FALSE;
	else
	{
		xj0 = i2.center.x - lxy.x;
		yj0 = i2.center.y - lxy.y;
		fygx = lfg.x*yj0 - lfg.y*xj0;
		root = (i2.radius * i2.radius) * fgsq - fygx*fygx;
		if(root< -ZERO_OFF) 
			return FALSE; 
		else
		{
			rt = TRUE;
			fxgy = lfg.x * xj0 + lfg.y * yj0;
			if(root<ZERO_OFF)
			{
			  t1 = fxgy/fgsq;
				v1.x = lxy.x + lfg.x * t1;
				v1.y = lxy.y + lfg.y * t1;
			}
			else
			{
				root = sqrt(root);
				fginv = 1.0/fgsq;
				t1 = (fxgy - root)*fginv;
				t2 = (fxgy + root)*fginv;
				v1.x = lxy.x + lfg.x * t1;
				v1.y = lxy.y + lfg.y * t1;
				v2.x = lxy.x + lfg.x * t2;
				v2.y = lxy.y + lfg.y * t2;
			}
		}
	}

	
	return rt;
}

COffsetPt COffsetPolygon::Resort(COffsetPt pt)
{
	int i,no,cnt;
	double lng,mlng;
	mlng = 999.;
	COffsetSection off;
	COffsetPolygon offpg,pg;
	cnt = GetSize();
	for(i =0;i<cnt;i++)
	{
		lng = pt.Len(GetAt(i).start);
		if((lng + 0.005) < mlng)
		{
			off = GetAt(i);
			mlng = lng;
			no = i;
		}
	}
	for(i =0;i<no;i++)
	{
		off = GetAt(0);
		RemoveAt(0);
		Add(off);
	}
	cnt = GetSize();
	return GetAt(GetSize()-1).end;
}

BOOL COffsetPolygon::IsCircleCircleInt(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2)
{
	BOOL rt = FALSE;
	double rksq,rlsq,xlk,ylk,distsq,distinv;
  double root,delrsq,sumrsq,scl,xfac,yfac;
	double c1x,c1y,c2x,c2y,c1r,c2r;

	c1x = i1.center.x;
	c1y = i1.center.y;
	c2x = i2.center.x;
	c2y = i2.center.y;
	c1r = i1.radius;
	c2r = i2.radius;

  rksq = c1r*c1r;
  rlsq = c2r*c2r;
  xlk  = c2x - c1x;
  ylk  = c2y - c1y;
  distsq = (xlk*xlk) + (ylk*ylk);
  if (distsq<ZERO_OFF) 
	{
		return FALSE;
	}
  else
	{
		delrsq = rlsq - rksq;
		sumrsq = rksq + rlsq;
		root   = 2.0*sumrsq*distsq - (distsq*distsq) - (delrsq*delrsq);
		double zz1 = i1.center.Len(i2.center);
		double zz = zz1 - (c1r + c2r);
		if(zz > ZERO_OFF)
		{
			 return FALSE;
		 }  
		 zz = fabs(c1r-c2r);
		 zz1 = zz - zz1;
		 if(zz1 > ZERO_OFF)
		 {
			 return FALSE;
		}
		else
		{
			rt = TRUE;
			distinv = 0.5/distsq;
			scl	 = 0.5 - delrsq*distinv;
			v1.x	= xlk*scl + c1x;
			v1.y	= ylk*scl + c1y;
			if(root<ZERO_OFF)
			{
				v2 = v1;
			}
			else
			{
				root = distinv*sqrt(root);
				xfac = xlk*root;
				yfac = ylk*root;
				v2.x = v1.x + yfac;
				v2.y = v1.y - xfac;
				v1.x = v1.x - yfac;
				v1.y = v1.y + xfac;
			} // of root<tol 
		} // of root<-tol 
	} // of dist<tol 
	return rt;
}


BOOL COffsetPolygon::IsLineArcInt(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2)
{
	BOOL bt1, bt2;
	rt1=rt2=FALSE;
	COffsetPt ptstart;

	bt1 = i1.IsPtInLine(v1);
	bt2 = i1.IsPtInLine(v2);

	double lng1,lng2,lng3;
	if(bt1)
	{
		rt1 = bt1;
		lng1 = i2.Length();
		lng2 = i2.LengthBetween(v1);
		if(lng2 >= 0)
		{
			if(lng2 < ZERO_REMOVE)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt1 = FALSE;
		}
		else
			rt1 = FALSE;

		if(rt1)
		{
			lng3 = fabs(lng1-lng2);
			if(lng3 > ZERO_OFF)
				rt1 = TRUE;
			else
				rt1 = FALSE;
		}
	}

	if(bt2)
	{
		rt2 = bt2;
		lng1 = i2.Length();
		lng2 = i2.LengthBetween(v2);
		if(lng2 >= 0)
		{
			if(lng2 < ZERO_OFF)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt2 = FALSE;
		}
		else
			rt2 = FALSE;

		if(rt2)
		{
			lng3 = fabs(lng1-lng2);
			if(lng3 > ZERO_OFF)
				rt2 = TRUE;
			else
				rt2 = FALSE;
		}
	}
	return (rt1||rt2);
}

int COffsetPolygon::IsIntersection(COffsetSection& i1,COffsetPt & v1,COffsetPt & v2,int cnt_start)
{
	int rt,rt1,rt2,i;
	rt = -1;
	COffsetSection i2;
	COffsetPt v;
	if(i1.type == 1)
	{
		for(i=cnt_start;i<GetSize();i++)
		{
			i2 = GetAt(i);
			if(i2.type == 1)
			{
			  if(JointLineLine(i1,i2, v, v1, v2))
				{
					if((v.Len(i1.start) > ZERO_REMOVE) && (v.Len(i1.end) > ZERO_REMOVE))
					{
						v1=v2=v;
						rt = i;
						break;
					}
				}
			}
			else
			{
				if (GetLineCircleIntersection(i1, i2, v1, v2))
				{
					IsLineArcInt(i1, i2, v1, v2, rt1, rt2);
					if(rt1 && rt2)
					{
						rt = i;
						break;
					}
					else if(rt1)
					{
						if((v1.Len(i1.start) > ZERO_REMOVE) && (v1.Len(i1.end) > ZERO_REMOVE))
						{
							rt = i;
							v2=v1;
							break;
						}
					}
					else if(rt2)
					{
						if((v2.Len(i1.start) > ZERO_REMOVE) && (v2.Len(i1.end) > ZERO_REMOVE))
						{
							rt = i;
							v1=v2;
							break;
						}
					}
				}
			}
		}
	}
	return rt;
}

BOOL COffsetPolygon::IsIntLineArc(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2)
{
	BOOL bt1, bt2;
	rt1=rt2=FALSE;
	COffsetPt ptstart;

	bt1 = i1.IsPtInLine(v1);
	bt2 = i1.IsPtInLine(v2);

	double lng1,lng2;
	if(bt1)
	{
		rt1 = bt1;
		lng1 = i2.Length();
		lng2 = i2.LengthBetween(v1);
		if(lng2 >= 0)
		{
			if(lng2 < ZERO_REMOVE)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt1 = FALSE;
		}
		else
			rt1 = FALSE;

		if(rt1)
		{
			if((lng1 - lng2) >= 0)
				rt1 = TRUE;
			else
				rt1 = FALSE;
		}
	}

	if(bt2)
	{
		rt2 = bt2;
		lng1 = i2.Length();
		lng2 = i2.LengthBetween(v2);
		if(lng2 >= 0)
		{
			if(lng2 < ZERO_OFF)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt2 = FALSE;
		}
		else
			rt2 = FALSE;

		if(rt2)
		{
			if((lng1 - lng2) >= 0)
				rt2 = TRUE;
			else
				rt2 = FALSE;
		}
	}
	return (rt1||rt2);
}

BOOL COffsetPolygon::IsLineCircleInt(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2)
{
	rt1=rt2=FALSE;
	COffsetPt ptstart;

	rt1 = i1.IsPtInLine(v1);
	rt2 = i1.IsPtInLine(v2);

/*
	if(bt1)
	{
		lng1 = i1.Len();
		lng2 = i1.start.Len(v1);
		lng3 = i1.end.Len(v1);
		lng = fabs(lng1 - (lng2 + lng3));
			
		if(lng < ZERO_OFF * 10)
		{
			if(lng2 > lng3)
				lng = fabs(lng1 - lng2);
			else
				lng = fabs(lng1 - lng3);
			rt1 = TRUE;
		}

		lng1 = i2.Length();
		if(i2.dir == 1)
		{
			ptstart = i2.start;
			i2.start = v1;
			lng2 = i2.Length();
			i2.start = ptstart;
			if(lng2 < ZERO_OFF * 10)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt1 = FALSE;
		}
		else
		{
			ptstart = i2.end;
			i2.end = v1;
			lng2 = i2.Length();
			i2.end = ptstart;
			if(lng2 < ZERO_OFF * 10)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt1 = FALSE;
		}
		if(rt1)
		{
			lng3 = fabs(lng1-lng2);
			if((lng > ZERO_OFF * 10) || (lng3 > ZERO_OFF * 10))
				rt1 = TRUE;
			else
				rt1 = FALSE;
		}
	}

	if(bt2)
	{
		lng1 = i1.Len();
		lng2 = i1.start.Len(v2);
		lng3 = i1.end.Len(v2);
		lng = fabs(lng1 - (lng2 + lng3));

		if(lng < ZERO_OFF * 10)
		{
			if(lng2 > lng3)
				lng = fabs(lng1 - lng2);
			else
				lng = fabs(lng1 - lng3);
			rt2 = TRUE;
		}

		lng1 = i2.Length();
		if(i2.dir == 1)
		{
			ptstart = i2.start;
			i2.start = v2;
			lng2 = i2.Length();
			i2.start = ptstart;
			if(lng2 < ZERO_OFF * 10)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt2 = FALSE;
		}
		else
		{
			ptstart = i2.end;
			i2.end = v2;
			lng2 = i2.Length();
			i2.end = ptstart;
			if(lng2 < ZERO_OFF * 10)
				lng2 = lng1;
			else if(lng2 > lng1)
				rt2 = FALSE;
		}
		if(rt2)
		{
			lng3 = fabs(lng1-lng2);
			if((lng > ZERO_OFF * 10) || (lng3 > ZERO_OFF * 10))
				rt2 = TRUE;
			else
				rt2 = FALSE;
		}
	}
*/
	return (rt1||rt2);
}
BOOL COffsetPolygon::IsLineArcIntersection(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2)
{ // split하기 위해 교점 거리로 계산 한다.

//2011/4/19 수정	
	BOOL bt1, bt2;
	double lng1,lng2;
	rt1=rt2=FALSE;

	bt1 = i1.IsPtOnLine(v1);
	bt2 = i1.IsPtOnLine(v2);
	lng1 = i2.Length();
	if (bt1)
	{
		lng2 = i2.LengthBetween(v1);
		if(lng2 < 0)
			rt1=FALSE;
		else if(lng2 <= lng1)
			rt1 = TRUE;
	}
	if (bt2)
	{
		lng2 = i2.LengthBetween(v2);
		if(lng2 < 0)
			rt2=FALSE;
		else if(lng2 <= lng1)
			rt2 = TRUE;
	}
/*
	BOOL bt1, bt2;
	double sa, ea, tmp, ang1, ang2;
	rt1=rt2=FALSE;

	bt1 = i1.IsPtOnLine(v1);
	bt2 = i1.IsPtOnLine(v2);
	if (bt1 || bt2)
	{
		sa = COffset::GetAngle(i2.center.x, i2.center.y, i2.start.x, i2.start.y);
		ea = COffset::GetAngle(i2.center.x, i2.center.y, i2.end.x, i2.end.y);
		if (!i2.dir)
		{
			tmp=sa; sa=ea; ea=tmp;
		}
		ang1 = COffset::GetAngle(i2.center.x, i2.center.y, v1.x, v1.y);
		ang2 = COffset::GetAngle(i2.center.x, i2.center.y, v2.x, v2.y);
//			TRACE("(sa < ea)=%d, (sa,ang1,ang2,ea)=(%f,%f,%f,%f)\n\n", sa<ea, sa, ang1, ang2, ea);

		if (sa>0 && ea<0)
		{
			ea += (2*PI);
			if (ang1<0)	ang1 += (2*PI);
			if (ang2<0)	ang2 += (2*PI);
		}

		if (bt1 && sa+ZERO_OFF < ang1 && ang1 < ea-ZERO_OFF)
			rt1=TRUE;
		if (bt2 && sa+ZERO_OFF < ang2 && ang2 < ea-ZERO_OFF)
			rt2=TRUE;
	}
*/
/*
	if (i2.center.x == 0.55 && i2.center.y==0.5)
		TRACE("문제의 아크: (bt1,bt2)=(%d,%d)\n", bt1,bt2);
*/
	return (rt1||rt2);
}

BOOL COffsetPolygon::IsValidLineArcIntersection(COffsetSection& i1, COffsetSection& i2, COffsetPt& v1, COffsetPt& v2, BOOL& rt1, BOOL& rt2)
{ // split하기 위해 교점 거리로 계산 한다.

//		TRACE("JointLineArc(%d,%d): d>0 : bt1(%f,%f)=%d : bt2(%f,%f)=%d\n", i1, i2, X1, Y1, bt1, X2, Y2, bt2);
	BOOL bt1, bt2;
	double lng1,lng2;
	rt1=rt2=FALSE;

	bt1 = i1.IsPtOnLine(v1);
	bt2 = i1.IsPtOnLine(v2);
	lng1 = i2.Length();
	if (bt1)
	{
		lng2 = i2.LengthBetween(v1);
		if(lng2 < 0)
			rt1 = FALSE;
		else if(lng2 <= lng1)
			rt1 = TRUE;
	}
	if (bt2)
	{
		lng2 = i2.LengthBetween(v2);
		if(lng2 < 0)
			rt2 = FALSE;
		else if(lng2 <= lng1)
			rt2 = TRUE;
	}
/*
	if (bt1 || bt2)
	{
		sa = COffset::GetAngle(i2.center.x, i2.center.y, i2.start.x, i2.start.y);
		ea = COffset::GetAngle(i2.center.x, i2.center.y, i2.end.x, i2.end.y);
		if (!i2.dir)
		{
			tmp=sa; sa=ea; ea=tmp;
		}
		ang1 = COffset::GetAngle(i2.center.x, i2.center.y, v1.x, v1.y);
		ang2 = COffset::GetAngle(i2.center.x, i2.center.y, v2.x, v2.y);
//			TRACE("(sa < ea)=%d, (sa,ang1,ang2,ea)=(%f,%f,%f,%f)\n\n", sa<ea, sa, ang1, ang2, ea);

		if (sa>0 && ea<0)
		{
			ea += (2*PI);
			if (ang1<0)	ang1 += (2*PI);
			if (ang2<0)	ang2 += (2*PI);
		}

		if (bt1 && sa+ZERO_OFF < ang1 && ang1 < ea-ZERO_OFF)
			rt1=TRUE;
		if (bt2 && sa+ZERO_OFF < ang2 && ang2 < ea-ZERO_OFF)
			rt2=TRUE;
	}
*/
/*
	if (i2.center.x == 0.55 && i2.center.y==0.5)
		TRACE("문제의 아크: (bt1,bt2)=(%d,%d)\n", bt1,bt2);
*/
	return (rt1||rt2);
}

BOOL COffsetPolygon::JointLineArc(COffsetSection s1, COffsetSection s2, COffsetPt& v,BOOL bRevers)
{
	BOOL rt=FALSE, rt1=FALSE, rt2=FALSE;
	COffsetPt v1, v2;

	if (GetLineCircleIntersection(s1, s2, v1, v2))
	{
		IsLineArcInt(s1, s2, v1, v2, rt1, rt2);
		if (rt1)
		{	v=v1; rt=TRUE; }
		else if (rt2)
		{	v=v2; rt=TRUE; }
		else
		{
			double l1,l2,tl1,tl2;
			if(bRevers)
			{
				l1 = s1.start.Len(v1);
				l2 = s2.end.Len(v1);
				tl1 = l1 + l2;
				l1 = s1.start.Len(v2);
				l2 = s2.end.Len(v2);
				tl2 = l1 + l2;
			}
			else
			{
				l1 = s1.end.Len(v1);
				l2 = s2.start.Len(v1);
				tl1 = l1 + l2;
				l1 = s1.end.Len(v2);
				l2 = s2.start.Len(v2);
				tl2 = l1 + l2;
			}
			if(tl1 < tl2)
				v = v1;
			else
				v = v2;
		}
	}
	return rt;
}


/*
BOOL COffsetPolygon::JointLineArc(COffsetSection s1, COffsetSection s2, COffsetPt& v)
{
	BOOL rt=FALSE, rt1=FALSE, rt2=FALSE;
	COffsetPt v1, v2;

	if (GetLineCircleIntersection(s1, s2, v1, v2))
	{
		IsLineArcInt(s1, s2, v1, v2, rt1, rt2);
		if (rt1)
		{	v=v1; rt=TRUE; }
		else if (rt2)
		{	v=v2; rt=TRUE; }
	}

	return rt;
}
*/

BOOL COffsetPolygon::GetLineArcInt(COffsetSection s1, COffsetSection s2, COffsetPt& v)
{
	BOOL rt=FALSE, rt1=FALSE, rt2=FALSE;
	COffsetPt v1, v2;

	if (GetLineCircleIntersection(s1, s2, v1, v2))
	{
		IsIntLineArc(s1, s2, v1, v2, rt1, rt2);
		if (rt1)
		{	v=v1; rt=TRUE; }
		else if (rt2)
		{	v=v2; rt=TRUE; }
	}

	return rt;
}

BOOL COffsetPolygon::JointLineCircle(COffsetSection s1, COffsetSection s2, COffsetPt& v)
{
	BOOL rt=FALSE, rt1=FALSE, rt2=FALSE;
	COffsetPt v1, v2;

	if(GetLineCircleIntersection(s1, s2, v1, v2))
	{
		IsLineCircleInt(s1, s2, v1, v2, rt1, rt2);
		if (rt1)
		{	v=v1; rt=TRUE; }
		else if (rt2)
		{	v=v2; rt=TRUE; }
	}

	return rt;
}

// 선분 과 선분간의 거리가 오프셋 거리보다 큰지를 계산
BOOL COffsetPolygon::IsValidLinesectionToLinesection(COffsetSection& l1, COffsetSection& l2, double offsetlen)
{
	BOOL b1,b2;
	BOOL b3,b4;
	
	b1=IsValidPointToLinesection(l1,l2.start,offsetlen);
	b2=IsValidPointToLinesection(l1,l2.end,offsetlen);
	b3=IsValidPointToLinesection(l2,l1.start,offsetlen);
	b4=IsValidPointToLinesection(l2,l1.end,offsetlen);
	
	if (b1&&b2&&b3&&b4)
		return TRUE;
	
	return FALSE;
}

// 점과 선분간의 거리가 오프셋 거리보다 큰지를 계산
BOOL COffsetPolygon::IsValidPointToLinesection(COffsetSection& i1, COffsetPt& p, double offsetlen)
{
	double a, b, c, len, len1, len2, t, u;
	COffsetPt vertexonline;
	BOOL rt;

	LineEquation(i1, a, b, c);
	t = a*p.x+b*p.y+c;
	u = a*a+b*b;
	// 직교점
	vertexonline.x = p.x - a*t/u;
	vertexonline.y = p.y - b*t/u;
	if (IsVertexOnLinesection(i1,a,b,c,vertexonline))
	{
		COffsetPt v1, v2;
		v1 = i1.end-vertexonline;
		v2 = p-vertexonline;
		len = fabs(t)/sqrt(u);
//		len = LenPointPoint(vertexonline, p);
//		len = (v1.x*v2.y-v1.y*v2.x > 0) ? fabs(t)/sqrt(u):-1;
	}
	else
	{
		// 점((*this)[i1])과 점(p) 간의 거리
		len1 = LenPointPoint(i1.start,p);
		// 점((*this)[i2])과 점(p) 간의 거리
		len2 = LenPointPoint(i1.end,p);
	
		len = (len1<len2)? len1:len2;
	}

/*
	if (len<0.01 || len+ZERO_OFF > offsetlen)
	{
		TRACE("IsValidPointToLinesection, len=%f\n", len);
		return TRUE;
	}
*/

	rt = (len+ZERO_OFF*1000 > offsetlen);
	if (!rt)
	{
		TRACE("IsValidPointToLinesection = FALSE\n");
	}

	return rt;
}

// 점과 ARC간의 거리가 오프셋 거리보다 큰지를 계산
BOOL COffsetPolygon::IsValidPointToArcsection(COffsetSection& i1, COffsetPt& p, double offsetlen)
{
	BOOL rt=TRUE;
	double sa, ea, tmp, ang,ba,ba1;
	double l = LenPointPoint(i1.center, p);
	if (l < (i1.radius+offsetlen-ZERO_OFF*100))
	{
		sa = COffset::GetAngle(i1.center.x, i1.center.y, i1.start.x, i1.start.y);
		ea = COffset::GetAngle(i1.center.x, i1.center.y, i1.end.x, i1.end.y);
		if (!i1.dir)
		{
			tmp=sa; sa=ea; ea=tmp;
		}
		ang = COffset::GetAngle(i1.center.x, i1.center.y, p.x, p.y);
		ba = i1.BetweenAng(sa,ea);
		ba1 = i1.BetweenAng(sa,ang);
		if(ba > ba1)
		{
			if (l > (i1.radius-offsetlen+(ZERO_OFF*100)))
			{
				rt=FALSE;
				TRACE("IsValidPointToArcsection : l=%f, r=%f, offsetlen=%f, p(%f,%f), c(%f,%f), ang(%f,%f,%f), end(%f,%f)\n", l, i1.radius, offsetlen, p.x, p.y, i1.center.x, i1.center.y, sa, ang, ea, i1.end.x, i1.end.y);
			}
		}
/*
		if (sa>0 && ea<0)
		{
			ea += (2*PI);
			if (ang<0)	ang += (2*PI);
		}
		if (sa+ZERO_REMOVE < ang && ang < ea-ZERO_REMOVE)
		{
			if (l > i1.radius-offsetlen+ZERO_REMOVE)
			{
				rt=FALSE;
				TRACE("IsValidPointToArcsection : l=%f, r=%f, offsetlen=%f, p(%f,%f), c(%f,%f), ang(%f,%f,%f), end(%f,%f)\n", l, i1.radius, offsetlen, p.x, p.y, i1.center.x, i1.center.y, sa, ang, ea, i1.end.x, i1.end.y);
			}
		}
*/		
	}
	
	return rt;
}

// 선분 과 ARC간의 거리가 오프셋 거리보다 큰지를 계산
BOOL COffsetPolygon::IsValidLinesectionToArcsection(COffsetSection& i1, COffsetSection& i2, double offsetlen)
{
	BOOL rt=TRUE, rt1, rt2, rt3;
	COffsetPt v1, v2;
	double a, b, c, t, u;
	COffsetPt vertexonline;
	
//	TRACE("(i1.type, i2.type)=(%d,%d)\n", i1.type, i2.type);

	if (GetLineCircleIntersection(i1, i2, v1, v2))
	{
		if (IsValidLineArcIntersection(i1, i2, v1, v2, rt1, rt2))
		{
			rt=FALSE;
		}
		else
		{

			rt1=IsValidPointToLinesection(i1, i2.start, offsetlen);
			rt2=IsValidPointToLinesection(i1, i2.end, offsetlen);
			rt=(rt1&&rt2);
//			if (!rt)
//				TRACE("i2.center(x,y)=(%f,%f),%d\n", i2.center.x, i2.center.y, i2.type);

			if (rt)
			{
				rt1=IsValidPointToArcsection(i2, i1.start, offsetlen);
				rt2=IsValidPointToArcsection(i2, i1.end, offsetlen);
				rt=(rt1&&rt2);
//				TRACE("IsValidPointToArcsection=%d\n",rt);
			}

		}
	}
	else
	{
		LineEquation(i1, a, b, c);
		t = a*i2.center.x+b*i2.center.y+c;
		u = a*a+b*b;
		// 직교점
		vertexonline.x = i2.center.x - a*t/u;
		vertexonline.y = i2.center.y - b*t/u;
		if (LenPointPoint(vertexonline, i2.center)<(offsetlen+i2.radius))
		{
			rt1=IsValidPointToLinesection(i1, i2.start, offsetlen);
			rt2=IsValidPointToLinesection(i1, i2.end, offsetlen);
			rt=(rt1&&rt2);
			if (!rt)
			{
				TRACE("i2.center(x,y)=(%f,%f), i1(rt1,rt2)=(%d,%d)\n", i2.center.x, i2.center.y, rt1, rt2);
			}

			if (rt)
			{
				rt1=IsValidPointToArcsection(i2, i1.start, offsetlen);
				rt2=IsValidPointToArcsection(i2, i1.end, offsetlen);
				if (i1.IsPtOnLine(vertexonline))
					rt3=IsValidPointToArcsection(i2, vertexonline, offsetlen);
				else
					rt3=TRUE;
				rt=(rt1&&rt2&&rt3);
				TRACE("IsValidPointToArcsection=%d, (%d,%d,%d), i1(%f,%f,%f,%f)\n",rt, rt1, rt2, rt3, i1.start.x, i1.start.y, i1.end.x, i1.end.y);
			}
		}
	}

	return rt;
}

BOOL COffsetPolygon::IsValidArcPoints(COffsetSection& i1, COffsetSection& i2, double offsetlen)
{
	double l[4];
	BOOL rt1, rt2;

	l[0] = LenPointPoint(i1.start, i2.start);
	l[1] = LenPointPoint(i1.start, i2.end);
	l[2] = LenPointPoint(i1.end, i2.start);
	l[3] = LenPointPoint(i1.end, i2.end);
	for (int i=0; i<4; i++)
	{
		if (l[i]+ZERO_REMOVE<offsetlen)
			return FALSE;
	}

	rt1=IsValidPointToArcsection(i1, i2.start, offsetlen);
	rt2=IsValidPointToArcsection(i1, i2.end, offsetlen);
	if (!(rt1&&rt2))
		return FALSE;


	COffsetPolygon tpg;
	COffsetPt v;
	tpg.Add(i1); tpg.Add(i2);
	if (tpg.JointArcArc(0, 1, v))
		return FALSE;

	return TRUE;
}

// ARC 와 ARC간의 거리가 오프셋 거리보다 큰지를 계산
BOOL COffsetPolygon::IsValidArcsectionToArcsection(COffsetSection& i1, COffsetSection& i2, double offsetlen)
{
	BOOL rt=TRUE, rt1, rt2;
	double cl;
	cl=i2.Length();

	cl=LenPointPoint(i1.center, i2.center);
	COffsetSection cs(1);
	COffsetPt v1, v2;


//	TRACE("IsValidArcsectionToArcsection i1 rad %f, i2 rad%f\n", i1.radius,i2.radius);
	if (cl > i1.radius+i2.radius) // 외무접
	{
		if (cl < i1.radius+i2.radius+offsetlen-ZERO_OFF)
		{
			if (!IsValidArcPoints(i1, i2, offsetlen))
				return FALSE;
			cs.start=i1.center; cs.end=i2.center;
			GetLineCircleIntersection(cs, i2, v1, v2);
			if (IsLineArcIntersection(cs, i2, v1, v2, rt1, rt2))
			{
/*
				if(rt1)
				{  // 교점에서 중심점까지 거리가 작으면 FALSE
					lng = i1.center.Len(v1);
					if(lng < (i1.radius+offsetlen-ZERO_REMOVE))
						return FALSE;
				}
				if(rt2)
				{
					lng = i1.center.Len(v2);
					if(lng < (i1.radius+offsetlen-ZERO_REMOVE))
						return FALSE;
				}
*/
				GetLineCircleIntersection(cs, i1, v1, v2);
				if(IsValidLineArcIntersection(cs, i1, v1, v2, rt1, rt2))
					return FALSE;
			}

			cs.start=i1.center; cs.end=i2.start;
			GetLineCircleIntersection(cs, i1, v1, v2);
			if (IsLineArcIntersection(cs, i1, v1, v2, rt1, rt2))
			{
				if (rt1)
				{
					if (LenPointPoint(i2.start, v1)+ZERO_REMOVE<offsetlen)
						return FALSE;
/*
					lng = i1.center.Len(v1);
					if(lng < i1.center.Len(v2))
					{
						if(lng < (i1.radius+offsetlen-ZERO_REMOVE))
							return FALSE;
					}
*/
				}
				if (rt2)
				{
					if (LenPointPoint(i2.start, v2)+ZERO_REMOVE<offsetlen)	
						return FALSE;
/*
					lng = i1.center.Len(v2);
					if(lng < i1.center.Len(v1))
					{
						if(lng < (i1.radius+offsetlen-ZERO_REMOVE))
							return FALSE;
					}
*/
				}
			}
			cs.start=i1.center; cs.end=i2.end;
			GetLineCircleIntersection(cs, i1, v1, v2);
			if (IsLineArcIntersection(cs, i1, v1, v2, rt1, rt2))
			{
				if (rt1)
					if (LenPointPoint(i2.end, v1)+ZERO_REMOVE<offsetlen)	return FALSE;
				if (rt2)
					if (LenPointPoint(i2.end, v2)+ZERO_REMOVE<offsetlen)	return FALSE;
			}
		}
	}
	else if (cl < fabs(i1.radius-i2.radius)) // 내무접
	{
		if (cl > fabs(i1.radius-i2.radius)-offsetlen)
		{
			if (!IsValidArcPoints(i1, i2, offsetlen))
				return FALSE;
		}
	}
	else // 접
	{
		if (!IsValidArcPoints(i1, i2, offsetlen))
			return FALSE;
		cs.start=i1.center; cs.end=i2.start;
		GetLineCircleIntersection(cs, i1, v1, v2);
		if (IsLineArcIntersection(cs, i1, v1, v2, rt1, rt2))
		{
			if (rt1)
				if (LenPointPoint(i2.start, v1)+ZERO_OFF<offsetlen)	return FALSE;
			if (rt2)
				if (LenPointPoint(i2.start, v2)+ZERO_OFF<offsetlen)	return FALSE;
		}
		cs.start=i1.center; cs.end=i2.end;
		GetLineCircleIntersection(cs, i1, v1, v2);
		if (IsLineArcIntersection(cs, i1, v1, v2, rt1, rt2))
		{
			double ll =i2.end.Len(v1);
			double ll2 = LenPointPoint(i2.end, v1);
			if (rt1)
				if (LenPointPoint(i2.end, v1)+ZERO_REMOVE<offsetlen)	return FALSE;
			if (rt2)
				if (LenPointPoint(i2.end, v2)+ZERO_REMOVE<offsetlen)	return FALSE;
		}

		double lng1,lng2;
		COffsetPt ptstart;
		if(IsCircleCircleInt(i1,i2,v1,v2))
		{
			lng1 = i2.Length();
			lng2 = i2.LengthBetween(v1);
			if(lng2 < 0)
				return TRUE;
			if(lng2 < lng1)
			{
				lng1 = i1.Length();
				lng2 = i1.LengthBetween(v1);
				if(lng2 < lng1)
					return FALSE;
			}
			lng1 = i2.Length();
			lng2 = i2.LengthBetween(v2);
			if(lng2 < 0)
				return TRUE;
			if(lng2 < lng1)
			{
				lng1 = i1.Length();
				lng2 = i1.LengthBetween(v2);
				if(lng2 < lng1)
					return FALSE;
			}

		}

	}

	return rt;
}

///////////////////////////////////////////////////////////////////////////////////////////
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////COffset 시작
////////////////////////////////////////////////////////////

double COffsetSection::GetAngle(double x1,double y1,double x2,double y2)
{
	double  Zx,Zy,vec,angle;
	angle = 0;

   Zx = x2 - x1;
   Zy = y2 - y1;
   if (Zx != 0)
     {
	     vec = atan(Zy/Zx);
	     if ((Zx > 0) && (Zy >= 0))
	        { angle = vec; }
        else if ((Zx < 0) && (Zy >= 0)) 
				   { angle = PI + vec;  }
	      else if ((Zx < 0) && (Zy < 0))
				   { angle = PI + vec; }
        else 
				{angle = vec;}
	   }
	 else
		{	
	    if (Zx == 0 && Zy >= 0) 
			    { angle = PI / 2;}
	    else if (Zx == 0 && Zy < 0)
				  { angle = PI / 2 + PI;}
		}
	
	 if ((angle+ZERO_OFF) < 0) 
	      {angle = (PI * 2) + angle;}

	 return angle;
 }
double COffsetSection::Angle(double x1,double y1,double x2,double y2)
{
    double dx,dy,da;

    dx=x2-x1;
    dy=y2-y1;

    if (fabs(dx)<ZERO_OFF) dx=ZERO_OFF;

    da=atan2(dy,dx);

    return da;
}

COffsetPt COffsetSection::GetStartPoint()
{
	return start;
}
BOOL COffsetSection::IsPtInLine(COffsetPt& v)
{
	double x1,x2,y1;
/*
	if (start.x<end.x) {x1=start.x;x2=end.x;} else {x2=start.x;x1=end.x;}
	if (start.y<end.y) {y1=start.y;y2=end.y;} else {y2=start.y;y1=end.y;}
	if (fabs(x2-x1)<ZERO_OFF && y1<=v.y && v.y<=y2)
		return TRUE;
	if (fabs(y2-y1)<ZERO_OFF && x1<=v.x && v.x<=x2)
		return TRUE;
	if (x1<=v.x && v.x<=x2 && y1<=v.y && v.y<=y2)
		return TRUE;
*/
	x1 = start.Len(v);
	x2 = end.Len(v);
	y1 = Len();
	x1 += x2;
	if(x1 > (y1+ZERO_OFF))
		return FALSE;
	return TRUE;
}

BOOL COffsetSection::IsPtOnLine(COffsetPt& v)
{
	double x1,x2,y1,y2;
	if (start.x<end.x) {x1=start.x;x2=end.x;} else {x2=start.x;x1=end.x;}
	if (start.y<end.y) {y1=start.y;y2=end.y;} else {y2=start.y;y1=end.y;}
	if (fabs(x2-x1)<ZERO_OFF && y1<=v.y && v.y<=y2)
		return TRUE;
	if (fabs(y2-y1)<ZERO_OFF && x1<=v.x && v.x<=x2)
		return TRUE;
	if (x1<=v.x && v.x<=x2 && y1<=v.y && v.y<=y2)
		return TRUE;

	return FALSE;
}

double COffsetSection::BetweenAng(double a1, double a2)
{
  double a3;
	if(a1 < 0.)
		a1 = a1 + PI + PI;
	else if(a1 > (PI + PI))
		a1 = a1 - PI - PI;

	if(a2 < 0.)
		a2 = a2 + PI + PI;
	else if(a2 > (PI + PI))
		a2 = a2 - PI - PI;

	a3	= a2 - a1;
  if(a3 < 0.0)
		a3 = a3 + PI + PI;
  return a3;
}
///////////////////////////////////
//////
///// COffsetSection declear
/////
//////////////////////////////////////
COffsetSection::COffsetSection(COffsetPt c, double r, COffsetPt s, COffsetPt e, BOOL d)
{
	type=2; 
	center=c; 
	radius=r; 
	start=s; 
	end=e; 
	dir=d; 
	base = FALSE;
}

COffsetSection::COffsetSection(COffsetPt c, double r, double s, double e, BOOL d)
{
	type=2; 
	center=c; 
	radius=r; 
	start.x= c.x + (cos(s) *r); 
	start.y= c.y + (sin(s) *r); 
	end.x= c.x + (cos(e) *r); 
	end.y= c.y + (sin(e) *r); 
	dir=d; 
	base = FALSE;
}

COffsetSection::COffsetSection(double x1, double y1,double x2,double y2)
{
	type=1; 
	start.x=x1; 
	start.y=y1; 
	end.x=x2; 
	end.y=y2; 
	base = FALSE;
}

COffsetSection::COffsetSection(COffsetPt s, COffsetPt e)
{
	type=1; 
	start=s; 
	end=e; 
	base = FALSE;
}

COffsetSection::COffsetSection(COffsetPt s)
{
	type=0; 
	start=s; 
	base = FALSE;
}

BOOL COffsetSection::IsPtOnArc(COffsetPt& v)
{
	BOOL rt = TRUE;
	double lng = center.Len(v);
	if(fabs(lng - radius) > ZERO_OFF)
		return FALSE;
	double sa = Angle(center.x,center.y,start.x,start.y);
	double ea = Angle(center.x,center.y,end.x,end.y);
	double pa = Angle(center.x,center.y,v.x,v.y);
	double pba,ba;
	if(dir == 1)
	{
		ba = BetweenAng(sa,ea);
		pba = BetweenAng(sa,pa);
	}
	else
	{
		ba = BetweenAng(ea,sa);
		pba = BetweenAng(ea,pa);
	}
	if(fabs(ba - pba) <= ZERO_OFF)
		rt = FALSE;
	return rt;
}

double COffsetSection::FromStartLength(COffsetPt pt)
{
	double lng;
	COffsetPt v;
	if(type == 1)
	{
		v=pt-start;
		lng = sqrt(v.x*v.x+v.y*v.y);
	}
	else
	{
		double s = Angle(center.x,center.y,start.x,start.y);
		double e = Angle(center.x,center.y,pt.x,pt.y);
		double d;
		if(dir == 1)
		{
			d = e - s;
		}
		else
		{
			d = s - e;
		}
		
		if(d < 0)
			d += (PI * 2); 
		else if(d > (PI*2))
			d -= (PI * 2);

		lng = radius * d;
	}
	return lng;
}

double COffsetSection::LengthBetween(COffsetPt v1)
{
	COffsetPt ptstart;
	double lng = -1.;
	double l;
	l  = fabs(v1.Len(center) - radius);
	if(l > ZERO_OFF*100)
		return -1;

	if(dir == 1)
	{
		ptstart = start;
		start = v1;
		lng = Length();
		start = ptstart;
	}
	else
	{
		ptstart = end;
		end = v1;
		lng = Length();
		end = ptstart;
	}
	return lng;
}

COffsetPt COffsetSection::GetNearPoint(COffsetPt pt)
{
	COffsetPt p;
	if(pt.Len(start) < pt.Len(end))
		p = start;
	else
		p = end;
	return p;
}

void COffsetSection::Reverse()
{
		COffsetPt p;
		p = start;
		start = end;
		end = p;
		dir = dir ^ 1;
}

double COffsetSection::Length()
{
	double lng;
	COffsetPt v;
	if(type == 1)
	{
		v=end-start;
		lng = sqrt(v.x*v.x+v.y*v.y);
	}
	else
	{
		double s = GetAngle(center.x,center.y,start.x,start.y);
		double e = GetAngle(center.x,center.y,end.x,end.y);
		double d;
		if(dir == 1)
		{
			d = e - s;
//			d = BetweenAng(e,s);
		}
		else
		{
//			d = BetweenAng(e,s);
			d = s - e;
		}
		
		if(d < 0)
			d += (PI * 2); 
		else if(d > (PI*2))
			d -= (PI * 2);

		lng = radius * d;
	}
	return lng;
}

double COffsetPt::Angle(COffsetPt pt)
{
    double dx,dy,da;

    dx=pt.x-x;
    dy=pt.y-y;

    if (fabs(dx)<ZERO_OFF) dx=ZERO_OFF;

    da=atan2(dy,dx);
		if(da < 0)
			da = da + PI + PI;

    return da;
}
