#include "stdafx.h"
#include "global_draw.h"
#include "readncdata.h"
#define USE_4AXIS 1
#define USE_UVSPM 2

CReadNCData::CReadNCData() 
{
	m_bIsSave = 0;
	m_bArcCenPt = FALSE;
	m_pGrp = NULL;
	m_NoGroup = 0;
}

/*		if(pDraw)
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
*/
CCl_Group * CReadNCData::Load(LPCTSTR stFilename,CDrawLinkArray * pDrawArr,int lay,int mode,int nFileType,double z_pos) 
{
	// TODO: Add your command handler code here
	CString str,str1;
	char * buf;
	m_pArray = pDrawArr;
	m_iMode = mode;
	m_layer = lay;
	m_nFileType = nFileType;
	m_dx = m_dy = curU = curV = m_dFeed = curX = curY = curZ = oldX = oldY = oldZ = m_add = 0.;
	arcK = arcL = 0;
	oldU = oldV = 1.e10;
	m_nSqc = "0";
//	curX = curY = curZ = oldX = oldY = oldZ = 1e10;
	m_bExellon = FALSE;
	m_bAbsolute = FALSE;
	m_bIsSkip = FALSE;
	m_DiaOff = CODE_DIR_COM_CANCEL;
	m_pArray->GetAt(0)->GetHeadCL()->RemoveAll();
	CDraw * pDraw,* pUV;
	m_pGrp = new CCl_Group();
	m_pGrp->GetCondition()->Initial();
	m_pGrp->GetCondition()->SetCuttingNo(1);
	m_pArray->GetAt(0)->GetHeadCL()->Add(m_pGrp);
//	if(m_iMode == 1)
//		m_pGrp = new CCl_Group();
	memset(linbuf,0,sizeof(linbuf));
	struct _stat st;
	if (_tstat(stFilename, &st) == 0)
	{
			long lSize = st.st_size;
			if(st.st_size == 0)
			{
				CString sTemp;
				sTemp.Format(_T("%s size = 0"),stFilename);
				AfxMessageBox(sTemp);
				return NULL;
			}
	}

	if((infile = _tfopen( stFilename, _T("rt") )) == NULL )
	{
		CString sTemp;
		sTemp.Format(_T("%s not opend)"),stFilename);
		AfxMessageBox(sTemp);
		return NULL;
	}
	fgets(linbuf,1024,infile);
	buf = strtok(linbuf,"\n");
	str = m_strCur = buf;
	m_pOrg = new CCl_Ele();
	m_pOrg->StoreNCString(&m_strCur);
	pDraw = new CLinePoint(CDPoint(curX,curY,curZ));
	pUV = pDraw->CreateEle();
	pUV->SetPoint(CDPoint(curU,curV,z_pos));
	m_pOrg->SetElement4(pUV);
	m_pOrg->SetElement(pDraw);
	m_pGrp->m_pArrIndiEle->Add(m_pOrg);
	m_pTail = m_pOrg;
	pDraw = NULL;
	do
	{
		fgets(linbuf,1024,infile);
		buf = strtok(linbuf,"\n");
		str =  m_strCur = buf;
		m_pEle = new CCl_Ele();
		ConvertCL2Element();
		if(m_bIsSave)
		{
			if(m_bIsSkip)
				curGCode = 1;  // G40일 경우 1로 셋팅한다.
			pDraw = AddElement();
		}
		if(pDraw == NULL)
		{
			pDraw = new CLinePoint(CDPoint(curX,curY,curZ));
			m_pEle->SetInMoveCode(FALSE);
			pUV = pDraw->CreateEle();
			pUV->SetPoint(CDPoint(curU,curV),TRUE);
		}
		else
		{
			m_pEle->SetInMoveCode(TRUE);
			pUV = pDraw->CreateEle();
			pUV->SetPoint(CDPoint(oldU,oldV,z_pos),TRUE);
			pUV->SetPoint(CDPoint(curU,curV,z_pos),FALSE);
		}

		m_pEle->SetElement(pDraw);
		pUV->SetOriginPoint(pUV->GetOriginPoint().x,pUV->GetOriginPoint().y,50.);
		m_pEle->SetElement4(pUV);
		m_pEle->SetDiaAddress(m_add);
		m_pEle->SetDiaCompensation(m_DiaOff);
		if(m_DiaOff != CODE_DIR_COM_CANCEL)
		{
			if(m_pTail->GetDiaCompensation() == CODE_DIR_COM_CANCEL)
				m_pEle->SetOffClearance(OFFSET_ZERO);
			else
				m_pEle->SetOffClearance(g_GetOffsetValue((int)m_add));
		}
		else
			m_pEle->SetOffClearance(OFFSET_ZERO);

		m_pEle->SetSequenceNo_ReadNc(m_NoGroup);
		switch(m_pEle->GetElement()->GetShapeType())
		{
			case ENT_POINT:
			{
				m_pEle->StoreNCString(&str);
			}break;
			default:
			{
				str1.Format(_T("G%d : %s"),m_pEle->GetDiaCompensation(),str);
				m_pEle->StoreNCString(&str1);
			}break;
		}
		m_pTail = m_pOrg->Add(m_pEle);

		m_bIsSave = FALSE;
		oldX = curX;
		oldY = curY;
		oldZ = curZ;
		oldU = curU;
		oldV = curV;
		arcI = 0.;
		arcJ = 0.;
		m_dFeed = 0.;
		pDraw = NULL;
		m_bRegister = FALSE;
	}while (!feof(infile));
  fclose(infile);
//	m_pGrp->OffsetNC();
 	return m_pGrp;
}


void CReadNCData::Load2EMT(LPCTSTR stFilename,CDrawLinkArray * pDrawArr,int lay,int mode,int nFileType) 
{
	// TODO: Add your command handler code here
	CString str,str1;
	char * buf;
	m_pArray = pDrawArr;
	m_iMode = mode;
	m_layer = lay;
	m_nFileType = nFileType;
	m_dx = m_dy = curU = curV = m_dFeed = curX = curY = curZ = oldX = oldY = oldZ = m_add = 0.;
	arcK = arcL = 0;
	oldU = oldV = 1.e10;
	m_nSqc = "0";
//	curX = curY = curZ = oldX = oldY = oldZ = 1e10;
	m_bExellon = FALSE;
	m_bAbsolute = FALSE;
	m_bIsSkip = FALSE;
	m_DiaOff = CODE_DIR_COM_CANCEL;
	CDrawLinkGroup * pGrp = m_pArray->GetAt(m_layer)->GetHead();

	CDraw * pDraw,* pUV;
	memset(linbuf,0,sizeof(linbuf));
	struct _stat st;
	if (_tstat(stFilename, &st) == 0)
	{
			long lSize = st.st_size;
			if(st.st_size == 0)
			{
				CString sTemp;
				sTemp.Format(_T("%s size = 0"),stFilename);
				AfxMessageBox(sTemp);
				return ;
			}
	}

	if((infile = _tfopen( stFilename, _T("rt") )) == NULL )
	{
		CString sTemp;
		sTemp.Format(_T("%s not opend)"),stFilename);
		AfxMessageBox(sTemp);
		return ;
	}
	fgets(linbuf,1024,infile);
	buf = strtok(linbuf,"\n");
	str = m_strCur = buf;
	pDraw = new CLinePoint(CDPoint(curX,curY,curZ));
	pDraw->SetLayer(m_layer);
	pDraw->SetColor(COLOR_GREEN);
	pGrp->Add(pDraw);
	if(m_nFileType & 1)
	{
		pUV = pDraw->CreateEle();
		pUV->SetPoint(CDPoint(curU,curV,0));
		pUV->SetLayer(m_layer);
		pUV->SetColor(COLOR_MAGENTA);
		pGrp->Add(pUV);
	}
	pDraw = pUV = NULL;
	do
	{
		fgets(linbuf,1024,infile);
		buf = strtok(linbuf,"\n");
		str =  m_strCur = buf;
		ConvertCL2Element();
		if(m_bIsSave)
		{
			if(m_bIsSkip)
				curGCode = 1;  // G40일 경우 1로 셋팅한다.
			pDraw = AddElement();
		}
		if(pDraw == NULL) continue;
		if(m_nFileType & USE_4AXIS)
		{
			pUV = pDraw->CreateEle();
			pUV->SetPoint(CDPoint(oldU,oldV,0),TRUE);
			pUV->SetPoint(CDPoint(curU,curV,0),FALSE);
		}

		pGrp->Add(pDraw);
		pDraw->SetLayer(m_layer);
		pDraw->SetColor(COLOR_GREEN);
		if(m_nFileType & USE_4AXIS)
		{
			pUV->SetLayer(m_layer);
			pUV->SetColor(COLOR_MAGENTA);
			pGrp->Add(pUV);
		}
		m_bIsSave = FALSE;
		oldX = curX;
		oldY = curY;
		oldZ = curZ;
		oldU = curU;
		oldV = curV;
		arcI = 0.;
		arcJ = 0.;
		m_dFeed = 0.;
		pDraw = NULL;
		m_bRegister = FALSE;
	}while (!feof(infile));
  fclose(infile);
//	m_pGrp->OffsetNC();
 	return ;
}

void CReadNCData::ConvertCL2Element(BOOL bSkip)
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

BOOL CReadNCData::GetGgroupCode() 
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
			case MOVE_LINE:
				{
					 curGCode = iCode;
				}break;
			case 0:
			case MOVE_ARC_CW:
			case MOVE_ARC_CCW:
			case 92:
				 curGCode = iCode;
				 break;
			case CODE_DIR_COM_CANCEL:
			{
				m_DiaOff = iCode;
				m_dx = m_dy = 0;
			}break;
			case CODE_DIR_COM_LEFT:
			case CODE_DIR_COM_RIGHT:
				m_DiaOff = iCode;		break;
			case 90: m_bAbsolute = TRUE;
				break;
			case 91: m_bAbsolute = FALSE;
				break;
			case 10:
			{
				m_bRegister = TRUE;
			}break;
			case 4:
					m_strCur.Empty();
		}
	}
	return bFind;
}

BOOL CReadNCData::GetCoordi(wchar_t ch) 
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
			case 'U':
			{
				bFind = TRUE;
				if(strTemp.Find('.') < 0)
					dCode = dCode / 1000;
				m_dx += dCode;
				if(m_nFileType & USE_UVSPM)
					curU = curX + m_dx;
				else
					curU = dCode + curX;
			}break;
			case 'K':
			{
				bFind = TRUE;
				if(strTemp.Find('.') < 0)
					dCode = dCode / 1000;
				arcK = dCode;
			}break;
			case 'V':
			{
				bFind = TRUE;
				if(strTemp.Find('.') < 0)
					dCode = dCode / 1000;
				m_dy += dCode;
				if(m_nFileType & USE_UVSPM)
					curV = curY + m_dy;
				else
					curV = dCode + curY;
			}break;
			case 'L':
			{
				bFind = TRUE;
				if(strTemp.Find('.') < 0)
					dCode = dCode / 1000;
				m_dx += dCode;
				arcL = dCode;
			}break;
			case 'X':
			{
				bFind = TRUE;
				if(strTemp.Find('.') < 0)
					dCode = dCode / 1000;
				if(m_bAbsolute)
						curU = curX = dCode;
				else
						curU = curX = dCode + oldX;
			}break;
			case 'Y':
			{
				bFind = TRUE;
				if(strTemp.Find('.') < 0)
					dCode = dCode / 1000;
				if(m_bAbsolute)
						curV = curY = dCode;
				else
						curV = curY = dCode + oldY;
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
			case 'H':
			{
				int cnt = m_strCur.Find('=');
				if(cnt  >= 0)
				{
					m_nNoRegist = dCode;
					m_bRegister = TRUE;
				}
				else
				{
					m_add = dCode;break;
				}
			}break;
			case 'D':
				m_add = dCode;break;
			case 'F':
				m_dFeed = dCode;break;
			case 'N':
			{
				m_nSqc = strTemp;
				m_NoGroup++;
			}break;
			case 'P':
				m_nNoRegist = dCode;break;
			case '=':
			{
				if(m_bRegister == TRUE)
				{
						g_SetOffsetValue((int)m_nNoRegist,dCode);
				}
			}break;
			case 'R':
			{
				if(m_bRegister == TRUE)
				{
					if(m_bAbsolute == TRUE)
						g_SetOffsetValue((int)m_nNoRegist,dCode);
					else
					{
						double val = g_GetOffsetValue((int)m_nNoRegist);
						val += dCode;
						g_SetOffsetValue((int)m_nNoRegist,val);
					}
				}
			}break;
		}
	}
	return bFind;
}

CDraw * CReadNCData::AddElement()
{
	CDraw * pDraw;
	pDraw = NULL;
	CString str;
	str = m_nSqc.Right(1);
	int no = _ttoi(str);

	no++;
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
				oldY = curY;
				oldZ = curZ;
				oldU = curU;
				oldV = curV;
			break;
			case MOVE_LINE_RAPID:
			{ 
				pDraw = new CLine(CDPoint(oldX,oldY,oldZ),CDPoint(curX,curY,curZ));
				pDraw->SetLineType(LINETYPE_HIDDEN);
			}break;
			case MOVE_LINE:
			{ 
				pDraw = new CLine(CDPoint(oldX,oldY,oldZ),CDPoint(curX,curY,curZ));
			}break;
			case MOVE_ARC_CW:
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
				pDraw = new CArc(ptCen,rad,sa,ea,DIR_CW);
				pDraw->SetColor(no);
			}break;
			case MOVE_ARC_CCW:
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
				pDraw = new CArc(ptCen,rad,sa,ea,DIR_CCW);
			}break;
		}
		if(pDraw)
		{
			if(curGCode == 0)
				pDraw->SetColor(COLOR_GRAY);
			else if(m_dFeed > 50.)
			{
				pDraw->SetColor(COLOR_GRAY);
				pDraw->SetLineType(LINETYPE_HIDDEN);
			}
			else
			{
				if(m_DiaOff == CODE_DIR_COM_LEFT)
					pDraw->SetColor(COLOR_GREEN);
				else if(m_DiaOff == CODE_DIR_COM_RIGHT)
					pDraw->SetColor(COLOR_MAGENTA);
				else
					pDraw->SetColor(COLOR_GRAY);
			}
		}
//		if(dFeed > 50.)
//			pDraw->SetColor(ELE_SLT_COLOR);
	}
	return pDraw;
}


void CReadNCData::ConvertNC2CL()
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
				m_dFeed = 0;
				break;
			}
		}
///////////////////////////// 0번 Layer의 요소를 CL 데이타로 바꾼다.
/*
		CDrawLinkGroup * pGroupEle = pFrame->m_pDoc->m_pDArray->GetAt(0);
		CDPoint ptStart = pGroupEle->GetAt(0)->m_ptOrigin;
		CDPoint ptNear = ((CLine*)pGroupEle->GetAt(0))->GetLinePoint();
		int ii = pGroupEle->GetNoOfEle();
		CDPoint ptEnd = ((CLine*)pGroupEle->GetAt(ii))->GetLinePoint();
		CCl_Group * pGroup = new CCl_Group();

		pGroupEle->RemoveAt(ii);
		pGroupEle->RemoveAt(0);
		pGroupEle->ChainElement(ptNear);
		pGroup->Element2CL(pGroupEle,ptNear,ptStart,ptEnd);
		pGroup->CreateAll_Condition();
		pGroup->Draw(pGroup->m_WireSetInfo.GetCuttingNo(),pGroup->m_ClStart.m_ptXY);
		pGroup->m_WireSetInfo.SetCuttingNo(iCutNo);
		for(int i = 8; i < 12; i++)
			pGroup->m_WireSetInfo.SetCutCondition(i,0.);
		pFrame->m_pDoc->m_pLink->GetAt(G_Layer)->InsertClGrp(pGroup);
		pFrame->m_pDoc->m_pDArray->DeleteGroupEle(0);
*/
////////////////////////////
	}
}

