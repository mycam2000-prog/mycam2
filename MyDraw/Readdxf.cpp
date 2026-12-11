// ReadDxf.cpp : implementation file
//
#include <stdio.h>
#include <windows.h>

#include "stdafx.h"
#include "uni2ansi.h"

#include "Spline_NURBS.h"
#include "..\mydraw\line.h"
#include "..\mydraw\arc.h"
#include "..\mydraw\circle.h"
#include "..\mydraw\ellipse.h"

#include "DrawLinkProperty.h"
#include "ReadDxf.h"
#ifdef PI
#define PI	3.1415926535
#endif

/*
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
*/
/////////////////////////////////////////////////////////////////////////////
// CReadDxf
typedef double (*lpfnproc1)(double);
typedef double (*lpfnproc2)(double,double);
typedef MyPoint (*lpfnproc3)(double,double,double,double);
typedef void (*lpfnproc4)(double&,double&);
lpfnproc1 _deg;
lpfnproc2 _angb;
lpfnproc3 _Middleline;
lpfnproc4 _swapPoint;

CReadExport::CReadExport()
{
	m_pArray = new CDrawLinkArray();

	m_Thick = 0.;
	m_curcolor = COLOR_WHITE;
#ifdef _DEBUG
	m_hMod = LoadLibrary(_T("mymathd.dll"));
#else
	m_hMod = LoadLibrary(_T("mymath.dll"));
#endif
	if(m_hMod)
	{
		_deg = (lpfnproc1)GetProcAddress(m_hMod,"deg2rad");
		_angb =(lpfnproc2)GetProcAddress(m_hMod,"angb");
		_Middleline =(lpfnproc3)GetProcAddress(m_hMod,"middleline");
		_swapPoint =(lpfnproc4)GetProcAddress(m_hMod,"SwapPoint");
	}
	else
	{
		AfxMessageBox(_T("mymath.dll file not found"));
	}
}

CReadExport::~CReadExport()
{
	delete m_pArray;
	m_NoKont.RemoveAll();
	m_strList.RemoveAll();
	if(m_hMod)
	{
		FreeLibrary(m_hMod);
	}

}
void CReadExport::OriginLayer()
{
	m_strList.IsEmpty();

  CDrawLinkProperty * pGroup;
	pGroup = m_pDocArr->GetAt(0);
	if(pGroup)
	{
		m_strList.AddHead(pGroup->GetName());
		pGroup = pGroup->m_pNext;
		while(pGroup)
		{
			m_strList.AddTail(pGroup->GetName());
			pGroup = pGroup->m_pNext;
		}
	}
}

void CReadExport::Reset()
{
	for(int i = 0; i < 10; i++)
	{
		floats[i] = 0.;
		angles[i] = 0.;
		xcoords[i] = 0.;
		ycoords[i] = 0.;
		zcoords[i] = 0.;
		ints[i] = 0;
	}
	m_bUCS = m_bPolyline = FALSE;
	m_NoKont.RemoveAll();
	m_Thick = 0.;


}

void CReadExport::AppendLayer()
{
//	CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	CString LaName;
	while(!feof(infile))
	{
		if(getline())
			break;
		switch(nGroupCode)
		{
			case 0: /* start of entity, table, file sep */
			{
				if(strstr(linbuf,"ENDTAB"))
					return;
			}break;
			case 2: /* start of entity, table, file sep */
			{
				LaName = linbuf;
				if(LaName.Find(0x0A) > 0)
					LaName = LaName.Left(LaName.GetLength()-1);
			}break;
			case 62: /* start of entity, table, file sep */
			{
				m_curcolor = atoi(linbuf);
				m_curcolor = m_curcolor % (MAX_COLOR-1);

				m_strList.AddTail(LaName);
				m_pDocArr->AddName(LaName,m_curcolor);
			}break;
		}
	}
}

int CReadExport::AddLayer(CString str)
{
	int i;

	i = str.Find(0x0A);
	if(i > 0)
		str = str.Left(i);

	CString strorg;
	POSITION pos = m_strList.GetHeadPosition();
	int layer = 0;
	while (pos != NULL)
	{
		strorg = m_strList.GetNext(pos);
		if(strorg == str)
		{
			return layer;
		}
		layer++;
	}
	return layer;
}

BOOL CReadExport::OpenFile(CDrawLinkArray * pArr)
{
//  CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	BOOL bok;
	CString str;
	str ="DXF Files (*.dxf)|*.dxf|DWG Files (*.dwg)|*.dwg||";

	CString extention = _T(".dxf");
	
	CFileDialog dlg(TRUE, extention, NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
	if(dlg.DoModal() ==IDOK)
	{
		bok = TRUE;
		CWinApp *pApp = AfxGetApp();
		str = dlg.GetPathName();	
		CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR"));
	}
	else 
		bok = FALSE;
  return bok; 
}

void CReadExport::WriteDxf(CString stFileName,CDrawLinkArray * pArr)
{
	FILE * file;
	if((file = fopen(StringToChar(stFileName),"wt")) == NULL)
	{
		CString sTemp;
		sTemp.Format(_T("The file not opend(%s)"),stFileName);
		AfxMessageBox(sTemp);
		return;
	}
// Header
  fprintf(file,"  0\n");
  fprintf(file,"SECTION\n");
  fprintf(file,"  2\n");
  fprintf(file,"HEADER\n");
  fprintf(file,"  0\n");
  fprintf(file,"ENDSEC\n");

// CLASSES
  fprintf(file,"  0\n");
  fprintf(file,"SECTION\n");
  fprintf(file,"  2\n");
  fprintf(file,"CLASSES\n");
  fprintf(file,"  0\n");
  fprintf(file,"ENDSEC\n");

// TABLES
  fprintf(file,"  0\n");
  fprintf(file,"SECTION\n");
  fprintf(file,"  2\n");
  fprintf(file,"TABLES\n");
  fprintf(file,"  0\n");
  fprintf(file,"ENDSEC\n");

// BLOCK
  fprintf(file,"  0\n");
  fprintf(file,"SECTION\n");
  fprintf(file,"  2\n");
  fprintf(file,"BLOCKS\n");
  fprintf(file,"  0\n");
  fprintf(file,"ENDSEC\n");

  fprintf(file,"  0\n");
  fprintf(file,"SECTION\n");
  fprintf(file,"  2\n");
  fprintf(file,"ENTITIES\n");
	CString str1;
  int i = 0;
	CDrawLinkProperty * pGrp;
	CDraw * pDraw;
	pGrp = pArr->GetHead();
  while(pGrp)
	{
    pDraw = pGrp->GetHead()->GetHead();
		while(pDraw)
		{
			switch (pDraw->GetShapeType())
			{
				case ENT_LINE:
				{
					 fprintf(file,"  0\n");
					 fprintf(file,"LINE\n");
					 fprintf(file,"8\n");
					 fprintf(file,"%d\n",i);
					 fprintf(file,"62\n");
					 fprintf(file,"%d\n",pDraw->m_color);
					 fprintf(file,"10\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().x);
					 fprintf(file,"20\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().y);
					 fprintf(file,"30\n");
					 fprintf(file,"0\n");
					 fprintf(file,"11\n");
					 fprintf(file,"%0.16f\n",pDraw->GetPoint(FALSE).x);
					 fprintf(file,"21\n");
					 fprintf(file,"%0.16f\n",pDraw->GetPoint(FALSE).y);
					 fprintf(file,"31\n");
					 fprintf(file,"0\n");
				}break;
				case ENT_CIRCLE:
				{
					 fprintf(file,"  0\n");
					 fprintf(file,"CIRCLE\n");
					 fprintf(file,"8\n");
					 fprintf(file,"%d\n",i);
					 fprintf(file,"62\n");
					 fprintf(file,"%d\n",pDraw->m_color);
					 fprintf(file,"10\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().x);
					 fprintf(file,"20\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().y);
					 fprintf(file,"30\n");
					 fprintf(file,"0\n");
					 fprintf(file,"40\n");
					 fprintf(file,"%0.16f\n",((CCircle*)pDraw)->GetRadius());
				}break;
				case ENT_ARC:
				{
					 fprintf(file,"  0\n");
					 fprintf(file,"ARC\n");
					 fprintf(file,"8\n");
					 fprintf(file,"%d\n",i);
					 fprintf(file,"62\n");
					 fprintf(file,"%d\n",pDraw->m_color);
					 fprintf(file,"10\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().x);
					 fprintf(file,"20\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().y);
					 fprintf(file,"30\n");
					 fprintf(file,"0\n");
					 fprintf(file,"40\n");
					 fprintf(file,"%0.16f\n",((CArc*)pDraw)->GetRadius());
					 fprintf(file,"50\n");
					 fprintf(file,"%0.16f\n",((CArc*)pDraw)->GetAngleStart() * 180 / PI);
					 fprintf(file,"51\n");
					 fprintf(file,"%0.16f\n",((CArc*)pDraw)->GetAngleEnd() * 180 / PI);
				}break;
				case ENT_POINT:
				{
					 fprintf(file,"  0\n");
					 fprintf(file,"POINT\n");
					 fprintf(file,"8\n");
					 fprintf(file,"%d\n",i);
					 fprintf(file,"62\n");
					 fprintf(file,"%d\n",pDraw->m_color);
					 fprintf(file,"10\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().x);
					 fprintf(file,"20\n");
					 fprintf(file,"%0.16f\n",pDraw->GetOriginPoint().y);
					 fprintf(file,"30\n");
					 fprintf(file,"0\n");
			 }break;
			}
			pDraw = pDraw->m_pNext;
		}
		i++;
		pGrp = pGrp->m_pNext;
	}
  fprintf(file,"  0\n");
  fprintf(file,"ENDSEC\n");
//OBJECTS
  fprintf(file,"  0\n");
  fprintf(file,"SECTION\n");
  fprintf(file,"  2\n");
  fprintf(file,"OBJECTS\n");
  fprintf(file,"  0\n");
  fprintf(file,"ENDSEC\n");

  fprintf(file,"  0\n");
  fprintf(file,"EOF\n");
	fclose(file);
}
//void CReadExport::ProcessDxf(LPCTSTR FileName,CMyCAM3Doc * pDoc)
void CReadExport::LoadDxf(CString stFileName,CDrawLinkArray * pDocArr)
{
}
void CReadExport::ProcessDxf(CString stFileName,CDrawLinkArray * pDocArr)
{
//  CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	CDrawLinkArray * pArr;
	m_pDocArr = pDocArr;
	int i;
	m_bPolyFirst = FALSE;
	m_bPolyClose = FALSE;
	BOOL bDwg = FALSE;
	for(i = 0; i < 10; i++)
	{
		xcoords[i] = 0.;
		ycoords[i] = 0.;
		zcoords[i] = 0.;
		floats[i] = 0.;
		angles[i] = 0.;
		ints[i] = 0;
	}

	m_bBlock = FALSE;
	m_bBlocks = FALSE;
	m_layer = 0;
	OriginLayer();
	m_bSpecialCode = FALSE;
	char *zzz;
	zzz = StringToChar(stFileName);
	if((infile = fopen(StringToChar(stFileName),"rt")) == NULL)
	{
		CString sTemp;
		sTemp.Format(_T("The file not opend(%s)"),stFileName);
		AfxMessageBox(sTemp);
		return;
	}
/*
CFile file(stFileName, CFile::modeRead);
	unsigned long len = file.GetLength();
	char *buf = new char[len+1];
	file.Read(buf, len);
	CString strbuf(buf, len);
	CString strtmp = strbuf;
	file.Close();
	delete [] buf;

	int idx;
	idx = strbuf.Find('\r');
	strtmp = strbuf.Left(idx);
	strbuf = strbuf.Mid(idx+2);
*/
find:
		while(!feof(infile)) 
		{
			if(getline())
				goto stopit;
			if(nGroupCode == 0)
			{
				if(strstr(linbuf,"EOF"))
					goto stopit;
				else if(strstr(linbuf,"SECTION"))
				{
					if(getline())
						goto stopit;
					if(nGroupCode != 2)
						continue;
					if(strstr(linbuf,"ENTITIES"))
					{
						break;
					}
					else if(strstr(linbuf,"BLOCKS"))
					{
						m_bBlocks = TRUE;
						break;
					}
				}
				else if(strstr(linbuf,"TABLE"))
				{
					if(getline())
						goto stopit;
					if(nGroupCode != 2)
						continue;
					if(strstr(linbuf,"LAYER"))
					{
						AppendLayer();
					}
				}
			}
		}
		m_bUCS = FALSE;
		while(!feof(infile))
		{
			if(getline())
				break;
			if (nGroupCode < 10)	/* cardinal group codes */
			{
				switch(nGroupCode)
				{
					case 0: /* start of entity, table, file sep */
					{
						if(strstr(linbuf, "EOF"))
						{
							AddEntities(); /* dump object */
							goto stopit;
						}
						else if(strstr(linbuf, "ENDSEC"))
						{
							AddEntities(); /* dump object */
							m_bBlocks = m_bBlock = FALSE;
							goto find;
						}
						else if(strstr(linbuf, LWPLINE))
						{
							oldobj = LWPLINE;
					    m_bPolyFirst = TRUE;
							floats[9] = 0.;
						}
						AddEntities();
						if(curobj == "INSERT")
							Reset();

						curobj = "\0"; /* reset object */
						m_curcolor = 0;
//						strcpy(curobj, linbuf);	/* get new */
						curobj = linbuf;
					}break;

					case 1:	/* primary text value for entity (?)*/
					{
						m_strText = linbuf;
					}break;
					case 2: /* block name, attribute tag, etc */
					{
						if(curobj.Find(0x0A) > 0)
							curobj = curobj.Left(curobj.GetLength()-1);
					  m_str = linbuf;
						if((curobj != "ATTDEF"))
						{
							if((m_bBlocks) && (curobj != "INSERT"))
								m_pArray->AddName(m_str,COLOR_BYBLOCK);
						}
					}break;
					case 3:	/* other names */
					case 4:
						break;
					case 5:	/* entity handle (hex string) */
						break;
					case 6: /* line type name */
						break;
					case 7: /* text style name */
					{
						m_bSpecialCode = TRUE;
					}break;
					case 8: /* layer name */
					{
						if(m_bBlocks)
							m_layer = m_pArray->GetSize()-1;
						else
							m_layer = AddLayer(CharToString(linbuf));
					}break;
					case 9: /* variable name ID (only in header)*/
						break;
				}
			}
			else if (nGroupCode >= 10 && nGroupCode < 19) /* Some X coord */
			{
				xcoords[nGroupCode-10] = atof(linbuf);
			}
			else if (nGroupCode >= 20 && nGroupCode < 29) /* Some Y coord */
			{
				ycoords[nGroupCode-20] = atof(linbuf);
				if(oldobj == LWPLINE)
				{
					if(m_bBlocks)
						pArr = m_pArray;
					else
						pArr = m_pDocArr;
//        check for arc
					if(getline())
						AddPolyLine(pArr);
					if (nGroupCode == 0) /* misc floats */
					{
						AddPolyLine(pArr);
						if(m_bPolyClose)
						{
							xcoords[1] = xcoords[9];
							ycoords[1] = ycoords[9];
							zcoords[1] = zcoords[9];
  						AddPolyLine(pArr);
//							floats[1] = floats[9];
						}

//						AddPolyLine(pArr);
						oldobj = curobj = linbuf;
						if(strstr(linbuf, LWPLINE))
						{
//							AddPolyLine(pArr);
							oldobj = curobj = LWPLINE;
							m_bPolyFirst = TRUE;
						}
						floats[9] = 0.;
					}
					if (nGroupCode >= 40 && nGroupCode < 49) /* misc floats */
					{
						floats[nGroupCode-40] = atof(linbuf);
						if(getline())
							break;
						if(nGroupCode == 0)
						{
//							floats[1] = 0.;
							AddPolyLine(pArr);
							xcoords[0] = xcoords[9];
							ycoords[0] = ycoords[9];
//							floats[1] = floats[2];
//							floats[1] = floats[9];
							AddPolyLine(pArr);
							oldobj = curobj = linbuf;
							if(strstr(linbuf, LWPLINE))
							{
								AddPolyLine(pArr);
								oldobj = curobj = LWPLINE;
								m_bPolyFirst = TRUE;
							}
							floats[9] = 0.;
						}
						else if(nGroupCode >= 10 && nGroupCode < 19)
						{
							AddPolyLine(pArr);
							xcoords[nGroupCode-10] = atof(linbuf);
						}
					}
					else if(nGroupCode >= 10 && nGroupCode < 19)
					{
						AddPolyLine(pArr);
						xcoords[nGroupCode-10] = atof(linbuf);
					}
/*
					else
					{
						AddPolyLine(pArr);
						if(m_bPolyClose)
						{
							xcoords[1] = xcoords[9];
							ycoords[1] = ycoords[9];
							zcoords[1] = zcoords[9];
							AddPolyLine(pArr);
						}
					}
*/
				}
			}
			else if (nGroupCode == 30) /* Some Z coord */
			{
//			  CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
				
				zcoords[nGroupCode-30] = atof(linbuf);
				if(curobj.Find(0x0A) > 0)
					curobj = curobj.Left(curobj.GetLength()-1);
//				if((curobj == "SPLINE") && ((ints[0] & 6) == 0))
				if(curobj == "SPLINE")
				{
//					pFrame->m_pMDlg->AddString("SPLINE");
					CArray<CDPoint , CDPoint> splinearr;
					CDPoint pt;
					int nCtrl;
					if(GetNoCtrlPoint() != 0)
					{
						nCtrl = GetNoCtrlPoint();
						pt.x = xcoords[0];
						pt.y = ycoords[0];
						pt.z = zcoords[0];
						splinearr.Add(pt);
								
						for(int i = 0; i < GetNoCtrlPoint()-1; i++)
						{
							for(int j = 0; j < 4; j++)
							{
								getline();
								if (nGroupCode >= 10 && nGroupCode < 19)
								{
									xcoords[nGroupCode-10] = atof(linbuf);
								}
								else if (nGroupCode >= 20 && nGroupCode < 29)
								{
									ycoords[nGroupCode-20] = atof(linbuf);
								}
								else if (nGroupCode >= 30 && nGroupCode < 38)
								{
									zcoords[nGroupCode-30] = atof(linbuf);

									pt.x = xcoords[0];
									pt.y = ycoords[0];
									pt.z = zcoords[0];
									splinearr.Add(pt);
									break;
								}
							}
						}
						if(m_bBlocks)
							pArr = m_pArray;
						else
							pArr = m_pDocArr;

						if(!m_bBlock)
						{
							m_curcolor = COLOR_WHITE;
							m_curcolor = m_curcolor % (MAX_COLOR-1);
						}


						CSpline_NURBS spline;
						spline.GetData(splinearr.GetData(),nCtrl);
						spline.SetKnotVector(m_NoKont.GetData(),GetNoKnots());
						spline.SetDataPara(GetNURBSStyle(),GetDegreeSpline(),GetNoKnots(),GetNoCtrlPoint(),GetNoFitPoint());
						spline.GenerateNurb(pArr,CadColor[m_curcolor]);
#ifdef _DEBUG
//							spline.DrawControlPoint(pArr,G_arrRGB[m_arr.GetAt(m_curcolor)]);
						spline.DrawControlPoint(pArr);
#endif
					}

					splinearr.RemoveAll();
					curobj.Empty();
					Reset();
				}
			}
			else if (nGroupCode > 30 && nGroupCode < 38) /* Some Z coord */
			{
				zcoords[nGroupCode-30] = atof(linbuf);
			}
			else if (nGroupCode == 38) /* entity elevation if nonzero */
			{
			}
			else if (nGroupCode == 39) /* entity thickness if nonzero */
			{
			}
			else if (nGroupCode == 40) /* misc floats */
			{
				int no = GetNoKnots();
				m_NoKont.Add(atof(linbuf));
				floats[nGroupCode-40] = atof(linbuf);
				for(int i = 1; i < no; i++)
				{
					getline();
					m_NoKont.Add(atof(linbuf));
				}
			}
			else if (nGroupCode > 40 && nGroupCode < 49) /* misc floats */
			{
				floats[nGroupCode-40] = atof(linbuf);
			}
			else if (nGroupCode == 49) /* repeated value groups */
			{
			}
			else if (nGroupCode >= 50 && nGroupCode < 59) /* misc angles */
			{
//				TRACE(linbuf);
				angles[nGroupCode-50] = atof(linbuf);
			}
			else if (nGroupCode == 62) /* Color number */
			{
				m_curcolor = atoi(linbuf);
				m_curcolor = m_curcolor % (MAX_COLOR-1);
			}
			else if (nGroupCode == 66) /* "entities follow" flag */
			{
			}
			else if (nGroupCode >= 70 && nGroupCode < 79) /* misc ints */
			{
				if(curobj.Find(0x0A) > 0)
					curobj = curobj.Left(curobj.GetLength()-1);
				ints[nGroupCode-70] = atoi(linbuf);
				if(curobj == "SPLINE")
				{
					if((ints[0] & 8) > 0)  /* polyline close flag*/
						m_bPolyClose = TRUE;
					else
						m_bPolyClose = FALSE;
				}
				else if((curobj == LWPLINE) || (curobj == "POLYLINE"))
				{
					ints[nGroupCode-70] = atoi(linbuf);
					if((ints[0] & 1) > 0)  /* polyline close flag*/
						m_bPolyClose = TRUE;
					else
						m_bPolyClose = FALSE;
				}
			}
			else if (nGroupCode == 210 || nGroupCode == 220 || nGroupCode == 230)
			{	/* X, Y, Z components of extrusion direction */
				if(nGroupCode == 210)
				{
					angles[7] = atof(linbuf);
				}
				else if(nGroupCode == 220)
				{
					angles[8] = atof(linbuf);
				}
				else if(nGroupCode == 230)
				{
					angles[9] = atof(linbuf);
				}
				m_bUCS = TRUE;
				if(nGroupCode == 230)
				{
/*
					if((angles[7] == 0.) && (angles[8] == 0.) && (angles[9] == -1.))
					{
						xcoords[0] = 0. - xcoords[0];
						xcoords[1] = 0. - xcoords[1];
						if(curobj == "ARC")
						{
						}
					}
*/
				}
//				double ex,ey;
//				pFrame->m_pMath->EyeCoordi(0,0,xcoords[0],ycoords[0],zcoords[0],xcoords[0],ycoords[0]);
//				pFrame->m_pMath->EyeCoordi(0,0,xcoords[1],ycoords[1],zcoords[1],xcoords[1],ycoords[1]);
			}
		}
stopit:
		fclose(infile);
		if(bDwg)
		{
			Sleep(1000);
			TRY
			{
					CFile::Remove(stFileName);
			}
			CATCH( CFileException, e )
			{
//				afxDump << "File " << stFileName << " cannot be removed\n";
			}
			END_CATCH
		}
}


BOOL CReadExport::getline()
{
	fgets(linbuf,BUFSIZE,infile);
	if(feof(infile))
		return 1;
	sscanf(linbuf,"%3d",&nGroupCode);
	fgets(linbuf,BUFSIZE,infile);
	if(feof(infile))
		return 1;
	return 0;
}

double CReadExport::GetPolyLineWidth()
{
	double ww = 0.;
	if(floats[3] != 0.)
		ww = floats[3];
	else if((floats[1] != 0) && (floats[1] == floats[0]))
		ww = floats[1];
	return ww;
}

void CReadExport::AddPolyLine(CDrawLinkArray * pArr)
{
		if(!m_bBlock && (m_curcolor == 0))
			m_curcolor = pArr->GetAt(m_layer)->GetColor();
		m_curcolor = m_curcolor % (MAX_COLOR-1);

		if(!m_bPolyFirst)
		{
			if(floats[9] == 0.)
			{
				m_pDraw = new CLine(0,m_layer,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[1],ycoords[1]));
				m_pDraw->m_color = m_curcolor; 
				pArr->GetAt(m_layer)->GetHead()->Add(m_pDraw);
/*
				if(GetPolyLineWidth() > 0.)
				{
					m_offset->m_pEle1st = m_pDraw;
					m_offset->SetFirstDistance(GetPolyLineWidth() / 2.);
					m_pDraw = m_offset->CreateFirstEntities();
					pArr->AddDraw(m_layer,m_pDraw);
					m_pDraw = m_offset->CreateSecondEntities();
					pArr->AddDraw(m_layer,m_pDraw);
				}
*/
			}
			else
			{
				m_pDraw = new CArc;
				MyPoint tx = _Middleline(xcoords[0],ycoords[0],xcoords[1],ycoords[1]);
				double ang1 = m_pDraw->Vector(xcoords[1],ycoords[1],tx.x,tx.y);
				double rad = m_pDraw->Dist(xcoords[1],ycoords[1],tx.x,tx.y);
				double ang2 = (PI / 2.) - (atan(floats[9]) * 2.);
				rad = rad / cos(ang2);
				ang2 = ang2 + ang1;					    
				CDPoint ptCen;
				ptCen = m_pDraw->PolarRad(xcoords[1],ycoords[1],ang2,rad);
				double sa = ptCen.Angle(CDPoint(xcoords[1],ycoords[1]));
				double ea = ptCen.Angle(CDPoint(xcoords[0],ycoords[0]));
				rad = fabs(rad);
				if(floats[9] < 0.) 
					_swapPoint(sa,ea);
				((CArc*)m_pDraw)->Set(m_curcolor,m_layer,ptCen,sa,ea,rad);
				pArr->GetAt(m_layer)->GetHead()->Add(m_pDraw);
/*
				if(GetPolyLineWidth() > 0.)
				{
					m_offset->m_pEle1st = m_pDraw;
					m_offset->SetFirstDistance(GetPolyLineWidth() / 2.);
					m_pDraw = m_offset->CreateFirstEntities();
					pArr->AddDraw(m_layer,m_pDraw);
					m_pDraw = m_offset->CreateSecondEntities();
					pArr->AddDraw(m_layer,m_pDraw);
				}
*/
			}
		}
		else
		{ // POLYLINE 시작일때
			xcoords[9] = xcoords[0];
			ycoords[9] = ycoords[0];
			zcoords[9] = zcoords[0];
//			floats[9] = floats[2];
			m_bPolyFirst = FALSE;
		}
		xcoords[1] = xcoords[0];
		ycoords[1] = ycoords[0];
		zcoords[1] = zcoords[0];
		floats[9] = floats[2];
		floats[2] = 0.;
		m_Thick = 0.;
}

void CReadExport::GetColor(CDrawLinkArray * pArr)
{
		if((m_curcolor == 0) && !m_bBlocks)
		{
			if(pArr->GetAt(m_layer))
				m_curcolor = pArr->GetAt(m_layer)->GetColor();
			else
				m_curcolor = COLOR_WHITE;
		}
		m_curcolor = m_curcolor % (MAX_COLOR-1);
}

void CReadExport::AddEntities()
{
	if(curobj.Find(0x0A) > 0)
		curobj = curobj.Left(curobj.GetLength()-1);

	CDrawLinkArray * pArr;
	if(m_bBlocks)
	  pArr = m_pArray;
	else
		pArr = m_pDocArr;


	if(curobj == "LINE")		/* a VERY skinny triangle! */
	{
		GetColor(pArr);
		m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[1],ycoords[1]));
		if(m_bUCS)
		{
			((CLine*)m_pDraw)->EyeCoordi(angles[7],angles[8],angles[9]);
			m_bUCS = FALSE;
		}
    pArr->AddDraw(m_layer,m_pDraw);
		xcoords[1] = xcoords[0] = 0.;
		ycoords[1] = ycoords[0] = 0.;
		Reset();
		return;
	}
	else if(curobj == "SOLID")	/* an itty, bitty sphere! */
	{
		GetColor(pArr);
		m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[1],ycoords[1]));
		if(m_bUCS)
		{
			m_pDraw->SetOriginPoint(CDPoint(xcoords[0],ycoords[0],zcoords[0]));
			((CLine*)m_pDraw)->SetEndPoint(CDPoint(xcoords[1],ycoords[1],zcoords[1]));
			m_bUCS = FALSE;
		}
    pArr->AddDraw(m_layer,m_pDraw);
		m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[2],ycoords[2]));
    pArr->AddDraw(m_layer,m_pDraw);
		m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(xcoords[2],ycoords[2]),CDPoint(xcoords[3],ycoords[3]));
    pArr->AddDraw(m_layer,m_pDraw);
		m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(xcoords[1],ycoords[1]),CDPoint(xcoords[3],ycoords[3]));
    pArr->AddDraw(m_layer,m_pDraw);
		xcoords[1] = xcoords[0] = 0.;
		ycoords[1] = ycoords[0] = 0.;
		Reset();
		return;
	}
	else if(curobj == "SPLINE")	/* an itty, bitty sphere! */
	{
		Reset();
		oldobj = "SPLINE";
	}
	else if(curobj == "POINT")	/* an itty, bitty sphere! */
	{
		GetColor(pArr);

		m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[0],ycoords[0]),FALSE);
    pArr->AddDraw(m_layer,m_pDraw);
		Reset();
		return;
	}
	else if(curobj == "CIRCLE")	/* a VERY short cylinder! */
	{
		GetColor(pArr);

		m_pDraw = new CCircle(m_curcolor,m_layer,CDPoint(xcoords[0],ycoords[0]),floats[0],FALSE);
 		if(m_bUCS)
		{
//			m_pDraw->SetOriginPoint(CDPoint(xcoords[0],ycoords[0],zcoords[0]));
			((CCircle*)m_pDraw)->EyeCoordi(angles[7],angles[8],angles[9]);
			m_bUCS = FALSE;
		}
    pArr->AddDraw(m_layer,m_pDraw);
		Reset();
		return;
	}
	else if(curobj == "ELLIPSE")	/* a VERY short cylinder! */
	{
		GetColor(pArr);
		if(floats[0] != 1.)
		{
			CEllipse * ellipse;
			ellipse = new CEllipse(m_curcolor,m_layer,0,1,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[1],ycoords[1]),floats[0],floats[1],floats[2],angles[9]);
			delete ellipse;
		}
		else
		{
			floats[0] = CDPoint(0.,0.).Length(CDPoint(xcoords[1],ycoords[1]));
			m_pDraw = new CCircle(m_curcolor,m_layer,CDPoint(xcoords[0],ycoords[0]),floats[0],FALSE);
			if(m_bUCS)
			{
			//			m_pDraw->SetOriginPoint(CDPoint(xcoords[0],ycoords[0],zcoords[0]));
			m_pDraw->EyeCoordi(angles[7],angles[8],angles[9]);
			m_bUCS = FALSE;
			}
	    pArr->AddDraw(m_layer,m_pDraw);
			Reset();
			return;
		}
		Reset();
	}
	else if(curobj == "ARC")		/* not implemented for now */
	{
		double angS,angE;
		angS = _deg(angles[0]);
		angE = _deg(angles[1]);

		if(angS < 0)
			angS = angS + PI + PI;
		else if(angS > (PI + PI))
			angS = angS - PI - PI;

		if(angE < 0)
			angE = angE + PI + PI;
		else if(angE > (PI + PI))
			angE = angE - PI - PI;

		GetColor(pArr);
		if(floats[0] >= 10000.)
		{
			double sx,sy,ex,ey;
			sx = xcoords[0] + (floats[0] * cos(angS));
			sy = ycoords[0] + (floats[0] * sin(angS));
			ex = xcoords[0] + (floats[0] * cos(angE));
			ey = ycoords[0] + (floats[0] * sin(angE));

			m_pDraw = new CLine(m_curcolor,m_layer,CDPoint(sx,sy),CDPoint(ex,ey));
		}
		else
		{
			m_pDraw = new CArc(m_curcolor,m_layer,0,1,CDPoint(xcoords[0],ycoords[0]),floats[0],angS,angE);
			if(m_bUCS)
			{
	//			m_pDraw->SetOriginPoint(CDPoint(xcoords[0],ycoords[0],zcoords[0]));
				m_pDraw->EyeCoordi(angles[7],angles[8],angles[9]);
				m_bUCS = FALSE;
			}
		}
			if(m_bUCS)
			{
	//			m_pDraw->SetOriginPoint(CDPoint(xcoords[0],ycoords[0],zcoords[0]));
				((CArc*)m_pDraw)->EyeCoordi(angles[7],angles[8],angles[9]);
				m_bUCS = FALSE;
			}
    pArr->AddDraw(m_layer,m_pDraw);
		floats[0] = angles[0] = angles[1] = 0.;
		Reset();
		return;
	}
	else if(curobj == LWPLINE) 	/* these look fairly hard */
	{
		oldobj = curobj;
		Reset();
    m_bPolyFirst = TRUE;
	}
	else if(curobj == "POLYLINE") 	/* these look fairly hard */
	{
		oldobj = curobj;
		xcoords[1] = xcoords[0];
		ycoords[1] = ycoords[0];
		zcoords[1] = zcoords[0];
		floats[9] = floats[2] = 0.;
    m_bPolyFirst = TRUE;
		m_bPolyline = TRUE;
		if((ints[0] & 1) > 0)
			m_bPolyClose = TRUE;
		return;
	}
	else if(curobj == "TEXT")/* not implemented for now */
	{
/*		double wd;
		if(m_strText.Find("\n") > 0)
			m_strText = m_strText.Left(m_strText.Find("\n"));
		if((m_strText == "n") && (m_bSpecialCode == TRUE))
			m_strText = "`";
		if(m_bSpecialCode)
		{
			xcoords[1] = ycoords[1] = 0.;
			m_bSpecialCode = FALSE;
		}
		if(xcoords[1] <= 0. && ycoords[1] <= 0.)
			wd = floats[0];
		else
		{
			wd = CDPoint(xcoords[0],ycoords[0]).Length(CDPoint(xcoords[1],ycoords[1]));
			if(ints[2] == 1)
				wd *= 2.;
			wd /= m_strText.GetLength();
		}
		GetColor(pArr);

		m_pDraw = new CDimtextVector(m_layer,COLORREF(G_arrRGB[m_arr.GetAt(m_curcolor)]),CDPoint(xcoords[0],ycoords[0]),angles[0]*PI/180.,floats[0],wd,m_strText);
    pArr->AddDraw(m_layer,m_pDraw);
//  2000/12/26
		xcoords[1] = xcoords[0] = 0.;
		ycoords[1] = ycoords[0] = 0.;
		angles[0] = 0.;
//
*/		Reset();
		return;
	}
	else if(curobj == "MTEXT")/* not implemented for now */
	{
/*
double wd = floats[0];
		CDPoint ptBase = CDPoint(xcoords[0],ycoords[0]);
		int no,i = 0;
		CString str;
		if(m_strText.Find("\n") > 0)
			m_strText = m_strText.Left(m_strText.Find("\n"));
		if((m_strText == "n") && (m_bSpecialCode == TRUE))
			m_strText = "`";

		if(xcoords[1] != 0. && ycoords[1] != 0.)
		{
			angles[0] = atan(ycoords[1]/xcoords[1]);
		}
		str = m_strText;
		do
		{
			no = m_strText.Find("\\");
			if(no < 0)
			{
				str = m_strText;
				m_strText.Empty();
			}
			else
			{
				str = m_strText.Left(no);
				m_strText = m_strText.Mid(no+1);
			}
			if(m_bSpecialCode)
			{
				xcoords[1] = ycoords[1] = 0.;
				m_bSpecialCode = FALSE;
			}
			GetColor(pArr);

			m_pDraw = new CDimtextVector(m_layer,COLORREF(G_arrRGB[m_arr.GetAt(m_curcolor)]),ptBase,angles[0],floats[0],wd,str);
			pArr->AddDraw(m_layer,m_pDraw);
			ptBase = ptBase.Rotate(angles[0] - (PI/2.),floats[0]+(floats[0]/10.));
		}while (m_strText.GetLength() > 0);
//  2000/12/26
		xcoords[1] = xcoords[0] = 0.;
		ycoords[1] = ycoords[0] = 0.;
		angles[0] = 0.;
//
*/
		Reset();
		return;
	}
	else if(curobj == "SHAPE")	/* these look very hard */
	{
	}
	else if(curobj == "BLOCK")	/* these look very hard */
	{
		if(m_bBlocks)
		{
			CDrawLinkProperty * pGrp = m_pArray->GetAtFormName(m_str);
			pGrp->SetOriginPoint(xcoords[0],ycoords[0],zcoords[0]);
		  m_bBlock = TRUE;
//  2000/12/26
		xcoords[1] = xcoords[0] = 0.;
		ycoords[1] = ycoords[0] = 0.;
//
			return;
		}
	}
	else if(curobj == "ENDBLK")	/* these look very hard */
	{
		m_bBlock = FALSE;
		Reset();
		return;
	}
	else if(curobj == "INSERT")	/* these look very hard */
	{
		CDrawLinkProperty * pGrp,* pGrpAdd;
		pGrp = m_pArray->GetAtFormName(m_str);
		if(pGrp)
		{
			if(m_bBlocks)
			{
				CDrawLinkGroup * pLastGrp = m_pArray->GetAt(m_pArray->GetSize()-1)->GetHead();
				pLastGrp->AppendGroup(m_layer,pGrp->GetHead(),xcoords[0]-pGrp->GetOriginPoint().x,ycoords[0]-pGrp->GetOriginPoint().y,zcoords[0]-pGrp->GetOriginPoint().z,floats[1]
																			,floats[2],floats[3],angles[0]);
	//			pLastGrp->AppendGroup(m_layer,pGrp,xcoords[0],ycoords[0],zcoords[0],floats[1],floats[2],floats[3],angles[0]);
	/*			CDrawLinkGroup * pNewGrp = new CDrawLinkGroup();
				pNewGrp->Copy(pGrp);
				pLastGrp->AddGroup(0,pNewGrp);
				delete pNewGrp;
	*/
			}
			else
			{
				pGrpAdd = m_pDocArr->GetAt(m_layer);
				if(pGrpAdd)
	//				pGrpAdd->AppendGroup(m_layer,pGrp,xcoords[0],ycoords[0],zcoords[0],floats[1],floats[2],floats[3],angles[0]);
					pGrpAdd->GetHead()->AppendGroup(m_layer,pGrp->GetHead(),xcoords[0]-pGrp->GetOriginPoint().x,ycoords[0]-pGrp->GetOriginPoint().y,zcoords[0]-pGrp->GetOriginPoint().z,floats[1],floats[2],floats[3],angles[0]);
			}
		}
//  2000/12/26
		xcoords[1] = xcoords[0] = 0.;
		ycoords[1] = ycoords[0] = 0.;
//
		Reset();
		return;
	}
	else if(curobj == "ATTDEF")	/* not implemented for now */
	{
		Reset();
		return;
	}
	else if(curobj == "ATTRIB")	/* not implemented for now */
	{
		Reset();
		return;
	}
	else if(curobj == "VERTEX")	/* these look fairly hard */
	{
		if(m_bPolyline)
			AddPolyLine(pArr);
		return;
	}
	else if(curobj == "SEQEND")	/* these look fairly hard */
	{
		if(m_bPolyClose && m_bPolyline)
		{
			xcoords[0] = xcoords[9];
			ycoords[0] = ycoords[9];
			AddPolyLine(pArr);
			m_bPolyFirst = TRUE;
/*
			if(floats[1] == 0)
			{
				m_pDraw = new CLine(G_arrRGB[m_arr.GetAt(m_curcolor)],m_layer,CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[9],ycoords[9]));
				m_pDraw->m_color = G_arrRGB[m_arr.GetAt(m_curcolor)]; 
				pArr->AddDraw(m_layer,m_pDraw);
			}
			else
			{
				CDPoint tx = pFrame->m_pMath->GetMiddleLine(CDPoint(xcoords[0],ycoords[0]),CDPoint(xcoords[9],ycoords[9]));
				double ang1 = pFrame->m_pMath->Vector(xcoords[9],ycoords[9],tx.x,tx.y);
				double rad = pFrame->m_pMath->Dist(xcoords[9],ycoords[9],tx.x,tx.y);
				double ang2 = (PI / 2) + (atan(floats[1]) * 2);
				rad = rad / cos(ang2);
				ang2 = ang2 + ang1;					    
				CDPoint ptCen = pFrame->m_pMath->PolarRad(CDPoint(xcoords[9],ycoords[9]),ang2,rad);
				double ea = ptCen.Angle(CDPoint(xcoords[9],ycoords[9]));
				double sa = ptCen.Angle(CDPoint(xcoords[0],ycoords[0]));
				rad = fabs(rad);
				if(floats[1] < 0) 
					pFrame->m_pMath->SwapPoint(sa,ea,sa,ea);
				m_pDraw = new CArc(m_layer,G_arrRGB[m_arr.GetAt(m_curcolor)],ptCen,sa,ea,rad);
				m_pDraw->m_color = G_arrRGB[m_arr.GetAt(m_curcolor)]; 
				pArr->AddDraw(m_layer,m_pDraw);
			}
*/
			ints[0] = 0;
			m_bPolyClose = FALSE;
			xcoords[1] = xcoords[0] = 0.;
			ycoords[1] = ycoords[0] = 0.;
			m_bPolyline = FALSE;
			return;
		}
	}
	else if(curobj == "DIMENSION")	/* not implemented for now */
	{
	}
	Reset();
	return;	/* no current object defined... */
}

/*
void CReadExport::ProcessDxf()
{
	if(DoModal() == IDOK)
	{
		CString strln="";
		CString str = GetPathName();	
	  CFile m_file(str, CFile::modeRead);
	  m_nlen = m_file.GetLength();
		char tmp[2];
		long line = 0;
		while(line < m_nlen)
		{
	//		memset(buf, 0, 256);
			while (TRUE)
			{
				line++;
				m_file.Read(tmp, 1);
				strln += tmp[0];
				if (tmp[0] == '\n')
					DetectEntity(strln);
			}	
			strln = "";
		}
		m_file.Close();
	}
}

void CReadExport::DetectEntity(CString readline)
{
if(readline == "ENTITIES")
	 m_bIsEnt = TRUE;
}

void CReadExport::GetDxfLayer()
{
}

void CReadExport::GetDxfEntities()
{
}
*/


/*
			char buf[256], tmp[2];
			int cursor = 0, packet=0, line=0;
			DWORD dwWrite;
			while (TRUE)
			{
				memset(buf, 0, 256);
				while (TRUE)
				{
					file.Read(tmp, 1);
					buf[packet++] = tmp[0];
					if (tmp[0] == '\n' || cursor+packet >= len)
						break;
				}				
				if (packet > 52)
					AfxMessageBox("OVERFLOW");
				m_pComm->Write(buf, packet, &dwWrite);
				cursor += packet;
				packet = 0;
				line++;
*/


/* 
BOOL CMyInOutEditDoc::OnOpenDocument(LPCTSTR lpszPathName)
{
 
    CFile *pFile = NULL;
    TRY {
        pFile = new CFile(lpszPathName, CFile::modeRead|CFile::shareDenyNone);
        ULONGLONG dwLength = pFile->GetLength();
        // 문자열길이 + 1만큼 할당해야 합니다.
        // 문자열의 끝은 항상 NULL이어야 합니다.
        char *pbuf = new char[dwLength+1];
        pFile->Read(pbuf,dwLength);
        pbuf[dwLength]=0; // 끝에 NULL을 붙여줍니다.
        m_Edit.SetWindowText(pbuf);
    }
    CATCH(CFileException, pEx)
    {
        pEx->ReportError();
    }
    AND_CATCH(CMemoryException,pEx)
    {
        AfxAbort();
    }
    END_CATCH
    if(pFile != NULL)
    {
        pFile->Close();
        delete pFile;
    }
    // TODO:  여기에 특수화된 작성 코드를 추가합니다.
    return TRUE;
}
 
BOOL CMyInOutEditDoc::OnSaveDocument(LPCTSTR lpszPathName)
{
    CFile *pFile = NULL;
    CString strbuf;
    TRY
    {
        pFile = new CFile(lpszPathName, CFile::modeCreate|CFile::modeWrite|CFile::shareDenyNone);
        m_Edit.GetWindowText(strbuf);
        // 읽어들인 문자열에서 코드를 구해야 합니다.
        pFile->Write(strbuf,sizeof(TCHAR)*strbuf.GetLength());
    }
    CATCH(CFileException, pEx)
    {
        pEx->ReportError();
    }
    AND_CATCH(CMemoryException,pEx)
    {
        AfxAbort();
    }
    END_CATCH;
    if(pFile != NULL)
    {
        pFile->Close();
        delete pFile;
    }
    // TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
    return TRUE;
}
*/