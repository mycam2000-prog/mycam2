#include "stdafx.h"
#include "NC2EMT.h"


CNC2EMT::CNC2EMT() 
{
	m_bIsSave = 0;
	m_bArcCenPt = FALSE;
	m_pGrp = NULL;
}

void CNC2EMT::Load(LPCTSTR stFilename,CDrawLinkArray * pDrawArr,int lay,int mode,int nFileType) 
{
	// TODO: Add your command handler code here
	m_pArray = pDrawArr;
	m_iMode = mode;
	m_layer = lay;
	m_nFileType = nFileType;
	dFeed = curX = curY = curZ = oldX = oldY = oldZ = 0.;
	m_bExellon = FALSE;
	m_bAbsolute = FALSE;
	m_bIsSkip = FALSE;
	m_DiaOff = 40;
	m_pGrp = NULL;
//	if(m_iMode == 1)
//		m_pGrp = new CCl_Group();

	if((infile = _tfopen( stFilename, _T("rt") )) == NULL )
	{
		CString sTemp;
		sTemp.Format(_T("%s not opend)"),stFilename);
		AfxMessageBox(sTemp);
		return ;
	}
	if(m_nFileType == 6)
		fgets(linbuf,1024,infile);

	do
	{
		fgets(linbuf,1024,infile);
		m_strCur = linbuf;
		if(m_nFileType == 6)
		{
			m_strCur.Replace(',','Y');
			m_strCur.Insert(0,'X');
		}
		ConvertCL2Element();
		if(m_bIsSave)
		{
			if(m_bIsSkip)
				curGCode = 1;  // G40일 경우 1로 셋팅한다.
			AddElement();
			if(m_bIsSkip)
			{
				ConvertNC2CL();
				m_bIsSkip = FALSE;
			}
		}
		m_bIsSave = FALSE;
		oldX = curX;
		oldY = curY;
		oldZ = curZ;
		arcI = 0.;
		arcJ = 0.;
		dFeed = 0.;
	}while (!feof(infile));
  fclose(infile);
}

void CNC2EMT::ConvertCL2Element(BOOL bSkip)
{ // 한 라인을 분석하여 GCode와 좌표를 찾아 요소로 저장한다.
//	m_bIsSkip = FALSE;
	while(m_strCur.GetLength() > 1)
	{
		wchar_t cFirst = m_strCur.GetAt(0);
		m_strCur = m_strCur.Right(m_strCur.GetLength()-1);
		if(((cFirst == '(')) && (bSkip))
		{
			return;
		}
		else if(cFirst == 'G')
			GetGgroupCode();
		else
		{
			if(GetCoordi(cFirst))
				m_bIsSave = TRUE;
		}
	}
}

BOOL CNC2EMT::GetGgroupCode() 
{
	BOOL bFind = FALSE;
	CString strTemp;
	wchar_t cGcode;
	cGcode = m_strCur.GetAt(0);
	while((cGcode >= '0') && (cGcode <= '9'))
	{
		bFind = TRUE;
		strTemp = strTemp + cGcode;
		m_strCur = m_strCur.Right(m_strCur.GetLength()-1);
		cGcode = m_strCur.GetAt(0);
	}
	if(bFind)
	{
		int iCode;
		iCode = _ttoi(strTemp);

		switch (iCode)
		{
			case 1:
				{
					 curGCode = iCode;
				}break;
			case 0:
			case 2:
			case 3:
			case 92:
				 curGCode = iCode;
				 break;
			case 40:
			{
//				if(m_iMode == 1) 
//					m_bIsSkip = TRUE;
				m_DiaOff = iCode;
			}break;
			case 90: m_bAbsolute = TRUE;
				break;
			case 91: m_bAbsolute = FALSE;
				break;
			case 4:
					m_strCur.Empty();
		}
	}
	return bFind;
}

BOOL CNC2EMT::GetCoordi(wchar_t ch) 
{
	BOOL bFind = FALSE;
	CString strTemp;
	strTemp.Empty();
	wchar_t cCoordi;
	cCoordi = m_strCur.GetAt(0);
	if(cCoordi != 10)
	{
		while(((cCoordi >= '0') && (cCoordi <= '9'))
											|| (cCoordi == '+')	|| (cCoordi == '-')	|| (cCoordi == '.'))
		{
			bFind = TRUE;
			strTemp = strTemp + cCoordi;
			m_strCur = m_strCur.Right(m_strCur.GetLength()-1);
			if(m_strCur.GetLength() > 0)
				cCoordi = m_strCur.GetAt(0);
			else
				break;
		}
	}
	else
		bFind = TRUE;

	if(m_bExellon)
	{  // Exellon포맷(앞에서 4글자를 정수로 취한다.)
		bFind = TRUE;
		if(strTemp.IsEmpty())
			strTemp = "0.";
		else
		{
			if(strTemp.Find('.') < 0)
			{
				int lng = strTemp.GetLength();
				if(lng < 4)
				{  // X값 길이가 4보다 작을때 
					for(int ii = 0; ii < 4 - lng; ii++)
						strTemp += '0';
					strTemp += '.';
				}
				else
				{
					CString strInt = strTemp.Left(4);
					CString strReal = strTemp.Mid(4);
					strTemp = strInt + "." + strReal;
				}
			}
		}

	}

	if(bFind)
	{
		bFind = FALSE;
		double dCode;
		dCode = _ttof(strTemp);

		switch (ch)
		{
			case 'X':
				{
					bFind = TRUE;
					if(strTemp.Find('.') < 0)
						dCode = dCode / 1000;
					if(m_bAbsolute)
						 curX = dCode;
					else
						 curX = dCode + oldX;
				}break;
			case 'Y':
				{
					bFind = TRUE;
					if(strTemp.Find('.') < 0)
						dCode = dCode / 1000;
					if(m_bAbsolute)
						 curY = dCode;
					else
						 curY = dCode + oldY;
				}break;
			case 'Z':
				{
					bFind = TRUE;
					if(strTemp.Find('.') < 0)
						dCode = dCode / 1000;
					if(m_bAbsolute)
						 curZ = dCode;
					else
						 curZ = dCode + oldZ;
				}break;
			case 'I':
				{
					bFind = TRUE;
					if(strTemp.Find('.') < 0)
						dCode = dCode / 1000;
				  arcI = dCode;
				}break;
			case 'J':
				{
					bFind = TRUE;
					if(strTemp.Find('.') < 0)
						dCode = dCode / 1000;
					arcJ = dCode;
				}break;
			case 'F':
				dFeed = dCode;
		}
	}
	return bFind;
}

void CNC2EMT::AddElement()
{
	CDraw * pDraw;
	pDraw = NULL;
	if((m_nFileType == 5) || (m_nFileType == 6))
	{  // drill data
		pDraw = new CLinePoint(CDPoint(curX,curY,curZ));
		m_pArray->GetAt(m_layer)->GetHead()->Add(pDraw);
	}
	else
	{
		switch(curGCode)
		{
			case 92:
				oldX = curX;
				curY = curY;
				curZ = curZ;
			break;
			case 0:
			{ 
				pDraw = new CLine(CDPoint(oldX,oldY,oldZ),CDPoint(curX,curY,curZ));
				pDraw->SetColor(COLOR_GRAY);
				pDraw->SetLineType(LINETYPE_HIDDEN);
			}break;
			case 1:
			{ 
				pDraw = new CLine(CDPoint(oldX,oldY,oldZ),CDPoint(curX,curY,curZ));
				if(dFeed > 200.)
				{
					pDraw->SetColor(COLOR_GRAY);
					pDraw->SetLineType(LINETYPE_HIDDEN);
				}
				else
					pDraw->SetColor(COLOR_WHITE);
			}break;
			case 2:
			{
				CDPoint ptCen;
				if(m_bArcCenPt)
				{
					ptCen.x = arcI;
					ptCen.y = arcJ;
				}
				else
				{
					ptCen.x = oldX + arcI;
					ptCen.y = oldY + arcJ;
				}
				double sa,ea;
				sa = ptCen.Angle(CDPoint(oldX,oldY));
				ea = ptCen.Angle(CDPoint(curX,curY));
				double rad = ptCen.Length(CDPoint(oldX,oldY));
				pDraw = new CArc(ptCen,rad,sa,ea,0);
				pDraw->SetColor(COLOR_GREEN);
			}break;
			case 3:
			{
				CDPoint ptCen;
				if(m_bArcCenPt)
				{
					ptCen.x = arcI;
					ptCen.y = arcJ;
				}
				else
				{
					ptCen.x = oldX + arcI;
					ptCen.y = oldY + arcJ;
				}
				double sa,ea;
				sa = ptCen.Angle(CDPoint(oldX,oldY));
				ea = ptCen.Angle(CDPoint(curX,curY));
				double rad = ptCen.Length(CDPoint(oldX,oldY));
				pDraw = new CArc(ptCen,rad,sa,ea,1);
				pDraw->SetColor(COLOR_MAGENTA);
			}break;
		}
		if(pDraw)
		{
			if(m_iMode == 1)
			{
				pDraw->SetLayer(m_layer);
//				m_pEle = new CCl_Ele(pDraw);
				m_pArray->GetAt(m_layer)->GetHead()->Add(pDraw);
			}
			else
			{
				pDraw->SetLayer(m_layer);
				m_pArray->GetAt(m_layer)->GetHead()->Add(pDraw);
			}
		}
//		if(dFeed > 50.)
//			pDraw->SetColor(ELE_SLT_COLOR);
	}
}


void CNC2EMT::ConvertNC2CL()
{
	if(m_iMode == 1)
	{
		int iCutNo = 1;
		int iNo;
		while(!feof(infile) && (curGCode != 0))
		{
			fgets(linbuf,2048,infile);
			m_strCur = linbuf;
			iNo = m_strCur.Find(_T("G40"));
			if(m_strCur.Find(_T("G40")) > -1)
				iCutNo++;
			ConvertCL2Element(FALSE);
			oldX = curX;
			oldY = curY;
			oldZ = curZ;
			arcI = 0;
			arcJ = 0;
			if(m_strCur.Find(_T("G00")) > -1)
			{
				dFeed = 0;
				break;
			}
		}
	}
}

