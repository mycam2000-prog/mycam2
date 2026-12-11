// PostProcessor.cpp: implementation of the PostProcessor class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include <vector>
#include "WirePostListSetup.h"

#include "PostProcessor.h"

#include "global_wire.h"
#include "../mydraw/global_draw.h"

#include "../MyDraw/Spline_NURBS.h"
#include "../MyDraw/lwpolyline.h"
#include "../mydraw/databasedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CPostProcessor::CPostProcessor(int mode)
{
	postdlg = NULL;
	m_bRestCut = FALSE;
	m_strNULL.Empty();
	m_nMachType = mode;
	m_pClOld = NULL;
////////////////////////////////////
	m_bLockFound = TRUE;
	m_GCodeOld = 9999;
	m_bDiaCom = FALSE;
//	m_strWrite.Empty();
	m_bRvsCut = FALSE;
	m_nCutCLNo = 0;
	m_nDiaComOld = -1;
	m_DirTaper =CODE_DIR_TAPER_OFF;
	m_lng_V = m_lng_U = 0.;
	m_bWindow = FALSE;
	m_iLBtnCount = 0;
	InitMsg();
	InitCmdMap();
	CString szdefault = AfxGetApp()->GetProfileString(_T("POST"), _T("MachName"),_T("mycam"));
	}


CPostProcessor::~CPostProcessor()
{
	if(postdlg != NULL)
	{
		postdlg->m_dlgGeneral.m_psHeaderArr->RemoveAll();
		delete postdlg->m_dlgGeneral.m_psHeaderArr;
		delete postdlg;
	}
}

void CPostProcessor::InitMsg()
{
	SetCreateMessage(0,IDS_MESSAGE_CL_82);
	SetCreateMessage(1,IDS_MESSAGE_CL_63);
}

void CPostProcessor::InitCmdMap()
{
  if (!m_cmdMap.empty()) return;
  m_cmdMap[_T("Z1")] = &CPostProcessor::OnZ1;
  m_cmdMap[_T("Z2")] = &CPostProcessor::OnZ2;
  m_cmdMap[_T("Z5")] = &CPostProcessor::OnZ5;
  m_cmdMap[_T("MG")] = &CPostProcessor::OnMessage;
  m_cmdMap[_T("X")] = &CPostProcessor::On_2Axis_X;
  m_cmdMap[_T("I")] = &CPostProcessor::On_2Axis_I;
  m_cmdMap[_T("SWP")] = &CPostProcessor::On_ShortWorkPiece;
  m_cmdMap[_T("TLNG")] = &CPostProcessor::On_TotalLength;
  m_cmdMap[_T("SLNG")] = &CPostProcessor::On_RemainLength;
}

///////////////////////////////////////////////////////////////////
// 와이어 포스트 프로세서 루틴
void CPostProcessor::PostExec()
{
	BOOL block = TRUE;
//	block = Checklock();
#ifndef _DEBUG
	block = Checklock();
	if(block == FALSE)
	{
		AfxMessageBox(_T("Lock not found. Check your USB port."));
		return;
	}
#endif
	if(block == TRUE)
	{
		switch(m_nMachType)
		{
			case WIRE_SAVE:
			{
				WriteCommon();	
			}break;
		}
		g_SendMessage_VIEW(EXEC_CUT_INFO,NULL);
	}
}

BOOL CPostProcessor::SetMachine(HWND hwnd,CString szMachName)
{
	BOOL bOk = FALSE;
	SetActiveWindow(hwnd);
	postdlg = new CWirePostListSetup(m_nMachType,szMachName);
	if(postdlg->DoModal() == IDOK)
	{
		bOk = TRUE;
		m_bWindow = postdlg->IsWindowOnly();
		if(m_bWindow == TRUE)
		{
			SendMessageCommand(MSG_COMMAND,GetCreateMessage(0));
		}
		else
			PostExec();
	}
	else
		bOk = FALSE;

  return bOk;
}

CString CPostProcessor::ConvertAgieFormat(CString strPre, CString strformat,double coordi)
{
	CString strAgie;
	if(postdlg->GetAgieWirtePeriode() == 1)
	{
		strAgie.Format(strformat,fabs(coordi));
		int n = strAgie.Find('.');
		if(n == 1)
			strAgie = _T("00") + strAgie;
		else if(n == 2)
			strAgie = _T("0") + strAgie;
		if(coordi < 0)
		{  // 값이 0보다 작을때
			strAgie = _T("-") + strAgie;
		}
		else
		{
			strAgie = _T("+") + strAgie;
		}
	}
	else
		strAgie.Format(strformat,coordi);

	strAgie = strPre + strAgie;
	g_RemoveTail_Str(strAgie);
	return strAgie;
}

void CPostProcessor::WriteFile(CString cmtOrg, CString num2str, BOOL bApp,BOOL bSpace,BOOL bRapid)
{
	CString strLeft,strRight,cmt;
	int index;
	cmtOrg.TrimRight();
	num2str.TrimLeft();
	cmt = cmtOrg + num2str;
	index = cmt.GetLength();
	if(bSpace)
	{
		cmt.TrimLeft();
		cmt.TrimRight();
	}
	index = cmt.GetLength();

	index = cmt.Find('$');
	if(index > -1)
	{
		strLeft = cmt.Left(index-1);
		strRight = cmt.Mid(index+1);
		cmt = strLeft + strRight;
	}

	BOOL bFirst = TRUE;
	CString strLineFeed = postdlg->GetEOBCode();
	int aa = strLineFeed.GetLength();
	if(strLineFeed.GetLength() == 0)
		strLineFeed = ";";
	index = cmt.Find(strLineFeed[0]); 
	int jj;
	do
	{
//		if(index > -1)
//		{
			strLeft = cmt.Left(index);
			jj = m_strWrite.Find('@');
			if(jj > -1)
			{	
				m_strWrite.SetAt(jj,' ');
				m_strWrite = strLeft + m_strWrite;
				if(m_strWrite.Find('@') > 0)
				{
					m_strWrite.SetAt(m_strWrite.Find('@'),';');
					cmt = m_strWrite + ';';
					index = cmt.Find(strLineFeed[0]); 
					m_strWrite = m_strWrite.Left(index);
				}
			}
			else if(m_strWrite.IsEmpty())
			{
				m_strWrite = strLeft;
			}
			else
				m_strWrite += strLeft;

			int lng = cmt.GetLength();
			if((index+1) < cmt.GetLength())
				cmt = cmt.Mid(index+1);
			else
				cmt.Empty();

			CString str;
			switch(postdlg->m_dlgGeneral.GetCutOutputMode())
			{
				case 1:
				{
					m_numberSqc += postdlg->m_dlgGeneral.GetSequeanceIncrNo();
					str.Format(_T("%d"),m_numberSqc);
					if((postdlg->GetSequanceFormatNo() > 0) && (str.GetLength() > postdlg->GetSequanceFormatNo()))
					{
						str = _T("0");
						m_numberSqc = 0;
					}

					int nTemp = postdlg->GetSequanceFormatNo();
					for(int j = str.GetLength(); j < nTemp; j++)
						str = '0' + str;
			
					if(m_nAgieSplit == 1)
						str = postdlg->GetAgieAdjustSqcCode() + str; //시퀀스 대신 콜론(:)을 출력
					else if(m_nAgieSplit == 2)
						str = postdlg->GetAgieAddBlockSkip() + postdlg->GetSequanceSymbolHead() + str; // (/)코드를 삽입한다.
					else
						str = postdlg->GetSequanceSymbolHead() + str + postdlg->GetSequanceSymbolTail();
				}break;
				case 2:
				{
					break;
					if(bFirst)
					{
						if(bApp)
						{
							if(m_pGrpCur->GetCutType() == CIRCLE_CUT)
							{
								if(postdlg->IsWriteCircleInfo())
								{
									double rad;
									if(m_pGrpCur->GetCondition()->IsCorelessCut())
										rad = m_pGrpCur->GetPostprocessEle(1,4)->GetRadius()*2.;
									else
										rad = m_pGrpCur->GetPostprocessEle(0,4)->GetRadius()*2.;
									rad = m_pGrpCur->GetAt(0)->GetElement()->GetRadius() * 2;
									str.Format(_T("(DIA = %0.3f CUTNO = %d);"),rad,m_nCutCLNo+1);
								}
							}
						}
					bFirst = FALSE;
					}
				}break;
/*				
				case 2:
				{  // 시작점 마다 출력
					if(bFirst)
					{
						if(bApp)
						{
							int No;
							No = m_nCutCLNo;
							if(postdlg->GetSequanceSymbolHead() == '0')
								fprintf(m_file,"\n");

							m_numberSqc = 10 * (m_noSqc -1) + postdlg->m_dlgGeneral.GetSequeanceNo();

							CString strNo;
							if(bRapid)
							{
								if(postdlg->IsWriteRapidSequence() == TRUE)
								{
									strNo.Format(_T("%d"),m_numberSqc-1);
								}
								else
								{
									str.Empty();
									break;
								}
							}
							else
								strNo.Format(_T("%d"),m_numberSqc+No);
		//						strNo.Format("%d",m_numberSqc+m_nCutCLNo);

								int nTemp = postdlg->GetSequanceFormatNo();
								for(int j = strNo.GetLength(); j < nTemp; j++)
									strNo = '0' + strNo;
								if(bRapid)
									str.Format(_T("%s%s%s"),postdlg->GetSequanceSymbolHead(),strNo,postdlg->GetSequanceSymbolTail());
								else
								{
									if(m_pGrpCur->GetCutType() == CIRCLE_CUT)
									{
										if(postdlg->IsWriteCircleInfo())
										{
											double rad;
											if(m_pGrpCur->GetCondition()->IsCorelessCut())
												rad = m_pGrpCur->GetPostprocessEle(1,4)->GetRadius()*2.;
											else
												rad = m_pGrpCur->GetPostprocessEle(0,4)->GetRadius()*2.;
											str.Format(_T("%s%s%s(DIA = %0.3f CUTNO = %d);"),postdlg->GetSequanceSymbolHead(),strNo,postdlg->GetSequanceSymbolTail(),
																			rad,m_nCutCLNo+1);
											}
											else
												str.Format(_T("%s%s%s"),postdlg->GetSequanceSymbolHead(),strNo,postdlg->GetSequanceSymbolTail());
									}
									else
									{
										str.Format(_T("%s%s%s"),postdlg->GetSequanceSymbolHead(),strNo,postdlg->GetSequanceSymbolTail());
									}
								}
						}
						bFirst = FALSE;
					}
				}break;
*/
				case 3:
				{  //  그룹 출력
					if(m_nCutCLNo == 0)
					{
						if(postdlg->GetSequanceSymbolHead() == '0')
						  fprintf(m_file,"\n");
						m_numberSqc = ((m_noSqc -1) * postdlg->m_dlgGeneral.GetSequeanceIncrNo()) + postdlg->m_dlgGeneral.GetSequeanceNo();

						strLeft.Format(_T("%d"),m_numberSqc);
						int nTemp = postdlg->GetSequanceFormatNo();
						for(int j = strLeft.GetLength(); j < nTemp; j++)
							strLeft = '0' + strLeft;

						str.Format(_T("%s%s%s"),postdlg->GetSequanceSymbolHead(),strLeft,postdlg->GetSequanceSymbolTail());
						bFirst = FALSE;
					}
				}break;
				case 4:
				{  //  그룹 출력
					if(bApp && bFirst)
					{
//						fprintf(m_file,GetSubPGReturnCode()+"\n");
						if(postdlg->GetSequanceSymbolHead() == '0')
						  fprintf(m_file,"\n");

						strLeft.Format(_T("%d"),m_numberSqc);
						int nTemp = postdlg->GetSequanceFormatNo();
						for(int j = strLeft.GetLength(); j < nTemp; j++)
							strLeft = '0' + strLeft;

						str.Format(_T("%s%s%s%s"),postdlg->GetSubPGReturnCode(),postdlg->GetSequanceSymbolHead(),strLeft,postdlg->GetSequanceSymbolTail());
						m_numberSqc += postdlg->m_dlgGeneral.GetSequeanceIncrNo();
						bFirst = FALSE;
					}
				}break;
				default:
				{
					str.Empty();
					break;
				}
			}

			if(postdlg->m_dlgGeneral.GetCutOutputMode())
			{
				jj = str.Find(strLineFeed[0]);
				if(jj >= 0)
				{
					while(jj >= 0)
					{
						strLeft = str.Left(jj);
						fprintf(m_file,strLeft+"\n");
						str = str.Mid(jj+1);
						jj = str.Find(strLineFeed[0]);
					}
				}
				else if((m_strWrite.GetLength() > 0) && (m_strWrite.GetAt(0) != '%'))
					m_strWrite = str + m_strWrite;
			}
			if((m_nCutCLNo > 0) && (postdlg->m_dlgGeneral.IsOptionalStop()) && (m_strWrite.GetLength() > 1))
			{
				if(!m_bRestCut)
					m_strWrite = postdlg->GetOptionalStopCode() + m_strWrite;
			}

			if(m_strWrite.GetLength() > 0)
				m_strWrite = postdlg->GetAppendHeadBlock() + m_strWrite + postdlg->GetAppendTailBlock();

///////////////////////////
			m_strWrite.Trim();
      if(!m_strWrite.IsEmpty())
      {
				int mode = 0;  // 0=문자 1=숫자 2=숫자진행중 3=space
				CString strData;
				strData.Empty();
				for (int i = 0; i < m_strWrite.GetLength() ; i++) 
				{
          CString sChar =m_strWrite.Mid(i, 1);
					switch(mode)
					{
						case 0:
						{
		          if(sChar.FindOneOf(_T("/")) == 0)
								strData += sChar;
							else if(sChar.FindOneOf(_T("(")) == 0)
							{
								mode = 3;
								strData += sChar;
							}
							else if(sChar.FindOneOf(_T("N")) == 0)
							{
								mode = 1;
								strData += sChar;
							}
		          else if(sChar.FindOneOf(_T("-+1234567890. ")) < 0)
							{
								mode = 1;
								strData += sChar;
							}
						}break;
						case 1:
						{
		          if(sChar.FindOneOf(_T("-+1234567890")) >= 0)
							{
								mode = 2;
							}
							strData += sChar;
						}break;
						case 2:
						{
		          if(sChar.FindOneOf(_T(".1234567890")) >= 0)
							{
								mode = 2;
								strData += sChar;
							}
							else if(sChar.FindOneOf(_T(" ")) >= 0)
							{
								mode = 0;
								strData += sChar;
							}
							else if(sChar.FindOneOf(_T("(")) == 0)
							{
								mode = 3;
								strData += sChar;
							}
							else
							{//명령어
								strData = strData + _T(" ") + sChar;
								mode = 1;
							}
						}break;
						case 3:
						{
							strData += sChar;
		          if(sChar.FindOneOf(_T(")")) >= 0)
								mode = 0;
						}break;
					}
				}
				if(strData == "%")
					strData += "%";
				fprintf(m_file,strData+"\n");
TRACE(_T("%s\n"),strData);
				m_strWrite.Empty();
      }
			else
			{
				if(postdlg->IsRemoveBlank() == FALSE)
					 fprintf(m_file,"\n");
			}
			index = cmt.Find(strLineFeed[0]); 
			if(index < 0)
				break;
//		}
	}while(cmt.GetLength() > 0);
	int ii = cmt.GetLength();
	if(cmt.GetLength() > 0)
		m_strWrite += cmt;
}

void CPostProcessor::OnZ1(PostCtx& c)
{
    c.handled = true;
    if (postdlg->IsPrintZHeight() != TRUE) return;
    double dNew = m_pGrpCur->GetTaperHt();
    if (m_z1 != dNew) {
        m_z1 = dNew;
        c.strReal.Format(c.strPre + m_strDecimal, m_z1);
    }
}

void CPostProcessor::OnZ2(PostCtx& c)
{
    c.handled = true;
    if (postdlg->IsPrintZHeight() != TRUE) return;
    double dNew = m_pGrpCur->GetEDMHt();
    if (m_z2 != dNew) {
        m_z2 = dNew;
        c.strReal.Format(c.strPre + m_strDecimal, m_z2);
    }
}

void CPostProcessor::OnZ5(PostCtx& c)
{
    c.handled = true;
    if (postdlg->IsPrintZHeight() != TRUE) return;
    // 버그 수정: 비교와 대입이 같은 값을 쓰도록 통일
    double dNew = m_pGrpCur->GetTaperEndHt() + postdlg->m_dlgGeneral.GetHeightZ5();
    if (m_z5 != dNew) {
        m_z5 = dNew;
        c.strReal.Format(c.strPre + m_strDecimal + "%s", m_z5, postdlg->GetEOBCode());
    }
}
void CPostProcessor::OnMessage(PostCtx& c)
{
    c.handled = true;
		if(postdlg->m_dlgGeneral.m_strCmt.GetLength() > 0)
	    c.strReal.Format(_T("(%s);"), postdlg->m_dlgGeneral.m_strCmt);
		else
			c.strReal.Empty();
}

void CPostProcessor::On_2Axis_X(PostCtx& c)
{
   c.handled = true;
	if((c.bIsModal) && (fabs(m_ptOld.x - c.pt.x) < 0.0001))
		c.strReal.Empty();
	else
	{
			c.NcReal = c.pt.x - m_orgX;
			if(fabs(c.NcReal) <= 0.00001)
				c.NcReal = 0.;
			c.strReal = ConvertAgieFormat(c.strPre,m_strDecimal,c.NcReal);
	}
}

void CPostProcessor::On_2Axis_I(PostCtx& c)
{
	c.handled = true;
	if((c.bIsModal) && (fabs(m_ptOld.x - c.pClEle->GetCenterPoint().x) < 0.0001))
		c.strReal.Empty();
	else
	{
		c.NcReal = c.pClEle->GetCenterPoint().x - m_ptOld.x;
		if(fabs(c.NcReal) <= 0.00001)
			c.NcReal = 0.;
		c.strReal = ConvertAgieFormat(c.strPre,m_strDecimal,c.NcReal);
	}
}

void CPostProcessor::On_ShortWorkPiece(PostCtx& c)
{
	c.handled = true;
	if(postdlg->m_dlgGeneral.m_bCutLength)   // 가공길이 출력
	{
		HEADER_UNIT data,unit;
		memset(&data,0,sizeof(HEADER_UNIT));
		memset(&unit,0,sizeof(HEADER_UNIT));
		double lng = unit.lngsmall = g_GetLength_Short();
		g_GetArrayWire()->CalculateData_Transaction(&unit,&data);
		c.strReal.Format(_T("(Sub %0.1fmm workpieces %d);"),unit.lngsmall,(int)data.addRate[UNIT_SHORT]);
	}
}
void CPostProcessor::On_TotalLength(PostCtx& c)
{
	c.handled = true;
	CClLinkList * pList;
	pList = GetCurrentList();
	if(pList == NULL) return;
	if(postdlg->m_dlgGeneral.m_bCutLength)   // 가공길이 출력
	{
		c.strReal.Format(_T("(Total length %0.2f);"),pList->GetLinkLength1st(LNG_CL));
	}
	if(postdlg->GetMainInitialCode().GetLength() > 0)
		WriteFile(postdlg->GetMainInitialCode(),postdlg->GetEOBCode());  //mirror/rotate etc.. 취소 
}
void CPostProcessor::On_RemainLength(PostCtx& c)
{
	c.handled = true;
	if(postdlg->m_dlgGeneral.m_bCutLength)   // 가공길이 출력
	{
		HEADER_UNIT data,unit;
		memset(&data,0,sizeof(HEADER_UNIT));
		memset(&unit,0,sizeof(HEADER_UNIT));
		double lng = unit.lngsmall = g_GetLength_Short();
		g_GetArrayWire()->CalculateData_Transaction(&unit,&data);
		c.strReal.Format(_T("(Remaining length %0.1f);"),data.addRate[UNIT_LNG]);
	}
}

CString CPostProcessor::ConvertPost(int nNo,CString str1stEle,CString str2ndEle,CDPoint pt, int GCodeCur, BOOL bIsModal, CCl_Ele * pClEle,BOOL bApp,short int nStart,short int nEnd)
{
 double NcReal;
 double dUX = 0.;
 double dUY = 0.;
 int nFind = 0;
 CString CMD,strPre;
 CString strNC;
 strNC.Empty();

#ifndef _DEBUG   // release mode 에서만 실행한다.
	if(!m_bLockFound)
		m_strDecimal = "%0.1f";
#endif
BOOL bTapDir = FALSE;


 for(int j = nStart; j < nEnd; j++)
 {
   strPre = postdlg->GetPreCommand(nNo,j);
	 CMD = postdlg->GetCommand(nNo,j);
	 CString strTemp,strReal;
	 int nTemp,lng;
	 strReal.Empty();
	 NcReal = -999999.;

		bool bHandledByMap = false;
		{
				std::map<CString, CmdFn>::iterator it = m_cmdMap.find(CMD);
				if (it != m_cmdMap.end())
				{
						PostCtx ctx(strNC);
						ctx.nNo = nNo;  ctx.pt = pt;  ctx.GCodeCur = GCodeCur;
						ctx.bIsModal = bIsModal;  ctx.pClEle = pClEle;  ctx.bApp = bApp;
						ctx.strPre = strPre;  ctx.CMD = CMD;
						ctx.dUX = dUX;  ctx.dUY = dUY;

						(this->*(it->second))(ctx);

						if (ctx.handled)
						{
								strReal = ctx.strReal;
								dUX = ctx.dUX;   // UX/UY 핸들러를 나중에 옮길 때를 위해
								dUY = ctx.dUY;
								bHandledByMap = true;
						}
				}
		}
	if (!bHandledByMap)
	{
	 if((CMD == "LD") || (CMD == "MLD"))
	 {  // 샤밀에서 Land부 높이
	   if(m_pGrpCur->GetCondition()->IsTaperCutOne() || m_pGrpCur->Is4AxisCut())
		 {
			 NcReal = postdlg->m_dlgGeneral.GetProductHeight() - m_pGrpCur->GetCondition()->GetLandHeight();
			 if(CMD == "MLD")
				 NcReal = -NcReal;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
		 else
			 strReal.Empty();
	 }
 	  else if(CMD == "Z1")
		{
//		 if((bIsModal) && (fabs(m_ptOld.x - pt.x) < 0.0001))
//			 strReal.Format(strPre+"%d",m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo)+40);
			if(postdlg->IsPrintZHeight() == TRUE)
			{
				 if(m_z1 != (m_pGrpCur->GetTaperHt()/*+postdlg->m_dlgGeneral.GetHeightZ1()*/))
				 {
					 m_z1 = m_pGrpCur->GetTaperHt();
					 strReal.Format(strPre+m_strDecimal,m_z1);
				 }
			}
		}
 	  else if(CMD == "Z2")
		{
//		 if((bIsModal) && (fabs(m_ptOld.x - pt.x) < 0.0001))
//			 strReal.Format(strPre+"%d",m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo)+40);
			if(postdlg->IsPrintZHeight() == TRUE)
			{
				 if(m_z2 != m_pGrpCur->GetEDMHt())
				 {
					 m_z2 = m_pGrpCur->GetEDMHt();
					 strReal.Format(strPre+m_strDecimal,m_z2);
				 }
			}
		}
 	  else if(CMD == "Z3")
		{
		}
 	  else if(CMD == "Z5")
		{
//		 if((bIsModal) && (fabs(m_ptOld.x - pt.x) < 0.0001))
//			 strReal.Format(strPre+"%d",m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo)+40);
			if(postdlg->IsPrintZHeight() == TRUE)
			{
				 if(m_z5 != m_pGrpCur->GetTaperEndHt()/*+postdlg->m_dlgGeneral.GetHeightZ5())*/)
				 {
					 m_z5 = m_pGrpCur->GetTaperEndHt()+postdlg->m_dlgGeneral.GetHeightZ5();
					 strReal.Format(strPre+m_strDecimal+"%s",m_z5,postdlg->GetEOBCode());
				 }
			}
		}
		else if(CMD == "LF")
		{
			if(!strNC.IsEmpty())
			{
				if(strPre.IsEmpty())
					strNC += ';';
				else
					strNC = strNC + strPre;
			}
		}
	 else if(CMD == "BRK")
	 {  // 샤밀에서 Land부 제품높이
		 if(m_pGrpCur)
		 {
			 if(pClEle->GetElement()->GetShapeType() == ENT_POINT)
			 {
				 if(m_pGrpCur->m_pReverse)
					 strReal = postdlg->GetBreakCode(m_pGrpCur->m_pReverse->GetCondition()->GetThreadType(m_noMach)),m_strNULL;
				 else
					 strReal = postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL;
			 }
			 else
			 {
				 if(pClEle->IsPause() == STR_WIRE_BREAK)
					 strReal = postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL;
			 }
		 }
	 }
	 else if(CMD == "THD")
	 {  // 샤밀에서 Land부 제품높이
		 strReal = postdlg->GetThreadCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL;
	 }
	 else if(CMD == "WCT")
	 {  // 샤밀에서 Land부 제품높이
		 strReal = postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL;
	 }
	 else if(CMD == "HT")
	 {  // 샤밀에서 Land부 제품높이
		 NcReal = postdlg->m_dlgGeneral.GetProductHeight();
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "PDHT")
	 {  // 샤밀에서 Land부 제품높이
		 NcReal = postdlg->m_dlgGeneral.GetProductHeight() + m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo);
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "IMOVHT")
	 {  // 샤밀에서 Land부 증분 이송 높이
		 NcReal = postdlg->m_dlgGeneral.GetMoveHeight(); // +m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo);
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "ICUTHT")
	 {  // 샤밀에서 Land부 높이
		 NcReal = postdlg->m_dlgGeneral.GetCutHeight() + m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo);
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "AMOVHT")
	 {  //샤밀에서 급속 이동 높이
		 NcReal = postdlg->m_dlgGeneral.GetRapidMoveHeight();
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "ACUTHT")
	 {  // 샤밀에서 가공 높이
		 NcReal = postdlg->m_dlgGeneral.GetCutMoveHeight() + m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo);
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "EDMHT")
	 {  // 샤밀에서 Land부 제품높이
		 if(m_pGrpCur->GetCondition()->GetFeedrate(m_nCutCLNo) != 0)
		 {
			 NcReal = m_pGrpCur->GetCondition()->GetFeedrate(m_nCutCLNo);
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
		 else
		 {
			 NcReal = postdlg->m_dlgGeneral.GetCutMoveHeight();
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "UN")
	{
//		NcReal = postdlg->GetUnitAbsIncr();
//	  strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 strReal += postdlg->GetUnitAbsIncr();
	 }
	 else if(CMD == "REP")
	 {  // reference면 높이 (J)
		 if(m_pGrpCur)
		 {
			 NcReal = postdlg->m_dlgGeneral.GetReferenceHeight()+m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo);
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
		 else
		 {
			 NcReal = postdlg->m_dlgGeneral.GetReferenceHeight();
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "NDP")
	 {  // reference면 까지 높이 - second plan에서 (I)
		 if(m_pGrpCur)
		 {
			 NcReal = postdlg->m_dlgGeneral.GetProductHeight() - (postdlg->m_dlgGeneral.GetReferenceHeight() + m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo));
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
		 else
		 {
			 NcReal = postdlg->m_dlgGeneral.GetProductHeight() - postdlg->m_dlgGeneral.GetReferenceHeight();
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "Z")
	 {
		 NcReal = pt.z;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if((CMD == "X") || (CMD == "MX"))
	 {
		 if((bIsModal) && (fabs(m_ptOld.x - pt.x) < 0.0001))
			 strReal.Empty();
		 else
		 {
				 NcReal = pt.x - m_orgX;
				 if(CMD == "MX")
					 NcReal = -NcReal;
				 if(fabs(NcReal) <= 0.00001)
					 NcReal = 0.;
				 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
   else if(CMD == "4X")
   {
		 NcReal = pClEle->GetXYPoint4().x - m_orgX;
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
   else if(CMD == "UX")
   {
		if(!pClEle)
			NcReal = 0.;
		else
		{
			double _4dist = pClEle->GetXYPoint().Length(pClEle->GetXYPoint4());
			double _4ang,_4zzz,_4exdist,_4vec;
			if(_4dist != 0)
				{
					_4ang = atan(m_dDistWork /_4dist);
					_4zzz = sin(_4ang) / cos(_4ang);
				 _4exdist = (m_dDistLower / _4zzz);
				}
			 else 
				 _4exdist = 0;
			 _4vec = pClEle->GetXYPoint4().Angle(pClEle->GetXYPoint());
			 NcReal = (pClEle->GetXYPoint().x - m_orgX) + cos(_4vec) * _4exdist;
			 dUX = NcReal;
		}
		if(fabs(NcReal) <= 0.00001)
		 NcReal = 0.;
		strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
   }
   else if(CMD == "VX")
   {  // 아지에서 복귀 X 벸터
		 double ang;
		 ang = m_pClOld->GetAngle(TRUE);
		 NcReal = cos(ang);
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
   }
   else if(CMD == "VY")
   {   // 아지에서 복귀 Y 벸터
		 double ang;
		 ang = m_pClOld->GetAngle(TRUE);
		 NcReal = sin(ang);
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
  }
	else if(CMD == "AGU")
	{  // 아지에서 좌우 각도
/*		double l,xl,ang,ang2,vec;
		l = pClEle->GetXYPoint().Length(pClEle->GetXYPoint4());
		ang = pClEle->GetXYPoint().Angle(pClEle->GetXYPoint4());
	  if(pClEle->GetMoveType() == MOVE_LINE)
		{
			if((m_pGrpCur->m_pClElement == pClEle) || (nNo == 43))
				vec = pClEle->GetXYPoint().Angle(m_pGrpCur->m_pClElement->m_pNext->GetXYPoint());
			else
				vec = m_pClOld->GetXYPoint().Angle(pClEle->GetXYPoint());
		}
		else
			vec = pClEle->GetArcAngle();
		ang = pClEle->GetXYPoint().Angle(pClEle->GetXYPoint4()) + PI;
		ang2 = pFrame->m_pMath->BetweenAngWireRad(vec,ang);
*/
/*
		if(m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo) == OFFSET_RIGHT)
			ang2 += (PI / 2.);
		else if(m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo) == OFFSET_LEFT)
			ang2 -= (PI / 2.);
*/
/*		xl = l * sin(ang2);

		NcReal = atan(xl / postdlg->m_dlgGeneral.GetProductHeight()) * PI_DEG * 10;
		
		if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
*/
	}
	else if(CMD == "AGV")
	{  // 아지에서 전후 각도
/*
		CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
		double l,xl,ang,ang2,vec;
		l = pClEle->GetXYPoint().Length(pClEle->GetXYPoint4());
		ang = pClEle->GetXYPoint().Angle(pClEle->GetXYPoint4());
	  if(pClEle->GetMoveType() == MOVE_LINE)
		{
			if((m_pGrpCur->m_pClElement == pClEle) || (nNo == 43))
				vec = pClEle->GetXYPoint().Angle(m_pGrpCur->m_pClElement->m_pNext->GetXYPoint());
			else
				vec = m_pClOld->GetXYPoint().Angle(pClEle->GetXYPoint());
		}
		else
			vec = pClEle->GetArcAngle();
		ang = pClEle->GetXYPoint().Angle(pClEle->GetXYPoint4());
		ang2 = pFrame->m_pMath->BetweenAngWireRad(vec,ang);
*/
		/*
		if(m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo) == OFFSET_RIGHT)
			ang2 += (PI / 2.);
		else if(m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo) == OFFSET_LEFT)
			ang2 -= (PI / 2.);
*/
//		xl = l * cos(ang2);
/*
		xl = l * cos((PI-ang2));

		NcReal = atan(xl / postdlg->m_dlgGeneral.GetProductHeight()) * PI_DEG * 10;
		
		if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
*/
	}
	else if((CMD == "IX") || (CMD == "MIX"))
	{
		 strReal.Format(m_strDecimal,pt.x);
		 pt.x = _ttof(strReal);
		 if((bIsModal) && (fabs(m_ptOld.x - pt.x) < 0.0001))
			 strReal.Empty();
		 else
		 {
			 NcReal = pt.x - m_ptOld.x;
			 if(CMD == "MIX")
				 NcReal = -NcReal;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if((CMD == "I") || (CMD == "MI"))
	 {
		 if((bIsModal) && (fabs(m_ptOld.x - pClEle->GetCenterPoint().x) < 0.0001))
			 strReal.Empty();
		 else
		 {
			 NcReal = pClEle->GetCenterPoint().x - m_ptOld.x;
			 if(CMD == "MI")
				 NcReal = -NcReal;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "CEX")
	 {  // 와이다 기계에서 원의 각도가 180이상이면 중심 아니면 끝점 좌표
		 double ang = pClEle->GetArcAngle(m_ptOld,AXIS_2);
		 NcReal = (ang < PI) ? pClEle->GetXYPoint().x : pClEle->GetCenterPoint().x;
		 NcReal -= m_orgX;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "CEY")
	 {  // 와이다 기계에서 원의 각도가 180이상이면 중심 아니면 끝점 좌표
		 double ang = pClEle->GetArcAngle(m_ptOld,AXIS_2);
		 NcReal = (ang < PI) ? pClEle->GetXYPoint().y : pClEle->GetCenterPoint().y;
		 NcReal -= m_orgY;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "CX")
	 {
		 if((bIsModal) && (fabs(m_ptOld.x - pt.x) < 0.0001))
			 strReal.Empty();
		 else
		 {
				 NcReal = pClEle->GetCenterPoint().x - m_orgX;
				 if(fabs(NcReal) <= 0.00001)
					 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "R")
	 {
		 NcReal = pClEle->GetRadius();
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "RR")
	 {
		 NcReal = (pClEle->GetMoveType() == MOVE_ARC_CW) ? pClEle->GetRadius() : (0-pClEle->GetRadius());
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "CY")
	 {
		 if((bIsModal) && (fabs(m_ptOld.y - pt.y) < 0.0001))
			 strReal.Empty();
		 else
		 {
				 NcReal = pClEle->GetCenterPoint().y - m_orgY;
				 if(fabs(NcReal) <= 0.00001)
					 NcReal = 0.;
				 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if((CMD == "J") || (CMD == "MJ"))
	 {
		 if((bIsModal) && (fabs(m_ptOld.y - pClEle->GetCenterPoint().y) < 0.0001))
			 strReal.Empty();
		 else
		 {
			 NcReal = pClEle->GetCenterPoint().y - m_ptOld.y;
			 if(CMD == "MJ")
				 NcReal = -NcReal;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "4I")
	 {
			 NcReal = pClEle->GetCenterPoint4().x - m_pClOld->GetXYPoint4().x;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "4J")
	 {
			 NcReal = pClEle->GetCenterPoint4().y - m_pClOld->GetXYPoint4().y;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if((CMD == "Y") || (CMD == "MY"))
	 {
		 if((bIsModal) && (fabs(m_ptOld.y - pt.y) < 0.0001))
			 strReal.Empty();
		 else
		 {
			 NcReal = pt.y - m_orgY;
			 if(CMD == "MY")
				 NcReal = -NcReal;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
   }
   else if(CMD == "4Y")
   {
		 NcReal = pClEle->GetXYPoint4().y - m_orgY;
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
   else if(CMD == "UY")
   {
			if(!pClEle)
				NcReal = 0.;
			else
			{
				double _4dist = pClEle->GetXYPoint().Length(pClEle->GetXYPoint4());
				double _4ang,_4zzz,_4exdist,_4vec;
				if(_4dist != 0)
				{
					_4ang = atan(m_dDistWork/_4dist);
					_4zzz = sin(_4ang) / cos(_4ang);
				 _4exdist = (m_dDistLower /_4zzz);
				}
				else _4exdist = 0;
			 _4vec = pClEle->GetXYPoint4().Angle(pClEle->GetXYPoint());
			 NcReal = (pClEle->GetXYPoint().y - m_orgY) + sin(_4vec) * _4exdist;
			 dUY = NcReal;
		 }
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
   }
	 else if((CMD == "IY") || (CMD == "MIY"))
	 {
		 strReal.Format(m_strDecimal,pt.y);
		 pt.y = _ttof(strReal);
		 if((bIsModal) && (fabs(m_ptOld.y - pt.y) < 0.0001))
			 strReal.Empty();
		 else
		 {
			 NcReal = pt.y - m_ptOld.y;
			 if(CMD == "MIY")
				 NcReal = -NcReal;
			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "OX")
	 {
		 NcReal = m_ptOld.x - m_orgX;
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "OY")
	 {
		 NcReal = m_ptOld.y - m_orgY;
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "OIX")
	 {
		 NcReal = m_ptOld.x - m_pClOld->GetXYPoint().x;
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
	 else if(CMD == "OIY")
	 {
		 NcReal = m_ptOld.y - m_pClOld->GetXYPoint().y;
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
	 }
   else if( CMD == "U")
	 { // 화낙 m_pt4Old
/*
		 if((bIsModal) && (fabs(m_pt4Old.x - pClEle->GetXYPoint4().x) < 0.0001))
			 strReal.Empty();
		 else
		 {
				 NcReal = pClEle->GetXYPoint4().x - pClEle->GetXYPoint().x;
				 if(fabs(NcReal) <= 0.00001)
					 NcReal = 0.;
				 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
*/

			if(!pClEle)
				NcReal = 0.;
			else
			{
				if(pClEle->IsElement_4Axis() != NULL)
					m_lng_U = NcReal = pClEle->GetXYPoint4().x - pClEle->GetXYPoint().x;
				else
					m_lng_U = 0;
			}
			if(fabs(NcReal) <= 0.00001)
				NcReal = 0.;
			strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		}
		else if(CMD == "V")
		{
			if(!pClEle)
				NcReal = 0.;
			else
			{
				if(pClEle->IsElement_4Axis() != NULL)
					m_lng_V = NcReal = pClEle->GetXYPoint4().y - pClEle->GetXYPoint().y;
				else
					m_lng_V = 0.;
			}

			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		}
		else if(CMD == "RU")
		{
		 if((m_lng_U == 0.) && (m_lng_V == 0.))
			 strReal.Empty();
		 else
		 {
			 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
		}
		else if(CMD == "RV")
		{
		 if((m_lng_U == 0.) && (m_lng_V == 0.))
			 strReal.Empty();
		 else
		 {
			 m_lng_U = m_lng_V = NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
		}
		else if(CMD == "IU")
		{  // 미쓰비씨
TRACE(_T("IU 4x=%0.3f, x = %0.3f, old4x = %0.3f, oldx = %0.3f\n"),pClEle->GetXYPoint4().x,pClEle->GetXYPoint().x,m_pt4Old.x,m_ptOld.x);
			if(!pClEle)
				NcReal = 0.;
			else
				NcReal = ((pClEle->GetXYPoint4().x - pClEle->GetXYPoint().x) - (m_pt4Old.x - m_ptOld.x));

			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
//			TRACE(strReal+"\n");
		}
		else if(CMD == "IV")
		{
TRACE(_T("IU 4y=%0.3f, y = %0.3f, old4y = %0.3f, oldy = %0.3f\n"),pClEle->GetXYPoint4().y,pClEle->GetXYPoint().y,m_pt4Old.y,m_ptOld.y);
			if(!pClEle)
				NcReal = 0.;
			else
				NcReal = ((pClEle->GetXYPoint4().y - pClEle->GetXYPoint().y) - (m_pt4Old.y - m_ptOld.y));

			if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
			strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		}
		else if(CMD == "ICU")
		{ // 화낙 원의 중심 X 벡터
			if(!pClEle)
				NcReal = 0.;
			else
			 NcReal = pClEle->GetCenterPoint4().x - pClEle->GetCenterPoint().x;

			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		}
		else if(CMD == "ICV")
		{ // 화낙 원의 중심 X 벡터
			if(!pClEle)
				NcReal = 0.;
			else
			 NcReal = pClEle->GetCenterPoint4().y - pClEle->GetCenterPoint().y;

			 if(fabs(NcReal) <= 0.00001)
				 NcReal = 0.;
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		}
		else if(CMD == "UU")
		{ // JAPAX 4축 U값
			if(!pClEle)
				NcReal = 0.;
			else
			{
					double _4dist;
					
					if(!pClEle)
						_4dist = 0.;
					else
						_4dist	= pClEle->GetXYPoint().Length(pClEle->GetXYPoint4());

					double _4ang,_4zzz,_4exdist,_4vec;
					if(_4dist != 0)
					{
						_4ang = atan(m_dDistWork/_4dist);
						_4zzz =sin(_4ang)/cos(_4ang);
						_4exdist = (m_dDistUpper/_4zzz);
					}
					else 
					_4exdist = 0;

					if(!pClEle)
						_4vec = 0.;
					else
					 _4vec = pClEle->GetXYPoint().Angle(pClEle->GetXYPoint4());

				 CDPoint ptTemp = pClEle->GetXYPoint() - CDPoint(m_orgX,m_orgY);
				 _4ang = ptTemp.Length(CDPoint(dUX,dUY));
				 NcReal = cos(_4vec) * (_4dist+_4exdist+_4ang);
			}
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		} 
    else if(CMD == "VV")
    { // JAPAX 4축 V값
			if(!pClEle)
				NcReal = 0.;
			else
			{
					double _4dist;
					if(!pClEle)
						_4dist = 0.;
					else
						_4dist = pClEle->GetXYPoint().Length(pClEle->GetXYPoint4());

					double _4ang,_4zzz,_4exdist,_4vec;
					if(_4dist != 0)
					{
						_4ang = atan(m_dDistWork/_4dist);
						_4zzz =sin(_4ang)/cos(_4ang);
						_4exdist = (m_dDistUpper/_4zzz);
					}
					else 
					_4exdist = 0;

					if(!pClEle)
						_4vec = 0.;
					else
					 _4vec = pClEle->GetXYPoint().Angle(pClEle->GetXYPoint4());

				 CDPoint ptTemp = pClEle->GetXYPoint() - CDPoint(m_orgX,m_orgY);
				 _4ang = ptTemp.Length(CDPoint(dUX,dUY));
		//	   _4ang = pClEle->GetXYPoint().Length(CDPoint(dUX,dUY));
				 NcReal = sin(_4vec) * (_4exdist+_4dist+_4ang);
			}	
		 if(fabs(NcReal) <= 0.00001)
			 NcReal = 0.;
		 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		}
 	  else if(CMD == "AP")
		{
			if(pClEle->IsApproachType() == TRUE)
			{
				 if((m_nDiaComOld != pClEle->GetNext()->GetDiaCompensation())/* || (bApp == TRUE)*/)
					 strReal.Format(strPre+"%d",pClEle->GetDiaCompensation());
			}
			else
			{
				ASSERT(pClEle);
				if((m_nDiaComOld != pClEle->GetDiaCompensation())/* || (bApp == TRUE)*/)
					strReal.Format(strPre+"%d",pClEle->GetDiaCompensation());
			}
			m_nDiaComOld = pClEle->GetDiaCompensation();
		}
 	  else if(CMD == "RE")
		{
		 if((m_nDiaComOld != pClEle->GetDiaCompensation())/* || (bApp == TRUE)*/)
			 strReal.Format(strPre+"%d",pClEle->GetDiaCompensation());
			m_nDiaComOld = pClEle->GetDiaCompensation();
			m_TaperAngOld = 0.;
		}
 	  else if(CMD == "AGAP")
		{
			 strReal.Format(strPre+"%s",m_pGrpCur->GetCondition()->GetOffsetDirAgie(m_nCutCLNo));
		}
 	  else if(CMD == "DRLAP")
		{
			 strReal.Format(strPre+"%d",m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo)+40);
		}
 	  else if(CMD == "NOCUT")
		{
			 strReal.Format(strPre+"%d",m_pGrpCur->GetCondition()->GetCuttingNo(FALSE));
		}
 	  else if(CMD == "CNT")
		{
			 strReal.Format(strPre+"%d",(int)pt.x);
		}
 	  else if(CMD == "MAP")
		{
			int nCom = m_pGrpCur->GetCondition()->GetOffsetDir(m_nCutCLNo) ^ 3;
			if(nCom == 3)
				nCom = 0;
		 strReal.Format(strPre+"%d",nCom+CODE_DIR_COM_CANCEL);
		}
	  else if(CMD == "DRLTP")
	  {
			if(m_pGrpCur->GetCondition()->IsTaperCut(m_nCutCLNo))
			{
			  strReal.Format(strPre+"%s","Taper Cut");
			}
			else
				strReal.Empty();
		}
	  else if(CMD == "TP")
	  {
			if((nNo == RCT_1ST_ABS) || (nNo == RCT_1ST_INC))
				bTapDir = FALSE;
			else
				bTapDir = TRUE;

			if(m_pGrpCur->GetCondition()->IsTaperCut(m_nCutCLNo) == TRUE)
			{
//				m_preTaperAng = pClEle->GetTaperAngle();
//				strReal.Format(strPre+m_strDecimal,pClEle->GetDirTaper());
				m_DirTaper = pClEle->GetDirTaper();

				strReal.Format(strPre+"%d",pClEle->GetDirTaper());
			}
			else if(m_pGrpCur->GetCondition()->IsEjectPin_CutMode() != 0)
			{
				m_DirTaper = pClEle->GetDirTaper();
				strReal.Format(strPre+"%d",pClEle->GetDirTaper());
			}
	 }
	  else if(CMD == "XYR")
	  {
			if((pClEle->m_pNext) && (pClEle->m_pNext->GetCLType() == INSERT_TAPER_CYLINDER))
			{
				 NcReal = pClEle->m_pNext->GetRadius();
				 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
			}
	 }
	  else if(CMD == "UVR")
	  {
			if((pClEle->m_pNext) && (pClEle->m_pNext->GetCLType() == INSERT_TAPER_CYLINDER))
			{
				NcReal = pClEle->m_pNext->GetElementUV()->GetRadius();
				 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
			}
	 }
	 else if(CMD == STR_STOP_RETRACT)
	 {
		 strReal.Format(strPre+"%d",CODE_DIR_COM_CANCEL);
		 m_nDiaComOld = CODE_DIR_COM_CANCEL;
	 }
	 else if(CMD == "IT")
   {
		 if(m_TaperAngOld != pClEle->GetTaperAngle())
		 {
				m_TaperAngOld = pClEle->m_pNext->GetTaperAngle();
				strReal.Format(_T("%d"),(int)pClEle->GetTaperAngle());
				int nTemp = postdlg->GetOffsetFormatNo();
				for(int j = strReal.GetLength(); j < nTemp; j++)
					strReal = '0' + strReal;
				strReal = strPre + strReal;
			 }
   }
	 else if(CMD == "RT")
	 {
//		 if(nNo == 
			switch(nNo)
			{	
				case APP_FST_ABS:
				case APP_FST_INC:
				case APP_2ND_ABS:
				case APP_2ND_INC:
				case ORIGIN_POINT:
				case ORIGIN_POINT_2ND:
				{
					if(pClEle->GetNext())
					{
						if(m_TaperAngOld != pClEle->GetNext()->GetTaperAngle())
						{
							m_TaperAngOld = pClEle->GetNext()->GetTaperAngle();
							strReal = ConvertAgieFormat(strPre,m_strDecimal,m_TaperAngOld);
						}
					}
					else
					{
						if(m_TaperAngOld != pClEle->GetTaperAngle())
						{
							m_TaperAngOld = pClEle->GetTaperAngle();
							strReal = ConvertAgieFormat(strPre,m_strDecimal,m_TaperAngOld);
						}
					}
				}break;
				default:
				{
					if(pClEle->GetApproachType() == TYPE_CORELESS_APP)
					{
						if(pClEle->GetNext())
						{
							if(m_TaperAngOld != pClEle->GetNext()->GetTaperAngle())
							{
								m_TaperAngOld = pClEle->GetNext()->GetTaperAngle();
								strReal = ConvertAgieFormat(strPre,m_strDecimal,m_TaperAngOld);
							}
						}
					}
					else if(m_TaperAngOld != pClEle->GetTaperAngle())
					{
						m_TaperAngOld = pClEle->GetTaperAngle();
						strReal = ConvertAgieFormat(strPre,m_strDecimal,m_TaperAngOld);
					}
				}break;
		 }
	 }
	 else if(CMD == "AT")
	 {  // 소딕 테이퍼
		 if(m_TaperAngOld != pClEle->GetTaperAngle())
		 {
				m_TaperAngOld = pClEle->GetTaperAngle();
				strReal.Format(strPre+m_strDecimal,fabs(pClEle->GetTaperAngle()));
			}
	 }
	 else if(CMD == "CMODE")
	 { // 샤밀 화낙 커널용에서 cuttingmmode(m15)
			strReal.Format(strPre+"%d",(int)m_pGrpCur->GetCondition()->IsTaperCut(m_nCutCLNo));
	 }
	 else if(CMD == "TPCUTHT")
	 {  // 샤밀에서 Land부 높이
			if(!m_pGrpCur->GetCondition()->IsTaperCut(m_nCutCLNo))
				strReal.Empty();
			else
			{
				NcReal = postdlg->m_dlgGeneral.GetCutMoveHeight();
				strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
			}
	 }
	 else if(CMD == "TPPN")
	 {  // 소딕 테이퍼
		 if(!m_pGrpCur->GetCondition()->IsTaperCut(m_nCutCLNo))
			 strReal.Empty();
		 else
		 {
			 NcReal = postdlg->m_dlgGeneral.GetReferenceHeight();
			 strReal = ConvertAgieFormat(strPre,m_strDecimal,NcReal);
		 }
	 }
	 else if(CMD == "CHT")
	 {  // 가공횟수중 테이퍼 가공이 있으면 무조건 테이퍼 값을 입력한다.
		 int ii;
		 ii = m_pGrpCur->GetCondition()->IsTaperCutOne();
		 if(ii > 0)
		 {
				if((nNo == 13) || (nNo == 14))
					strReal.Format(strPre+m_strDecimal,0);
				else
					strReal.Format(strPre+m_strDecimal,m_pGrpCur->GetCondition()->GetTaperAngle(--ii,FALSE));
		 }
		 else
			 strReal.Empty();
	 }
	 else if(CMD == "IFF")
	 {
		 if(pClEle->GetFeedrate(m_noMach) > 0.)
		 strReal.Format(strPre+"%d",pClEle->GetFeedrate(m_noMach));
	 }
	 else if(CMD == "RF")
	 {
			if(pClEle->IsApproachType() == TRUE)
			{
				ASSERT(pClEle->GetNext());
				m_dFeedOld = pClEle->GetNext()->GetFeedrate(m_noMach);
				strReal = ConvertAgieFormat(strPre,m_strDecimal,m_dFeedOld);
			}
			else
			{
				if(m_dFeedOld != pClEle->GetFeedrate(m_noMach))
				{
					m_dFeedOld = pClEle->GetFeedrate(m_noMach);
					strReal = ConvertAgieFormat(strPre,m_strDecimal,m_dFeedOld);
				}
			}
	 }
	 else if(CMD == "FRF")
	 {
		 if(m_bDiaCom && (m_dFeedOld != pClEle->GetFeedrate(m_noMach)))
			 strReal.Format(strPre+"%d",pClEle->GetFeedrate(m_noMach));
		 m_dFeedOld = pClEle->GetFeedrate(m_noMach);
	 }
	 else if(CMD == "IF")
	 {
		if(pClEle->IsApproachType() == TRUE)
		{
			m_dFeedOld = pClEle->GetNext()->GetFeedrate(m_noMach);
			strReal.Format(strPre+"%d",(int)m_dFeedOld);
		}
		else
		{
			if(m_dFeedOld != pClEle->GetFeedrate(m_noMach))
			{
			 m_dFeedOld = pClEle->GetFeedrate(m_noMach);
				strReal.Format(strPre+"%d",(int)m_dFeedOld);
			}
		}
	 }
	 else if(CMD == "NO")
		 strReal.Format(strPre+"%d",GCodeCur);
	 else if(CMD == "FIF")
	 {
		 if(m_bDiaCom && (m_dFeedOld != pClEle->GetFeedrate(m_noMach)))
			 strReal.Format(strPre+"%d",(int)pClEle->GetFeedrate(m_noMach));
		 m_dFeedOld = pClEle->GetFeedrate(m_noMach);
	 }
	 else if(CMD == "RC")  // 가공조건	실수 출력
	 {
		 if(pClEle->IsApproachType() == TRUE)
		 {
			 m_nEDMOld = pClEle->GetEDMCondition(m_noMach);
			 strReal.Format(m_strDecimal,m_nEDMOld);
		 }
		 else
		 {
			 if(m_nEDMOld != pClEle->GetEDMCondition(m_noMach))
			 {
				 m_nEDMOld = pClEle->GetEDMCondition(m_noMach);
				 strReal.Format(m_strDecimal,m_nEDMOld);
			 }
		 }
	 }
	 else if(CMD == "FRC")  // 가공조건	실수 출력
		 strReal.Format(strPre+m_strDecimal,m_pGrpCur->GetCondition()->GetElectronic(m_pGrpCur->GetCondition()->GetCuttingNo()));
	 else if(CMD == "IC") // 가공조건	정수 출력
	 {
		if(pClEle->IsApproachType() == TRUE)
		{
			 m_nEDMOld = pClEle->GetNext()->GetEDMCondition(m_noMach);
			 strReal.Format(_T("%d"),(int)m_nEDMOld);
		}
		else
		{
		 if(m_nEDMOld != pClEle->GetEDMCondition(m_noMach))
		 {
			 m_nEDMOld = pClEle->GetEDMCondition(m_noMach);
			 strReal.Format(_T("%d"),(int)m_nEDMOld);
		 }
		}
		if(strReal.GetLength() > 0)
		{
			int nTemp = postdlg->GetElectronicFormatNo();
			for(int j = strReal.GetLength(); j < nTemp; j++)
				strReal = '0' + strReal;
			strReal = strPre + strReal;
		}
	 }
	 else if(CMD == "PS")
   {
		 if(pClEle)
		 {
				CString szTemp;
				if((pClEle->IsPause() & STR_STOP_PAUSE) > 0)
				{
					szTemp = postdlg->GetPauseFirstCode();
					if(szTemp.IsEmpty() == false)
					{
						strReal.Format(strPre+"%s",szTemp);
//						m_pGrpCur->GetCondition()->SetStr2Condition(szTemp,m_nEDMOld,m_dFeedOld,m_nOffsetOld,m_TaperAngOld);
					}
				}
				else if((pClEle->IsPause() & STR_STOP_RETRACT) > 0)
				{
					szTemp = postdlg->GetLastStopCode();
					if(szTemp.IsEmpty() == false)
						strReal.Format(strPre+"%s",szTemp);
				}
				if((pClEle->IsPause() & STR_WIRE_BREAK) > 0)
				{
					szTemp = postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach));
					if(szTemp.IsEmpty() == false)
						strReal.Format(strPre+"%s",szTemp);
					if(pClEle->IsPauseFront() == true)
					{
						strNC = strReal + strNC;
						strReal.Empty();
					}
				}
				else if((pClEle->IsPause() & STR_WIRE_THREAD) > 0)
				{
					szTemp = postdlg->GetThreadCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach));
					if(szTemp.IsEmpty() == false)
						strReal.Format(strPre+"%s",szTemp);
					if(pClEle->IsPauseFront() == true)
					{
						strNC = strReal + strNC;
						strReal.Empty();
					}
				}
		 }
	 }
	else if(CMD == "STR")
	{
		if(pClEle)
		{
			CString stMsc = pClEle->GetMiscString(m_noMach);
			if(stMsc.GetLength() > 0)
			{
				strReal.Format(strPre+"%s",stMsc);
				m_pGrpCur->GetCondition()->SetStr2Condition(stMsc,m_nEDMOld,m_dFeedOld,m_nOffsetOld,m_TaperAngOld);
			}
		}
	}  
	else if(CMD == "FSTR")
	{
		if(pClEle)
		{
			CString stMsc = pClEle->GetMiscFrontString(m_noMach);
			if(stMsc.GetLength() > 0)
			{
				strReal.Format(strPre+"%s",stMsc);
				m_pGrpCur->GetCondition()->SetStr2Condition(stMsc,m_nEDMOld,m_dFeedOld,m_nOffsetOld,m_TaperAngOld);
			}
		}
	}  
	else if(CMD == "BSTR")
	{
		if(pClEle)
		{
			CString stMsc = pClEle->GetMiscBackString(m_noMach);
			if(stMsc.GetLength() > 0)
			{
				strReal.Format(strPre+"%s",stMsc);
				m_pGrpCur->GetCondition()->SetStr2Condition(stMsc,m_nEDMOld,m_dFeedOld,m_nOffsetOld,m_TaperAngOld);
			}
		}
	}  
	else if(CMD == "ICFST") // 1차 진입조건
	{
		if(pClEle)
		{
			strReal = pClEle->GetCommendString(m_noMach);
			m_pGrpCur->GetCondition()->SetStr2Condition(strReal,m_nEDMOld,m_dFeedOld,m_nOffsetOld,m_TaperAngOld);
			strReal = strPre + strReal;
		}
	}
	else if(CMD == "ICSTT") // 1차 진입조건
	{
		if(m_nCutCLNo == 0)
		{
			strReal =  postdlg->GetInitialCode();
			strReal = strPre + strReal;
		}
		else
		{
			strReal =  postdlg->GetInitialCode2nd();
			strReal = strPre + strReal;
		}
	}
	else if(CMD == "FIC") // 가공조건	정수 출력
	{
		strReal.Format(strPre+"%d",(int)m_pGrpCur->GetCondition()->GetElectronic(m_pGrpCur->GetCondition()->GetCuttingNo()));
	}
	else if(CMD == "RD")
	{
		if(m_bDiaCom && (m_nOffsetOld != pClEle->GetOffsetData(m_noMach)))
		{
			strReal.Format(strPre+m_strDecimal,pClEle->GetOffsetData(m_noMach));
			m_nOffsetOld = pClEle->GetOffsetData(m_noMach);
		}
		else
			strReal.Empty();
	}
	else if(CMD == "RAL")
		strReal.Format(strPre+m_strDecimal,m_pGrpCur->GetCondition()->GetOffClearance(m_nCutCLNo));
	else if(CMD == "IAL")
		strReal.Format(strPre+m_strDecimal,(int)m_pGrpCur->GetCondition()->GetOffClearance(m_nCutCLNo));
	else if(CMD == "ID")
	{
		if((m_bDiaCom == TRUE) && 
			 ((m_nOffsetOld != pClEle->GetOffsetData(m_noMach)) 
			 || (bApp == TRUE)))
		{
			strReal.Format(_T("%d"),(int)pClEle->GetOffsetData(m_noMach));
			for(int j = strReal.GetLength(); j < postdlg->GetOffsetFormatNo(); j++)
				strReal = '0' + strReal;
			strReal = strPre + strReal;
			m_nOffsetOld = pClEle->GetOffsetData(m_noMach);
		}
		else
			strReal.Empty();
	}
	else if(CMD == "INFCIR")
	{
		if(m_pGrpCur)
		{
			if((m_pGrpCur->GetCutType() == CIRCLE_CUT) && (postdlg->IsWriteCircleInfo() == TRUE))
			{
				double rad;
//				if(m_pGrpCur->GetCondition()->IsCorelessCut())
//					rad = m_pGrpCur->GetPostprocessEle(1,4)->GetRadius()*2.;
//				else
//					rad = m_pGrpCur->GetPostprocessEle(0,4)->GetRadius()*2.;
				rad = m_pGrpCur->GetAt(0)->GetElement()->GetRadius() * 2;
				if(m_pGrpCur->GetCondition()->IsCorelessCut() == TRUE)
				{
					if(m_nCutCLNo == 0)
						strReal.Format(_T("(DIA = %0.3f CORELESS CUT);"),rad);
					else
						strReal.Format(_T("(DIA = %0.3f CUTNO = %d);"),rad,m_nCutCLNo);
				}
				else
					strReal.Format(_T("(DIA = %0.3f CUTNO = %d);"),rad,m_nCutCLNo+1);
			}
		}
	}
	else if(CMD == "SQC")
	{
		if(pClEle)
		{
			if(pClEle->GetElement()->GetShapeType() == ENT_POINT)
			{
				CString strBrg;
				strBrg.Empty();
				nTemp = postdlg->GetSequanceFormatNo();
				if((nNo == MOVE_ABS_RAPID) || (nNo == MOVE_INC_RAPID))
				{
					if(m_bSqcOn == true)
					{
						strTemp.Format(_T("%d%d"),m_noSqc,0);
					}
					else
					{
						strTemp.Empty();
					}
				}
				else
				{
					if(m_pGrpCur->GetCondition()->GetPunchBridgeNo() > 1)
					{
						int nosqc = m_pGrpCur->GetNo_PostprocessEle(m_nCutCLNo);
						int noCut = m_pGrpCur->GetCondition()->GetCutNoGrid();
						int noBrg = m_pGrpCur->GetCondition()->GetPunchBridgeNo();
						noCut--;
						int quotient,remainder;
						if(nosqc < (noCut * noBrg))
						{
							quotient = nosqc / noCut;
							remainder = nosqc % noCut;
							quotient++;
							remainder++;
							strBrg.Format(_T("(%d-%d-%d)"),m_noSqc,quotient,remainder);
						}
						else
						{
							nosqc -=(noCut * noBrg);
							remainder = nosqc % (noBrg);
							remainder++;
							strBrg.Format(_T("(%d-B-%d)"),m_noSqc,remainder);
						}
					}
					strTemp.Format(_T("%d%d"),m_noSqc,m_nCutCLNo+1);
				}
				strReal = strTemp;
				if(m_bSqcOn == true)
				{
					lng = strTemp.GetLength();
					for(int i=0; i < (nTemp - lng); i++)
					{
						strReal.Format(_T("%d%s"),0,strTemp);
						strTemp = strReal;
					}
					strTemp = strReal;
					strReal.Format(_T("%s%s  %s"),strPre,strTemp,strBrg);
				}
			}
		}
   }  
	else if(CMD == "SQ")
	{
		if(pClEle)
		{
			CString strTemp;
			int nTemp = postdlg->GetSequanceFormatNo();
			if((nNo == MOVE_ABS_RAPID) || (nNo == MOVE_INC_RAPID))
			{
				if(m_bSqcOn == true)
				{
					strTemp.Format(_T("%d"),m_noSqc);
				}
				else
				{
					strTemp.Empty();
				}
			}
			strReal = strTemp;
			if(m_bSqcOn == true)
			{
				int lng = strTemp.GetLength();
				for(int i=0; i < (nTemp - lng); i++)
				{
					strReal.Format(_T("%d%s"),0,strTemp);
					strTemp = strReal;
				}
				strTemp = strReal;
				strReal.Format(_T("%s%s"),strPre,strTemp);
			}
		}
   }  
	 else if(CMD == "IDT")
	 {
		 strReal.Format(_T("%d"),GetPcbDrillToolNo());
		 int nTemp = postdlg->GetOffsetFormatNo();
		 for(int j = strReal.GetLength(); j < nTemp; j++)
			 strReal = '0' + strReal;
		 strReal = strPre + strReal;
	 }
	 else if(CMD == "LNG")
	 {
		 if(postdlg->IsLengthCut() == TRUE)
		 {
			 strReal.Format(_T("%0.2f"),m_pList->GetLinkLengthOfCut(1));
			 strReal = strPre + strReal;
			 strReal = '(' + strReal + ')';
			 strReal += postdlg->GetEOBCode();
		 }
		 else
			 strReal.Empty();
	 }
	 else if((CMD == "PG") && (postdlg->m_dlgGeneral.m_iPrgNo >= 0))
	 {
//		 int no = AfxGetApp()->GetProfileInt(_T("POST"),_T("PGM_NO"),1);
//		 strReal.Format(_T("%d"),no);
		 strReal.Format(_T("%d"),postdlg->m_dlgGeneral.m_iPrgNo);
		 int nTemp = postdlg->GetProgramFormatNo();
		 for(int j = strReal.GetLength(); j < nTemp; j++)
			 strReal = '0' + strReal;
		 strReal = strPre + strReal;
	 }
	 else if((CMD == "MG") && (postdlg->m_dlgGeneral.m_strCmt.GetLength() > 0))
			 strReal = _T("(") + postdlg->m_dlgGeneral.m_strCmt + _T(");");	
	 else if(CMD == "/")
			 strReal.Empty();
	 else if((CMD == "P") || (CMD == "IP"))
		 strReal.Format(strPre+"%d",(int)pClEle->GetGcodeArr(NO_ARR_UNKNOW_5));
	 else if(CMD == "RP")
		 strReal.Format(strPre+m_strDecimal,pClEle->GetGcodeArr(NO_ARR_UNKNOW_5));
	 else if(CMD == "G")
	 {
		 if(postdlg->m_bThread == FALSE)
			 GCodeCur = MOVE_LINE_RAPID;
		 if((bIsModal) && (m_GCodeOld == GCodeCur))
			 strReal.Empty();
		 else
			 strReal.Format(strPre+"%d",GCodeCur);
		 strReal.Trim();
		 if((strReal == _T("G00")) || (strReal == _T("G0")))
		 {
			 CString gcode;
			 if(pClEle == NULL)
			 {
				 gcode = postdlg->GetRapid_Code();
			 }
			 else
			 {
				 if(pClEle->IsRetractType() == TRUE)
					 gcode = postdlg->GetRapid_Code_Rct();
				 else
					 gcode = postdlg->GetRapid_Code();
			 }
			 gcode.Trim();
			 if(gcode.IsEmpty() == false)
				strReal.Format(_T("%s"),gcode);
		 }
		 m_GCodeOld = GCodeCur;
	 } 
	 else if(CMD == "GRE")
	 {
		 if(m_pGrpCur->GetCondition()->GetPathType() != 0)
			 strReal.Format(strPre+"%d",1);
		 else
			 strReal.Format(strPre+"%d",0);
	 }
	 else if(CMD == "4G")
	 {
		 strReal.Format(strPre+"%d",pClEle->GetMoveType4());
	 }
	 else
	 {
		 strReal = strPre;
	 }
}  //bHandledByMap

	 if((!postdlg->IsPeriod()) && (strReal.Find('.') > 0) && postdlg->IsPeriodAngle())
	 { ///// 소숫점 출력 생략 
		int iprd = strReal.Find('.');
		CString strleft = strReal.Left(iprd);
		CString strright = strReal.Mid(iprd+1);
		strReal = strleft + strright;
	 }

	 nFind = strReal.Find('?');
	 if(nFind > 0)
	 { //cstring
		 strReal.SetAt(nFind,'(');
		 strReal = strReal + ')';
	 }

	strNC += postdlg->GetHeadCommand(nNo,j) + strReal;
  } /////////////// for j

	m_ptOld = pt;
	if(pClEle != NULL)
	{
		m_pt4Old = pClEle->GetXYPoint4();
		m_pClOld = pClEle;
//		m_nDiaComOld = pClEle->GetDiaCompensation(); s
//		m_nEDMOld = pClEle->GetEDMCondition(m_noMach);
//		m_nOffsetOld = pClEle->GetOffsetData(m_noMach);
	}
	if((nNo == MOVE_ABS_RAPID) || (nNo == MOVE_INC_RAPID))
	{
		if(pClEle == NULL)
			WriteFile(m_strNULL,strNC,bApp,TRUE,FALSE);
		else
			WriteFile(m_strNULL,strNC,bApp,TRUE,TRUE);
	}
	else
		WriteFile(m_strNULL,strNC,bApp,TRUE,FALSE);
	return strNC;
}

void CPostProcessor::WriteHeadandCompasation(CClLinkList * pList)
{
	int i;
	if(postdlg->m_dlgGeneral.m_iHeader > 0)
	{  // 헤더 사용
		CString strHead;
		for(i = 0; i < 5; i++)
		{
			strHead =  postdlg->m_dlgGeneral.m_psHeaderArr->GetAt(postdlg->m_dlgGeneral.m_iHeader * 5 - 5 + i);
			pList->SetHeaderStr(i,strHead);
			if(strHead.GetLength() > 0)
			{

				WriteFile(strHead,postdlg->GetEOBCode(),FALSE,FALSE);
			}
		}
	}

	if(postdlg->m_dlgGeneral.IsInsertCompansationCode())
	{   // 라이브러리 사용 
		CString strWrite,strFormat;
		CPtrList list;
		int add,multi,noCut;
		CWireData* pData;
		CDPoint * ptdia;
		if(postdlg->GetDefHeadTailCode() == "I")
			multi = 1000;
		else
			multi = 1;
		int size;
		pList->PreDefineDiaCom(m_noMach,list);
//		size = pList->SetUsedCompensation(m_noMach/*postdlg->GetControlID()*/,TRUE);
		POSITION pos = list.GetHeadPosition();
		while (pos != NULL)
		{
			ptdia = (CDPoint*)list.GetNext(pos);
			strWrite.Empty();
			if(multi == 1)
			{
				strWrite.Format(_T("%s%d%s"+m_strDecimal),
					postdlg->GetDefHeadOffCode(),
					(int)ptdia->x,
					postdlg->GetDefHeadEqualCode(),
					ptdia->y
				);
			}
			else
			{
				strWrite.Format(_T("%s%d%s%+09d"),
					postdlg->GetDefHeadOffCode(),
					(int)ptdia->x,
					postdlg->GetDefHeadEqualCode(),
					int(ptdia->y*multi)
				);
			}
			fprintf(m_file,strWrite+"\n");
		}
		pos = list.GetHeadPosition();
		while(pos != NULL)
		{
			ptdia = (CDPoint*)list.GetNext(pos);
			delete ptdia;
		}
	}
	fprintf(m_file,"\n");
	return;
}

void CPostProcessor::WriteNoCut(CCl_Group * pGrp,CPtrArray * pArray,int nos,int norpt)
{
	return;
}

void CPostProcessor::LineArcSplit13(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele* pEle, double dTol)
{
	int kk;
	double di2,ang2;
	std::vector<CDPoint> v_ptxy;
	std::vector<CDPoint> v_ptuv;
	kk = pEle->SplitLineAndArc((CLine*)pEle->GetElement(),(CArc*)pEle->GetElement4(),dTol,di2,ang2);
	kk++;
	pEle->GetSplitPoint_4Axis_Line_Arc(kk, dTol, di2, ang2,(CLine*)pEle->GetElement(), (CArc*)pEle->GetElement4(), v_ptxy, v_ptuv);
	CDPoint ptxy,ptuv;
	double angInc = 0;
	double lngInc = 0;
	double temp;
	CCl_Ele ele(ptxy,ptuv);
	ele.SetProperty(pEle);
	ele.SetPause(0);
	CLine * pLine = new CLine(ptxy,ptuv);
	ele.m_pEle4Axis = pLine;
	for(int i=1; i< kk; i++)
	{
		ptxy = v_ptxy[i];
		ptuv = v_ptuv[i];
		ele.SetXYPoint(ptxy);
		ele.SetXYPoint4(ptuv);
TRACE(_T("ptxy = %0.3f,%0.3f\n"),ptxy.x,ptxy.y);
TRACE(_T("ptuv = %0.3f,%0.3f\n"),ptuv.x,ptuv.y);
		ConvertPost(nMode,_T(""),_T(""),ele.GetXYPoint(),MOVE_LINE,postdlg->m_dlgGeneral.m_bModal,&ele,FALSE);
	}
	return;
}

void CPostProcessor::LineArcSplit31(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol)
{
	int kk;
	double di2,ang2;
	std::vector<CDPoint> v_ptxy;
	std::vector<CDPoint> v_ptuv;
	kk = pEle->SplitLineAndArc((CLine*)pEle->GetElement4(),(CArc*)pEle->GetElement(),dTol,di2,ang2);
	kk++;
	pEle->GetSplitPoint_4Axis_Arc_Line(kk, dTol, ang2, di2, (CArc*)pEle->GetElement(), (CLine*)pEle->GetElement4(), v_ptxy, v_ptuv);
	CDPoint ptxy,ptuv;
	double angInc = 0;
	double lngInc = 0;
	double temp;
	CCl_Ele ele(ptxy,ptuv);
	ele.SetProperty(pEle);
	ele.SetPause(0);
	CLine * pLine = new CLine(ptxy,ptuv);
	ele.m_pEle4Axis = pLine;
	for(int i=1; i< kk; i++)
	{
		ptxy = v_ptxy[i];
		ptuv = v_ptuv[i];
		ele.SetXYPoint(ptxy);
		ele.SetXYPoint4(ptuv);
TRACE(_T("ptxy = %0.3f,%0.3f\n"),ptxy.x,ptxy.y);
TRACE(_T("ptuv = %0.3f,%0.3f\n"),ptuv.x,ptuv.y);
		ConvertPost(nMode,_T(""),_T(""),ele.GetXYPoint(),MOVE_LINE,postdlg->m_dlgGeneral.m_bModal,&ele,FALSE);
	}
}

void CPostProcessor::LineArcSplit33(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol)
{
	int kk;
	double ang1,ang2;
	std::vector<CDPoint> v_ptxy;
	std::vector<CDPoint> v_ptuv;
	kk = pEle->SplitArcAndArc((CArc*)pEle->GetElement(),(CArc*)pEle->GetElement4(),dTol,ang1,ang2);
	kk++;
	pEle->GetSplitPoint_4Axis_Arc_Arc(kk, dTol, ang1, ang2, (CArc*)pEle->GetElement(), (CArc*)pEle->GetElement4(), v_ptxy, v_ptuv);
	CDPoint ptxy,ptuv;
	double angInc = 0;
	double lngInc = 0;
	double temp;
	CCl_Ele ele(ptxy,ptuv);
	ele.SetProperty(pEle);
	ele.SetPause(0);
	CLine * pLine = new CLine(ptxy,ptuv);
	ele.m_pEle4Axis = pLine;
	for(int i=1; i< kk; i++)
	{
		ptxy = v_ptxy[i];
		ptuv = v_ptuv[i];
		ele.SetXYPoint(ptxy);
		ele.SetXYPoint4(ptuv);
TRACE(_T("ptxy = %0.3f,%0.3f\n"),ptxy.x,ptxy.y);
TRACE(_T("ptuv = %0.3f,%0.3f\n"),ptuv.x,ptuv.y);
		ConvertPost(nMode,_T(""),_T(""),ele.GetXYPoint(),MOVE_LINE,postdlg->m_dlgGeneral.m_bModal,&ele,FALSE);
	}
}

void CPostProcessor::PLine2PLineSplit44(int nMode, CDPoint ptOld, CDPoint pt4Old, CCl_Ele * pEle, double dTol)
{
			CPtrList lstxy,lstuv;
/*			((CLWPolyLine*)GetElement())->GetVertexPoint(&lstxy);
			((CLWPolyLine*)GetElement4())->GetVertexPoint(&lstuv);
			if(lstxy.GetCount() > 0)
				((CLWPolyLine*)GetElement4())->InsertVertex(&lstxy);
			if(lstuv.GetCount() > 0)
				((CLWPolyLine*)GetElement())->InsertVertex(&lstuv);
*/
//			GetElement4()->DisplaySub(pView,coloruv,ltype,x,y,xScale,yScale,Rotation,cx,cy);
//			GetElement()->DisplaySub(pView,rgbcolor,ltype,x,y,xScale,yScale,Rotation,cx,cy);
			((CLWPolyLine*)pEle->GetElement())->Split2Point(dTol,pEle->GetElement4(),&lstxy,&lstuv);
			REALPOINT *ptxy,*ptuv;
			POSITION posxy,posuv;
			posxy = lstxy.GetHeadPosition();
			posuv = lstuv.GetHeadPosition();
			ptxy = (REALPOINT*)lstxy.GetNext(posxy);
			ptuv = (REALPOINT*)lstuv.GetNext(posuv);

			CCl_Ele ele(ptxy,ptuv);
			ele.SetProperty(pEle);
			ele.SetPause(0);
			ele.SetMoveType(MOVE_LINE);
			CLine * pLine = new CLine(ptxy,ptuv);
			ele.m_pEle4Axis = pLine;
			while (posxy != NULL)
			{
				ptxy = (REALPOINT*)lstxy.GetNext(posxy);
				ptuv = (REALPOINT*)lstuv.GetNext(posuv);
				ele.SetXYPoint(ptxy);
				ele.SetXYPoint4(ptuv);
				ConvertPost(nMode,_T(""),_T(""),ele.GetXYPoint(),MOVE_LINE,postdlg->m_dlgGeneral.m_bModal,&ele,FALSE);
			}
			posxy = lstxy.GetHeadPosition();
			posuv = lstuv.GetHeadPosition();
			while (posxy != NULL)
			{
				ptxy = (REALPOINT*)lstxy.GetNext(posxy);
				ptuv = (REALPOINT*)lstuv.GetNext(posuv);
				delete ptxy;
				delete ptuv;
			}
}

void CPostProcessor::WriteRapidPosition(CCl_Ele * ptNext,CPtrArray * pArr,BOOL b4Axis,BOOL bFirst)
{
	int nConvert,size;
	CCl_Ele * pTemp;
	CDPoint ptRpd;

	nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_RAPID : MOVE_INC_RAPID;
	if(b4Axis)
		nConvert += AXIS4SHIFT;
	//////// 이동점 루틴
	if(pArr)
	{
		size = pArr->GetSize();
		for(int ii = 0; ii < size; ii++)
		{///  삽입 급속 이동 점 
			pTemp =(CCl_Ele *)pArr->GetAt(ii);

			switch(pTemp->GetMoveType())   ////////////  직선 가공
			{
				case MOVE_LINE_RAPID:	nConvert = MOVE_ABS_RAPID;break;
				case MOVE_LINE: nConvert = MOVE_ABS_LINE;break;
			}

			if(postdlg->IsOneAxis())
			{
				if(m_ptOld.Length(pTemp->GetXYPoint(),DIR_X)
									< m_ptOld.Length(pTemp->GetXYPoint()),DIR_Y)
				{
					ptRpd = CDPoint(pTemp->GetXYPoint().x,m_ptOld.y);
					ConvertPost(nConvert,_T(""),_T(""),ptRpd,pTemp->GetMoveType(),FALSE,pTemp,FALSE);
				}
				else
				{
					ptRpd = CDPoint(m_ptOld.x,pTemp->GetXYPoint().y);
					ConvertPost(nConvert,_T(""),_T(""),ptRpd,pTemp->GetMoveType(),FALSE,pTemp,FALSE);
				}
			}
			else
				ConvertPost(nConvert,_T(""),_T(""),pTemp->GetXYPoint(),pTemp->GetMoveType(),FALSE,pTemp,TRUE);
			m_ptOld = pTemp->GetXYPoint();
			m_bSqcOn = false;
		}
	}
	if(ptNext)
	{
	//////// 연결 코드 ///////////////////
//		if(!pGrp->IsRemoveThreadCode())
		if(m_ptOld.Length(ptNext->GetXYPoint()) > ZERO)
		{
			if(postdlg->IsOneAxis())
			{
				if(m_ptOld.Length(ptNext->GetXYPoint(),DIR_X)
									< m_ptOld.Length(ptNext->GetXYPoint(),DIR_Y))
				{
					ptRpd = CDPoint(ptNext->GetXYPoint().x,m_ptOld.y);
					ConvertPost(nConvert,_T(""),_T(""),ptRpd,0,FALSE,NULL,FALSE);
				}
				else
				{
					ptRpd = CDPoint(m_ptOld.x,ptNext->GetXYPoint().y);
					ConvertPost(nConvert,_T(""),_T(""),ptRpd,0,FALSE,NULL,FALSE);
				}
			}
			else
				ConvertPost(nConvert,_T(""),_T(""),ptNext->GetXYPoint(),0,FALSE,ptNext,FALSE);

			m_ptOld = ptNext->GetXYPoint();
		}
		else
		{
			if(postdlg->IsWriteSamePosition())
				WriteFile(postdlg->GetLastStopCode(),m_strNULL);
		}
	///////////////////////////////
//		if(postdlg->IsWriteSamePosition())
//		{
//				WriteFile(postdlg->GetPauseFirstCode(),m_strNULL);
//		}
	}
	m_bSqcOn = true;
}

void CPostProcessor::WriteDrillCut()
{
	CDPoint ptold;
	int nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? CYCLE_ABS_FST : CYCLE_INC_FST;
	ptold = m_pGrpCur->GetStartPoint();
	ConvertPost(nConvert,_T(""),_T(""),ptold,1,FALSE,NULL,FALSE);
}

void CPostProcessor::WriteHead(CClLinkList * pList)
{
	ConvertPost(POST_HEAD,_T(""),_T(""),CDPoint(0,0),0,FALSE,NULL,FALSE,0,5);  // Head 
/*	if(postdlg->m_dlgGeneral.m_bCutLength)   // 가공길이 출력
	{
		CString str;
		str.Format(_T("(LENGTH %0.2f)"),pList->GetLinkLength1st(LNG_CL));
		WriteFile(str,postdlg->GetEOBCode());
	}
*/	if(postdlg->GetMainInitialCode().GetLength() > 0)
		WriteFile(postdlg->GetMainInitialCode(),postdlg->GetEOBCode());  //mirror/rotate etc.. 취소 
}

void CPostProcessor::WriteTail(CClLinkList * pList,CPtrArray * pArray,BOOL bOldAxis,int nThreadType)
{
	int nConvert;
	if(postdlg->IsHomeReturn())
	{ //가공 완료후 원점 복귀
		bool bsame = false;
		if( m_ptHome.Length(m_ptOld) < 0.001)
			bsame = true;
		nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_RAPID : MOVE_INC_RAPID;
		if(pArray && (pArray->GetSize() > 0))
		{
			WriteFile(postdlg->GetBreakCode(nThreadType),m_strNULL);
			for(int ii = 0; ii < pArray->GetSize(); ii++)
			{///  삽입 급속 이동 점 
				CCl_Ele * pTemp;
				pTemp =(CCl_Ele *)pArray->GetAt(ii);
				ConvertPost(nConvert,_T(""),_T(""),pTemp->GetXYPoint(),0,FALSE,pTemp,FALSE);
			}
		}
		else
		{
			if(bsame == false)
				WriteFile(postdlg->GetBreakCode(nThreadType),m_strNULL);
			else if((nThreadType > 0) && (postdlg->IsByConditionAutoCut() == TRUE))
				WriteFile(postdlg->GetBreakCode(nThreadType),m_strNULL);
		}
		if(bsame == false)
		{
			WriteMoveNextPosition(-1,bOldAxis,m_ptHome,NULL,true);
		}
	}
	ConvertPost(POST_TAIL,_T(""),_T(""),CDPoint(0,0),0,FALSE,NULL,FALSE,0,1);  //Tail
}


void CPostProcessor::WriteMoveNextPosition(int no,BOOL b4Axis,CDPoint ptNext,CCl_Ele *  pEle,bool bReturnHome)
{
	int nConvert,gCode;
	CDPoint ptRpd;
	nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_RAPID : MOVE_INC_RAPID;
	if(bReturnHome == true)
	{
		gCode = 0;
	}
	else
	{
		gCode = 1;
		nConvert += 2;
	}

	if(b4Axis)
		nConvert += AXIS4SHIFT;
/*	if(postdlg->m_dlgGeneral.m_bOneAxis)
	{
		if(m_ptOld.Length(ptNext,DIR_X)	< m_ptOld.Length(ptNext),DIR_Y)
		{
			if(m_ptOld.Length(ptNext,DIR_X) > 0.001)
			{
				ptRpd = CDPoint(ptNext.x,m_ptOld.y);
				ConvertPost(nConvert,_T(""),_T(""),ptRpd,0,FALSE,NULL,FALSE);
			}
		}
		else
		{
			if(m_ptOld.Length(ptNext,DIR_Y) > 0.001)
			{
				ptRpd = CDPoint(m_ptOld.x,ptNext.y);
				ConvertPost(nConvert,_T(""),_T(""),ptRpd,0,FALSE,NULL,FALSE);
			}
		}
	}
*/
	if(pEle == NULL)
	{
		ConvertPost(nConvert,_T(""),_T(""),ptNext,gCode,FALSE,pEle,FALSE);
	}
	else
	{
		double oldedm = m_nEDMOld;
		double oldfeed = m_dFeedOld;
		m_nEDMOld = pEle->GetEDMCondition(no);
		m_dFeedOld = pEle->GetFeedrate(no);
		ConvertPost(nConvert,_T(""),_T(""),ptNext,gCode,FALSE,pEle,FALSE);
		m_nEDMOld = oldedm;
		m_dFeedOld = oldfeed;
	}
	m_ptOld = ptNext;
}

void CPostProcessor::WriteNextPosition(int curCut,int fincut)
{
	CCl_Ele * pTemp;
	if((curCut+1) < fincut)
	{
		for(int noskip = curCut+1; noskip < fincut; noskip++)
		{
			if(m_pGrpCur->GetCondition()->IsSkipCut(noskip) == FALSE)
			{
				pTemp = m_pGrpCur->GetPostprocessEle(noskip,0);
				if(pTemp)
				{
					double templng = m_ptOld.Length(pTemp->GetXYPoint());
					if(templng > ZERO)
					{
						if(m_pGrpCur->GetCondition()->GetPathType() == PATH_PUNCH)
						{
							WriteMoveNextPosition(curCut,m_pGrpCur->Is4AxisCut(),pTemp->GetXYPoint(),pTemp,true);
						}
						else if(templng > 5)
						{
							postdlg->m_bThread = FALSE;
							WriteMoveNextPosition(curCut,m_pGrpCur->Is4AxisCut(),pTemp->GetXYPoint(),pTemp,true);
							postdlg->m_bThread = TRUE;
						}
						else
							WriteMoveNextPosition(curCut,m_pGrpCur->Is4AxisCut(),pTemp->GetXYPoint(),pTemp,false);
					}
					break;
				}
			}
		}
		m_ptOld = pTemp->GetXYPoint();
	}
}


void CPostProcessor::Write_NC_Drill_File(CString filename)
{
	m_file = NULL;
	_wfopen_s(&m_file,filename,_T("wt"));
	if(m_file == NULL)
	{
		CString sTemp;
		sTemp.Format(_T("The file not opend(%s)"),filename);
		AfxMessageBox(sTemp);
		return;
	}
	int nosqc = postdlg->m_dlgGeneral.m_iSqc;
//	postdlg->m_dlgGeneral.m_iQsc = 0;
////////////////////////////////////////////////////////////
// Head 부문
	int nConvert;
	CDPoint ptold;
  CClLinkList * pLink;// = g_pDArray->GetAt(pFrame->GetCurrentLayer());
	nConvert = g_GetArrayWire()->GetLayer();
	pLink = g_GetArrayWire()->GetAt(nConvert)->GetHeadCL();
	m_orgX = g_GetArrayWire()->GetAt(nConvert)->GetOriginPoint().x;
	m_orgY = g_GetArrayWire()->GetAt(nConvert)->GetOriginPoint().y;


	nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? CYCLE_ABS_FST : CYCLE_INC_FST;

	m_nCutCLNo = 0;
	ConvertPost(POST_HEAD,_T(""),_T(""),pLink->GetLinkHomeStartPoint(),0,FALSE,NULL,FALSE);
	ConvertPost(POST_SET,_T(""),_T(""),pLink->GetLinkHomeStartPoint(),92,FALSE,NULL,FALSE);

	BOOL bfirst = FALSE;
	m_pGrpCur = pLink->GetAt(0);
	nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? CYCLE_ABS_FST : CYCLE_INC_FST;
	ptold = m_pGrpCur->GetStartPoint();
	ConvertPost(nConvert,_T(""),_T(""),ptold,1,FALSE,NULL,FALSE);
	nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? CYCLE_ABS : CYCLE_INC;
	m_pGrpCur = m_pGrpCur->m_pNext;
	while(m_pGrpCur)
	{
		ptold = m_pGrpCur->GetStartPoint();
		ConvertPost(nConvert,_T(""),_T(""),ptold,1,FALSE,NULL,FALSE);
		m_pGrpCur = m_pGrpCur->m_pNext;
	}
	ConvertPost(POST_TAIL,_T(""),_T(""),pLink->GetLinkHomeStartPoint(),0,FALSE,NULL,FALSE);
	fclose(m_file);
}


void CPostProcessor::Write_NC_Charmill_CMD(CString filename)
{
////////////////////////////////////////////////////////////
// Head 부문
	int nLastThread = 0;
	int ii = 1;
	int nConvert;
	CDPoint ptRpd;
	double dCutLength = 0.;
	CCl_Ele * pTemp;
	CPtrArray * pArray;
	BOOL bSplit = FALSE;
	int noStart,nCLRepeat;
	BOOL bOldAxis = FALSE;
	BOOL bAutoCut = FALSE;
	int noArr = g_GetArrayWire()->GetSize();
	CClLinkList * pList;
	for(int noLink = 1; noLink < noArr; noLink++)
	{
		m_file = NULL;
		_wfopen_s(&m_file,filename,_T("wt"));
		if(m_file == NULL)
		{
			CString sTemp;
			sTemp.Format(_T("The file not opend(%s)"),filename);
			AfxMessageBox(sTemp);
			return;
		}
		pList = g_GetArrayWire()->GetAt(noLink)->GetHeadCL();
		if(postdlg->IsWriteCurLayer() == TRUE)
		{
			if(g_GetArrayWire()->GetLayer() != noLink)
				continue;
		}
		if((pList->IsDraw() && (pList->GetSize() > 0)))
		{
			m_bDiaCom = FALSE;
			m_TaperAngOld = 0.;  // 시작 각도는 0이로 한다.
			m_GCodeOld = m_nDiaComOld = m_nEDMOld = m_nOffsetOld = m_dFeedOld = m_TaperAngOld = -1;
			m_z1 = m_z2 = m_z5 = 1e5;
			m_pGrpCur = NULL;
			m_nCutGrpNo = 0;
			m_nCutCLNo = 0;
/////////// define Origin Point
			m_orgX = g_GetArrayWire()->GetAt(noLink)->GetOriginPoint().x;
			m_orgY = g_GetArrayWire()->GetAt(noLink)->GetOriginPoint().y;
			m_ptHome = pList->GetLinkHomeStartPoint();
////////////
			WriteHead(pList);
			pList->SetHeadStringEmpty();
			WriteHeadandCompasation(pList); // 헤더 데이타와 보정값 출력  TOOL_CHANGE

			m_ptOld = m_ptHome;
			m_pt4Old = m_ptOld;

			if((m_ptOld.Length(pList->GetAt(0)->GetStartPoint()) > 0.001) || !postdlg->IsWriteOriginPoint())
			{ // 원점 설정
				ConvertPost(POST_SET,_T(""),_T(""),m_ptHome,92,FALSE,NULL,FALSE);
			}
			pList->SetPostBusy(); // 모든 그룹을 가동 할수 있게 한다
			m_pGrpCur = pList->GetAt(0);

			if(pList->GetAt(0)->GetPostprocessEle(0,0)->GetLength(m_ptOld) <= 0.001)
			{
				postdlg->m_bThread = FALSE;
				if(postdlg->Is1stCuttingCode())
				{
						WriteFile(postdlg->GetThreadCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
				}
				else
					postdlg->m_bThread = TRUE;
			}
			else
			{
				postdlg->m_bThread = TRUE;
				if(postdlg->Is1stCuttingCode())
				{
						pArray = pList->GetArrayRapid();
						if(pArray->GetSize() > 0)
						{
							CCl_Ele * pTemp;
							pTemp = (CCl_Ele *)pArray->GetAt(0);
							if(pTemp->GetMoveType() == MOVE_LINE_RAPID)
								WriteFile(postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
							else
							{
								postdlg->m_bThread = FALSE;
								WriteFile(postdlg->GetThreadCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
							}
						}
						else
							WriteFile(postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
				}
				else
					postdlg->m_bThread = FALSE;
			}

//			WriteRapidPosition(NULL,pArray,FALSE,FALSE);
			for(m_nCutGrpNo = 0; m_nCutGrpNo < No_SQC_Array; m_nCutGrpNo++)  
			{  ////// 반복 횟수만큼 NC데이타를 출력한다.
				m_pClOld = NULL;
				m_pGrpCur = pList->GetAt(0);
				m_noSqc = 1;
				pArray = pList->GetArrayRapid();

				while(m_pGrpCur)
				{
					if(m_pGrpCur->GetCutType() == DRILL_CUT)
					{
						WriteDrillCut();
						nCLRepeat = 0;
					}
					else
					{
		////////// 기계모드 지정에 따라 가공조건을 바꾼다.
						nCLRepeat = m_pGrpCur->GetBreak_Post_Position(0);  // 
						if((m_pGrpCur->GetPathType() == PATH_AUTO_ONE) || (m_pGrpCur->GetPathType() == PATH_AUTO_ZIGZAG))
							bAutoCut = TRUE;
						bOldAxis = m_pGrpCur->Is4AxisCut();
						m_bCorelesscut = FALSE;
			/////////////////////////////////////////////////////////////////////
						if(postdlg->m_dlgGeneral.IsSplitOutput())
						{
							if(m_pGrpCur->GetCondition()->IsSplitLayer())
								bSplit = TRUE;
						}
			// 이동 시작
						noStart = m_pGrpCur->GetPostCount(0);
						if(noStart < m_pGrpCur->GetCutSizeReal() )
						{
			// 이동 루틴 끝
							m_nCutCLNo = noStart;
							WriteRapidPosition(m_pGrpCur->GetPostprocessEle(noStart,0),pArray,FALSE,TRUE);
							for(m_nCutCLNo = noStart; m_nCutCLNo < nCLRepeat; m_nCutCLNo++)
							{
								m_nDiaComOld = m_nEDMOld = m_nOffsetOld = -9999;
								if(m_pGrpCur->GetCondition()->IsSkipCut(m_nCutCLNo) == TRUE)
										continue; // 가공조건에서 비활성와 되있으면 건너뛴다. 
								ConvertGeo2CL(m_nCutCLNo);	 // 그룹의 요소를 출력한다.
								WriteNextPosition(m_nCutCLNo,nCLRepeat); // 
							} // for m_nCutCLNo
							m_pGrpCur->SetPostCount(nCLRepeat);
							m_pGrpCur->GetCondition()->ResetPostprocessDefineID();
							pArray = m_pGrpCur->m_pArrRapidPoint;

							if(m_pGrpCur && !m_pGrpCur->IsDone() && bSplit && !postdlg->IsSplit2File())
								SplitPunchCode(m_pGrpCur);

							if(m_pGrpCur->m_pNext == NULL)
								WriteRapidPosition(NULL,pArray,FALSE,TRUE);
						}
						nLastThread = m_pGrpCur->GetCondition()->GetThreadType(0);
					}
					m_pGrpCur = m_pGrpCur->m_pNext;
					ii++;
					m_noSqc++;
				}  // while m_pGrpCur != NULL
				if(bSplit && (m_nCutGrpNo == 0))
				{
					if(postdlg->IsHomeReturn())
					{ //가공 완료후 원점 복귀
						if(pArray->GetSize() > 0)
						{
							WriteFile(postdlg->GetBreakCode(nLastThread),m_strNULL);
							for(int ii = 0; ii < pArray->GetSize(); ii++)
							{///  삽입 급속 이동 점 
								pTemp =(CCl_Ele *)pArray->GetAt(ii);
								ConvertPost(nConvert,_T(""),_T(""),pTemp->GetXYPoint(),0,FALSE,pTemp,FALSE);
							}
						}
						else
						{
							if(pList->GetLinkHomeStartPoint().Length(m_ptOld) > 0.001)
								WriteFile(postdlg->GetBreakCode(),m_strNULL);
						}
						nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_RAPID : MOVE_INC_RAPID;
						ConvertPost(nConvert,_T(""),_T(""),pList->GetLinkHomeStartPoint(),0,FALSE,pList->GetAt(0)->GetAt(0),FALSE);  //Set
					}
					ConvertPost(POST_TAIL,_T(""),_T(""),CDPoint(0,0),0,FALSE,NULL,FALSE);  //Tail 
					if(postdlg->IsSplit2File())
					{
						fclose(m_file);
						int nn = filename.ReverseFind('.');
						filename.Insert(nn,_T("-1"));
						m_file = NULL;
						_wfopen_s(&m_file,filename,_T("wt"));
						if(m_file == NULL)
						{
							CString sTemp;
							sTemp.Format(_T("The file not opend(%s)"),filename);
							AfxMessageBox(sTemp);
							return;
						}
					}

					m_ptOld = pList->GetAt(0)->GetStartPoint_Indi(0);
					m_pt4Old = pList->GetLinkHomeStartPoint();
					ConvertPost(POST_HEAD,_T(""),_T(""),CDPoint(0,0),0,FALSE,NULL,FALSE);  // Head 

					if((m_ptOld.Length(m_pt4Old) > 0.001) || postdlg->IsWriteOriginPoint())
					{
						ConvertPost(POST_SET,_T(""),_T(""),pList->GetLinkHomeStartPoint(),92,FALSE,NULL,FALSE);
					}
					m_ptOld = pList->GetLinkHomeStartPoint();
					m_pt4Old = m_ptOld;
				}  // (bSplit && (m_nCutGrpNo == 0))

				if((postdlg->IsAutoCut() != 0) && (m_nCutGrpNo == 0) && (bAutoCut == TRUE))
				{
					m_bRestCut = TRUE;
					WriteFile(postdlg->GetAutoCutStopCode(),m_strNULL);
					m_bRestCut = FALSE;
				}
			} // for m_nCutGrpNo
			m_nCutCLNo = 0; // 원점 복귀시 skip코드 생략하기 위해서 0로 한다.
			WriteTail(pList,NULL,bOldAxis,nLastThread);
//			WriteTail(pList,pArray,bOldAxis,nLastThread);
		} //if((pList->IsDraw() && (pList->GetSize() > 0)))
		m_GCodeOld = 9999;
		m_bDiaCom = FALSE;
//		m_strWrite.Empty();
		m_bRvsCut = FALSE;
		m_nCutCLNo = 0;
	}	//for(int noLink = 1; noLink < noArr; noLink++)
	fclose(m_file);
	return;
}

void CPostProcessor::Write_NC_File(CString filename)
{
	if((m_file = _wfopen(filename,_T("wt"))) == NULL)
	{
		CString sTemp;
		sTemp.Format(_T("The file not opend(%s)"),filename);
		AfxMessageBox(sTemp);
		return;
	}

////////////////////////////////////////////////////////////
// Head 부문
	int nLastThread = 0;
	int ii = 1;
	int nConvert;
	CDPoint ptRpd;
	double dCutLength = 0.;
	CCl_Ele * pTemp;
	CPtrArray * pArray;
	BOOL bSplit = FALSE;
	int noStart,nCLRepeat;
	BOOL bOldAxis = FALSE;
	BOOL bAutoCut = FALSE;
	int noArr = g_GetArrayWire()->GetSize();
	for(int noLink = 1; noLink < noArr; noLink++)
	{
		m_pList = g_GetArrayWire()->GetAt(noLink)->GetHeadCL();
		if(postdlg->IsWriteCurLayer() == TRUE)
		{
			if(g_GetArrayWire()->GetLayer() != noLink)
				continue;
		}
		if((m_pList->IsDraw() && (m_pList->GetSize() > 0)))
		{
			m_bDiaCom = FALSE;
			m_TaperAngOld = 0.;  // 시작 각도는 0이로 한다.
			m_GCodeOld = m_nDiaComOld = m_nEDMOld = m_nOffsetOld = m_dFeedOld = m_TaperAngOld = -1;
			m_z1 = m_z2 = m_z5 = 1e5;
			m_pGrpCur = NULL;
			m_nCutGrpNo = 0;
			m_nCutCLNo = 0;
/////////// define Origin Point
			m_orgX = g_GetArrayWire()->GetAt(noLink)->GetOriginPoint().x;
			m_orgY = g_GetArrayWire()->GetAt(noLink)->GetOriginPoint().y;
			m_ptHome = m_pList->GetLinkHomeStartPoint();
////////////
			WriteHead(m_pList);
			m_pList->SetHeadStringEmpty();
			WriteHeadandCompasation(m_pList); // 헤더 데이타와 보정값 출력  TOOL_CHANGE

			m_ptOld = m_ptHome;
			m_pt4Old = m_ptOld;

			if((m_ptOld.Length(m_pList->GetAt(0)->GetStartPoint()) > 0.001) ||
								!postdlg->IsWriteOriginPoint() || (m_bWindow == TRUE))
			{ // 원점 설정
				ConvertPost(POST_SET,_T(""),_T(""),m_ptHome,92,FALSE,NULL,FALSE);
			}
			m_pList->SetPostBusy(); // 모든 그룹을 가동 할수 있게 한다
			m_pGrpCur = m_pList->GetAt(0);

			if(m_pList->GetAt(0)->GetPostprocessEle(0,0)->GetLength(m_ptOld) <= 0.001)
			{
				postdlg->m_bThread = FALSE;
				if(postdlg->Is1stCuttingCode())
				{
						WriteFile(postdlg->GetThreadCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
				}
				else
					postdlg->m_bThread = TRUE;
			}
			else
			{
				postdlg->m_bThread = TRUE;
				if(postdlg->Is1stCuttingCode())
				{
						pArray = m_pList->GetArrayRapid();
						if(pArray->GetSize() > 0)
						{
							CCl_Ele * pTemp;
							pTemp = (CCl_Ele *)pArray->GetAt(0);
							if(pTemp->GetMoveType() == MOVE_LINE_RAPID)
								WriteFile(postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
							else
							{
								postdlg->m_bThread = FALSE;
								WriteFile(postdlg->GetThreadCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
							}
						}
						else
							WriteFile(postdlg->GetBreakCode(m_pGrpCur->GetCondition()->GetThreadType(m_noMach)),m_strNULL);
				}
				else
					postdlg->m_bThread = FALSE;
			}

//			WriteRapidPosition(NULL,pArray,FALSE,FALSE);
			for(m_nCutGrpNo = 0; m_nCutGrpNo < No_SQC_Array; m_nCutGrpNo++)  
			{  ////// 반복 횟수만큼 NC데이타를 출력한다.
				m_pClOld = NULL;
				m_pGrpCur = m_pList->GetAt(0);

				m_noSqc = 1;
				pArray = m_pList->GetArrayRapid();

				while(m_pGrpCur)
				{
					if(m_pGrpCur->GetCutType() == DRILL_CUT)
					{
						WriteDrillCut();
						nCLRepeat = 0;
					}
					else
					{
						if((m_bWindow == TRUE) && (m_pGrpCur->IsSelected() == false))
						{
								m_pGrpCur = m_pGrpCur->m_pNext;
								continue;
						}
		////////// 기계모드 지정에 따라 가공조건을 바꾼다.
						int zz = postdlg->m_dlgGeneral.IsCoreCutAfterPunchCut();
						if((m_nCutGrpNo == 1) && (postdlg->m_dlgGeneral.IsCoreCutAfterPunchCut() == TRUE))
						{
							if((m_pGrpCur->GetPathType() != PATH_AUTO_ONE) && (m_pGrpCur->GetPathType() != PATH_AUTO_ZIGZAG))
							{
								m_pGrpCur = m_pGrpCur->m_pNext;
								ii++;
								continue;
							}
						}
						nCLRepeat = m_pGrpCur->GetBreak_Post_Position(0);
						if((m_pGrpCur->GetPathType() == PATH_AUTO_ONE) || (m_pGrpCur->GetPathType() == PATH_AUTO_ZIGZAG))
							bAutoCut = TRUE;
						bOldAxis = m_pGrpCur->Is4AxisCut();
						m_bCorelesscut = FALSE;
			/////////////////////////////////////////////////////////////////////
						if(postdlg->m_dlgGeneral.IsSplitOutput())
						{
							if(m_pGrpCur->GetCondition()->IsSplitLayer())
								bSplit = TRUE;
						}
			// 이동 시작
						noStart = m_pGrpCur->GetPostCount(0);
						if(noStart < m_pGrpCur->GetCutSizeReal() )
						{
			// 이동 루틴 끝
							m_nCutCLNo = noStart;
							WriteRapidPosition(m_pGrpCur->GetPostprocessEle(noStart,0),pArray,FALSE,TRUE);
							for(m_nCutCLNo = noStart; m_nCutCLNo < nCLRepeat; m_nCutCLNo++)
							{
								m_nDiaComOld = m_nEDMOld = m_nOffsetOld = -9999;
								if(m_pGrpCur->GetCondition()->IsSkipCut(m_nCutCLNo) == TRUE)
										continue; // 가공조건에서 비활성와 되있으면 건너뛴다. 
								ConvertGeo2CL(m_nCutCLNo);	 // 그룹의 요소를 출력한다.
								WriteNextPosition(m_nCutCLNo,nCLRepeat); // 
							} // for m_nCutCLNo
							m_pGrpCur->SetPostCount(nCLRepeat);
							m_pGrpCur->GetCondition()->ResetPostprocessDefineID();
							pArray = m_pGrpCur->m_pArrRapidPoint;

							if(m_pGrpCur && !m_pGrpCur->IsDone() && bSplit && !postdlg->IsSplit2File())
								SplitPunchCode(m_pGrpCur);

							if(m_pGrpCur->m_pNext == NULL)
								WriteRapidPosition(NULL,pArray,FALSE,TRUE);
						}
						nLastThread = m_pGrpCur->GetCondition()->GetThreadType(0);
					}
					m_pGrpCur = m_pGrpCur->m_pNext;
					ii++;
					m_noSqc++;
				}  // while m_pGrpCur != NULL
				if(bSplit && (m_nCutGrpNo == 0))
				{
					if(postdlg->IsHomeReturn())
					{ //가공 완료후 원점 복귀
						if(pArray->GetSize() > 0)
						{
							WriteFile(postdlg->GetBreakCode(nLastThread),m_strNULL);
							for(int ii = 0; ii < pArray->GetSize(); ii++)
							{///  삽입 급속 이동 점 
								pTemp =(CCl_Ele *)pArray->GetAt(ii);
								ConvertPost(nConvert,_T(""),_T(""),pTemp->GetXYPoint(),0,FALSE,pTemp,FALSE);
							}
						}
						else
						{
							if(m_pList->GetLinkHomeStartPoint().Length(m_ptOld) > 0.001)
								WriteFile(postdlg->GetBreakCode(),m_strNULL);
						}
						nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_RAPID : MOVE_INC_RAPID;
						ConvertPost(nConvert,_T(""),_T(""),m_pList->GetLinkHomeStartPoint(),0,FALSE,m_pList->GetAt(0)->GetAt(0),FALSE);  //Set
					}
					ConvertPost(POST_TAIL,_T(""),_T(""),CDPoint(0,0),0,FALSE,NULL,FALSE);  //Tail 
					if(postdlg->IsSplit2File())
					{
						fclose(m_file);
						int nn = filename.ReverseFind('.');
						filename.Insert(nn,_T("-1"));
						m_file = NULL;
						_wfopen_s(&m_file,filename,_T("wt"));
						if(m_file == NULL)
						{
							CString sTemp;
							sTemp.Format(_T("The file not opend(%s)"),filename);
							AfxMessageBox(sTemp);
							return;
						}
					}

					m_ptOld = m_pList->GetAt(0)->GetStartPoint_Indi(0);
					m_pt4Old = m_pList->GetLinkHomeStartPoint();
					ConvertPost(POST_HEAD,_T(""),_T(""),CDPoint(0,0),0,FALSE,NULL,FALSE);  // Head 

					if((m_ptOld.Length(m_pt4Old) > 0.001) || postdlg->IsWriteOriginPoint())
					{
						ConvertPost(POST_SET,_T(""),_T(""),m_pList->GetLinkHomeStartPoint(),92,FALSE,NULL,FALSE);
					}
					m_ptOld = m_pList->GetLinkHomeStartPoint();
					m_pt4Old = m_ptOld;
				}  // (bSplit && (m_nCutGrpNo == 0))

				if((postdlg->IsAutoCut() != 0) && (m_nCutGrpNo == 0) && (bAutoCut == TRUE))
				{
					m_bRestCut = TRUE;
					WriteFile(postdlg->GetAutoCutStopCode(),m_strNULL);
					m_bRestCut = FALSE;
				}
			} // for m_nCutGrpNo
			m_nCutCLNo = 0; // 원점 복귀시 skip코드 생략하기 위해서 0로 한다.
			WriteTail(m_pList,NULL,bOldAxis,nLastThread);
//			WriteTail(pList,pArray,bOldAxis,nLastThread);
		} //if((pList->IsDraw() && (pList->GetSize() > 0)))
		m_GCodeOld = 9999;
		m_bDiaCom = FALSE;
//		m_strWrite.Empty();
		m_bRvsCut = FALSE;
		m_nCutCLNo = 0;
	}	//for(int noLink = 1; noLink < noArr; noLink++)
	fclose(m_file);
	return;
}


CString CPostProcessor::IncreaseFileName(CString strFile)
{
	CString str;
	int count;
	count = strFile.ReverseFind('.');
	if(count >= 0)
		strFile = strFile.Left(count);
	count = strFile.GetLength();
	if(count == 0)
	{
		str = '1';
		return str;
	}
	int i;
	for(i=count-1; i >= 0; i--)
	{ 
		wchar_t temp = strFile.GetAt(i); 
		
		// 입력된 키가 0 ~ 9 사이인가를 체크. 
		if(temp >= '0' && temp <= '9') continue; 
        else break; 
	}

	CString sz1,sz2;
	sz1 = strFile.Left(i+1);
	sz2 = strFile.Mid(i+1);
	if(sz2.IsEmpty())
	{
		str = sz1 + '1';
	}
	else
	{
		int no;
		no = _ttoi(sz2);
		no++;
		if(no > 10000)
			no = 0;
		str.Format(_T("%s%d"),sz1,no);
	}
	return str;
}

void CPostProcessor::WriteKMT(int machtype,CString filename)
{
#ifndef _DEBUG
	if(Checklock() == FALSE)
	{
		AfxMessageBox(_T("Lock not found. Check USB port."));
		return;
	}
#endif
	CString szMachName,extention,postName,fileName,szFile,strDir;
	postdlg = new CWirePostListSetup(machtype,szMachName);
//	postdlg->OnInitDialog();
	CWinApp *pApp = AfxGetApp();
	if(machtype == 0)
	{
		postName = g_GetName_Post(0);
//		postName = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_1"),_T("None"));
	}
	else if(machtype == 1)
	{
		postName = g_GetName_Post(1);
//		postName = pApp->GetProfileString(_T("WIRE_PARAM_SET"), _T("MACH_NAME_2"),_T("None"));
	}
	if(postdlg->ReadParameterFile(postName) == FALSE)
		return;


	extention = postdlg->GetExtentionName();
	m_noMach = machtype;

	 switch(postdlg->GetPeriodSize())
	 {
		 case 1:m_strDecimal = "%0.1f";break;
		 case 2:m_strDecimal = "%0.2f";break;
		 case 3:m_strDecimal = "%0.3f";break;
		 case 4:m_strDecimal = "%0.4f";break;
		 case 5:m_strDecimal = "%0.5f";break;
		 default:m_strDecimal = "%0.1f";break;
	 }
	if(extention.Find('.') < 0)
		extention = _T(".")+extention;

	fileName.Format(_T("%s%s%s"),"",filename,extention);
	Write_NC_File(fileName);
	delete postdlg->m_dlgGeneral.m_psHeaderArr;
	delete postdlg;
	postdlg = NULL;
}

void CPostProcessor::WriteCommon(int machtype)
{
	CWinApp *pApp = AfxGetApp();
	BOOL bClSplit = FALSE;
	CString szFile;
	CString extention;
	extention = postdlg->GetExtentionName();
	if(extention.IsEmpty())
		extention = ".nc";

	pApp->WriteProfileString(_T("DIRECTORY"), _T("EXTENTION"), extention);
	CString str;
	str.Format(_T("%s%s%s%s%s"),_T("NC files(*"),extention,_T(")|*"),extention,_T("|All Files (*.*)|*.*||"));

	CString strDir = pApp->GetProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), _T("c:\\"));
//	::SetCurrentDirectory(strDir);
	szFile = pApp->GetProfileString(_T("DIRECTORY"), _T("NCFILENAME"), _T("mycam"));
	szFile = IncreaseFileName(szFile);
	strDir += szFile;
	CFileDialog dlg(FALSE, extention, strDir,OFN_HIDEREADONLY |OFN_EXPLORER | OFN_OVERWRITEPROMPT,str,NULL );

	CString strfile,strPath;
	if(dlg.DoModal() ==IDOK)
	{
		strPath = dlg.GetPathName();
		strfile = dlg.GetFileName();
	}
	else 
		return ;

	int nPrd = strPath.ReverseFind('\\');
	strPath = strPath.Left(nPrd+1);
//	str.Format(_T("%s\\%s",strDir,strfile);
	pApp->WriteProfileString(_T("DIRECTORY"), _T("CURRENTDIR_NC"), strPath);
	if(strfile.Find('.') > 0)
		strfile = strfile.Left(strfile.Find('.'));
	pApp->WriteProfileString(_T("DIRECTORY"), _T("NCFILENAME"), strfile);
//////////// 포스트 변수를 초기화 한다.
	//m_noMach = 0; // 기계 번호
	CString postName,fileName;
	int nCheckName = postdlg->GetNoCheckPostName();
	int nBit;
	int nResult,noutputtype;

	noutputtype = g_GetPostType(); 
	m_bSqcOn = true;
	for(m_noMach=0; m_noMach < NO_MAX_MACHINE; m_noMach++)
	{

		nBit = 1 << m_noMach;
		nResult = nCheckName & nBit;
		if(nResult == FALSE) continue;
		postName = postdlg->GetPostFileName(m_noMach);
		postdlg->ReadParameterFile(postName);
		extention = postdlg->GetExtentionName();
		if(extention.IsEmpty())
			extention = _T(".nc");
		if(extention.Find('.') < 0)
			extention = _T(".")+extention;

		if(noutputtype == 0)
			fileName.Format(_T("%s%s%s"),strPath,strfile,extention);
		else
			fileName.Format(_T("%s%s-%d%s"),strPath,strfile,m_noMach+1,extention);

		 switch(postdlg->GetPeriodSize())
		 {
			 case 1:m_strDecimal = "%0.1f";break;
			 case 2:m_strDecimal = "%0.2f";break;
			 case 3:m_strDecimal = "%0.3f";break;
			 case 4:m_strDecimal = "%0.4f";break;
			 case 5:m_strDecimal = "%0.5f";break;
			 default:m_strDecimal = "%0.1f";break;
		 }
		if(postdlg->m_dlgGeneral.m_iMachType == MACH_DRILL)
			Write_NC_Drill_File(fileName);
		else if(postdlg->m_dlgGeneral.m_iMachType == MACH_CHARMILL_CMD)
		{
			Write_NC_File(fileName);
//			Write_NC_Charmill_CMD(fileName);
		}
		else 
			Write_NC_File(fileName);
	}
	SendMessageCommand(MSG_DONE,-1,NULL);

	if(postdlg->IsDBLoad())
	{
		CDataBaseDlg dlg(g_GetArrayWire());
		dlg.DoModal();
	}
	if(postdlg->IsEdit())
	{
		ShellExecute(NULL, _T("open"), _T("notepad.exe"), dlg.GetPathName(), NULL, SW_SHOW);
	}
//	AfxGetApp()->WriteProfileInt(_T("POST"),_T("PGM_NO"),++postdlg->m_dlgGeneral.m_iPrgNo);
	return ;
}

void CPostProcessor::OnLButtonDown(UINT nFlags, CPoint point)
{ 

	switch(m_iLBtnCount)
	{
		case 0:
			Select(m_iLBtnCount,point);
		break;
	}
}

/*
void CPostProcessor::OnMouseMove(UINT nFlags, CPoint point)
{
//	if(m_ZoomCnt == 1)
	//	g_SendMessage_VIEW(RULER_OFF,(PVOID)m_ZoomCnt);

}
*/

void CPostProcessor::OnRButtonDown(UINT nFlags, CPoint point)
{ 
	PostExec();
}

void CPostProcessor::SplitPunchCode(CCl_Group * pGrp)
{
/*	if(!pGrp->IsDone())
	{
		ConvertPost(POST_TAIL,"","",CDPoint(0,0),0,FALSE,NULL);  //Tail 
		ConvertPost(POST_HEAD,"","",CDPoint(0,0),0,FALSE,NULL);  // Head 
		if(pGrp->m_pNext)
			ConvertPost(POST_SET,"","",pGrp->m_pNext->GetStartPoint(),92,FALSE,NULL);
		pGrp->SetDone();
	}
*/
}

void CPostProcessor::WriteCL2NC(short int axis, CCl_Ele * pEle, double Taperang,BOOL bApp)
{  // mode = 0 이면 일반요소 2이면 코너째기
	int nConvert;
//	if(pEle->IsPause() == STR_WIRE_THREAD)
//		WriteFile(postdlg->GetThreadCode(),m_strNULL);
#ifdef _DEBUG
	pEle->glPlotEntity(g_GetViewHDC(),g_GetOpenGLHDC(),g_GetViewProperty(),RGB(255,0,0));
#endif
	if(axis == AXIS_2)
	{	
		double rad =postdlg->GetToleranceSplit();
		if(!postdlg->IsRad2Line() || (pEle->GetRadius() < rad))
		{
			switch(pEle->GetMoveType())   ////////////  직선 가공
			{
				case MOVE_LINE_RAPID:	
				{
					nConvert = MOVE_ABS_RAPID;
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,bApp);
				}break;
				case MOVE_LINE:
				{
					nConvert = MOVE_ABS_LINE;
					if(!postdlg->m_dlgGeneral.IsIncreaseMode())
						nConvert++;
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,bApp);
				}break;
				case MOVE_ARC_CCW:
				{
					nConvert = MOVE_ABS_CCW;
					if(!postdlg->m_dlgGeneral.IsIncreaseMode())
						nConvert++;
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,bApp);
				}break;
				case MOVE_ARC_CW:
				{
					nConvert = MOVE_ABS_CW;
					if(!postdlg->m_dlgGeneral.IsIncreaseMode())
						nConvert++;
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,bApp);
				}break;
				case MOVE_LWPLINE:
				{
					CCl_Ele cl;
					cl.SetProperty(pEle,MODE_PROPERTY_BOTH_NOTCOLOR);
					cl.RemoveString();
					cl.SetPause(FALSE);

					CLine line;
					CArc arc;
					CLWPolyLine * pLine;
					pLine = (CLWPolyLine*)pEle->GetElement();
					double Elevation = pLine->GetPolyLine()->Elevation;
					ENT_LW_VERTEX * pVertex,* pOld;
					POSITION pos;//,posDel;
					pos = pLine->GetList()->GetHeadPosition();
					pOld = (ENT_LW_VERTEX*)pLine->GetList()->GetNext(pos);
					while (pos != NULL)
					{
						pVertex = (ENT_LW_VERTEX*)pLine->GetList()->GetNext(pos);
						if(pos == NULL)
						{
							cl.CopyProperty(pEle);
						}
						if(pOld->Bulge == 0)
						{
							nConvert = MOVE_ABS_LINE;
							if(!postdlg->m_dlgGeneral.IsIncreaseMode())
								nConvert++;
							line.SetRealPoint(&pOld->Point,&pVertex->Point);
							cl.SetElement(&line);
							cl.SetMoveType();
							ConvertPost(nConvert,_T(""),_T(""),line.GetPoint(FALSE),MOVE_LINE,postdlg->m_dlgGeneral.m_bModal,&cl,bApp);
						}
						else
						{
							pLine->Vertex2Arc(pOld,&pVertex->Point,NULL,&arc);
							if(pOld->Bulge > 0)
							{
								nConvert = MOVE_ABS_CCW;
								if(!postdlg->m_dlgGeneral.IsIncreaseMode())
									nConvert++;
								cl.SetElement(&arc);
								cl.SetMoveType();
								ConvertPost(nConvert,_T(""),_T(""),arc.GetPoint(FALSE),MOVE_ARC_CCW,postdlg->m_dlgGeneral.m_bModal,&cl,bApp);
							}
							else
							{
								nConvert = MOVE_ABS_CW;
								if(!postdlg->m_dlgGeneral.IsIncreaseMode())
									nConvert++;
								cl.SetElement(&arc);
								cl.SetMoveType();
								ConvertPost(nConvert,_T(""),_T(""),arc.GetPoint(FALSE),MOVE_ARC_CW,postdlg->m_dlgGeneral.m_bModal,&cl,bApp);
							}
						}
						cl.RemoveElement();
						pOld = pVertex;
					}
				}break;
			}
		}
		else
		{	
			nConvert = (postdlg->m_dlgGeneral.IsIncreaseMode()) ? MOVE_INC_LINE : MOVE_ABS_LINE;
			if(pEle->GetMoveType() == MOVE_LINE)   ////////////  직선 가공
				ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,bApp);
			else if(pEle->GetMoveType() == MOVE_ARC_CCW)   /////// 반시계 방향 가공
			{  // 원호를 직선으로 분할하여 출력
				CDPoint new_pt;
				double ii = g_wireGetTolerance(AXIS_2,0.01);
				double angS,angE;
				angS = pEle->GetCenterPoint().Angle(m_ptOld);
				angE = pEle->GetCenterPoint().Angle(pEle->GetXYPoint());
				double i = angS + ii;
				double angEnd = angE - angS;
				if(angEnd < 0)
					 angEnd = PI + PI + angEnd;
				angEnd = angS + angEnd;
				while (i <= angEnd)
				{
					new_pt = pEle->GetCenterPoint().Rotate(i,pEle->GetRadius());
					i = i + ii;
					ConvertPost(nConvert,_T(""),_T(""),new_pt,1,postdlg->m_dlgGeneral.m_bModal,pEle,FALSE);
				}
				CDPoint ptlast = pEle->GetCenterPoint().Rotate(angE,pEle->GetRadius());
				if(new_pt.Length(ptlast) > 0.01)
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),1,postdlg->m_dlgGeneral.m_bModal,pEle,FALSE);
			}
			else if(pEle->GetMoveType() == MOVE_ARC_CW)   /////// 시계 방향 가공
			{
				CDPoint new_pt;
				double ii = g_wireGetTolerance(AXIS_2,0.01);
				double angS,angE;
				angS = pEle->GetCenterPoint().Angle(m_ptOld);
				angE = pEle->GetCenterPoint().Angle(pEle->GetXYPoint());
				double i = angS - ii;
				double angEnd = angS - angE;
				if(angEnd < 0.)
					 angEnd = PI + PI + angEnd;
				angEnd = angS - angEnd;
				while (i >= angEnd)
				{
					new_pt = pEle->GetCenterPoint().Rotate(i,pEle->GetRadius());
					i = i - ii;
					ConvertPost(nConvert,_T(""),_T(""),new_pt,1,postdlg->m_dlgGeneral.m_bModal,pEle,FALSE);
				}
				CDPoint ptlast = pEle->GetCenterPoint().Rotate(angE,pEle->GetRadius());
				if(new_pt.Length(ptlast) > 0.01)
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),1,postdlg->m_dlgGeneral.m_bModal,pEle,FALSE);
			}
		}
	}
	else if(axis == AXIS_4)
	{
		switch(pEle->GetMoveType())
		{
			case MOVE_LINE:
			{  ////////////  직선 가공   /////////////////
				nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_LINE_4 : MOVE_INC_LINE_4;
				if(pEle->GetMoveType4() != MOVE_LINE)
					LineArcSplit13(nConvert,m_ptOld,m_pt4Old,pEle,m_pGrpCur->GetTolerance());
				else
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,bApp);
			}break;
			case MOVE_ARC_CCW:
			{ /////// 반시계 방향 가공
				BOOL b4 = postdlg->Is4AxisArcSplit();
				if(pEle->GetMoveType4() == MOVE_LINE)
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_LINE_4 : MOVE_INC_LINE_4;
					LineArcSplit31(nConvert,m_ptOld,m_pt4Old,pEle,m_pGrpCur->GetTolerance());
				}
				else if((pEle->GetMoveType4() != MOVE_LINE) && (b4 == FALSE))
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_CCW_4 : MOVE_INC_CCW_4;
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,FALSE);
				}
				else
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_LINE_4 : MOVE_INC_LINE_4;
					LineArcSplit33(nConvert,m_ptOld,m_pt4Old,pEle,m_pGrpCur->GetTolerance());
				}
			}break;
			case MOVE_ARC_CW:
			{ /////// 시계 방향 가공
				BOOL b4 = postdlg->Is4AxisArcSplit();
				if(pEle->GetMoveType4() == MOVE_LINE)
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_LINE_4 : MOVE_INC_LINE_4;
					LineArcSplit31(nConvert,m_ptOld,m_pt4Old,pEle,m_pGrpCur->GetTolerance());
				}
				else if((pEle->GetMoveType4() != MOVE_LINE) && (b4 == FALSE))
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_CW_4 : MOVE_INC_CW_4;
					ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),postdlg->m_dlgGeneral.m_bModal,pEle,FALSE);
				}
				else
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_LINE_4 : MOVE_INC_LINE_4;
					LineArcSplit33(nConvert,m_ptOld,m_pt4Old,pEle,m_pGrpCur->GetTolerance());
				}
			}break;
			case MOVE_LWPLINE:
			{
				if(pEle->GetMoveType4() == MOVE_LWPLINE)
				{
					nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? MOVE_ABS_LINE_4 : MOVE_INC_LINE_4;
					PLine2PLineSplit44(nConvert,m_ptOld,m_pt4Old,pEle,m_pGrpCur->GetTolerance());
				}
			}break;
		}
	}  // 4축 가공  
//98/09/21	m_ptOld = pEle->GetXYPoint();
//98/09/21	m_pt4Old = pEle->GetXYPoint4();
//98/09/21	m_pClOld = pEle;
}

///////////////////////////////////////////////////////////////////
// Coreless 가공
void CPostProcessor::CorelessCut()
{
#if 0
	if(m_nCutCLNo > 0)
		return;

	if(m_pGrpCur->m_pClCoreless == NULL)
		return;

	if(m_pGrpCur->GetAxis() == AXIS_2)
	{
		CCl_Ele * pCl = m_pGrpCur->m_pClCoreless;
		double ang = fabs(m_pGrpCur->GetCondition()->GetCorelessAngle());
//		m_nCutCLNo = m_pGrpCur->GetCondition()->GetCuttingNo(); // 가공 조건을 가공횟수 다음 조건으로 한다.
//		m_nCutCLNo = -1;
		m_pGrpCur->GetCondition()->SetGridTaperAngle(m_nCutCLNo,0.);
		double wdt = postdlg->m_dlgGeneral.GetCutMoveHeight() + m_pGrpCur->GetCondition()->GetHeight(m_nCutCLNo);
		double stepang = atan(m_pGrpCur->GetCondition()->GetCoreStepLength() / wdt);
		stepang *= 180. / PI;
		double incang = stepang;
/*		if(pCl)
		{
			nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? APP_FST_ABS : APP_FST_INC;
			ConvertPost(nConvert,"","",pCl->GetXYPoint(),pCl->GetMoveType(),TRUE,pCl);  // DIA Compensation off
			pCl = pCl->m_pNext;
			while(pCl)
			{
				WriteCL2NC(AXIS_2,pCl,0);  
				pCl = pCl->m_pNext;
			}
		}
*/
		if(ang > 0.)
		{
//			nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? APP_2ND_ABS : APP_2ND_INC;
			while(incang <= ang)
			{
				pCl = m_pGrpCur->GetAtCoreless(1);
				while(pCl)
				{
					pCl->SetTaperAngle(incang);
					WriteCL2NC(AXIS_2,pCl,0);  
					pCl = pCl->m_pNext;
				}

				if(incang == ang)
					break;
				incang += stepang;
				if(incang > ang)
					incang = ang;
			}
		}
//		m_pGrpCur->GetCondition()->SetGridTaperAngle(m_nCutCLNo,incang);
//		if(postdlg->m_dlgGeneral.IsPauseLast())
//				WriteFile(postdlg->GetPauseStopCode(),m_strNULL);
	}
#endif
}


void CPostProcessor::ConvertGeo2CL(int noCut)
{
	m_nCutCLNo = noCut;

	int nConvert;
	CDPoint ptExt,ptNor,ptStart;
	CString str1st,str2nd;
	BOOL bApp = TRUE;
	CString str;
//////////////////////////////////////////
//진입조건
	CCl_Ele * pEle = m_pGrpCur->GetPostprocessEle(noCut);
	if(pEle->GetCLType() == INSERT_FRONT_HOLE)
	{
		pEle = pEle->m_pNext;
		while(pEle->GetCLType() == INSERT_FRONT_HOLE)
		{
			WriteCL2NC(m_pGrpCur->GetAxis(),pEle,0);
			pEle = pEle->m_pNext;
		}
	}
	if(m_pGrpCur->GetCondition()->IsTaperCut(m_nCutCLNo))
		m_TaperAngOld = 999.;  
	else
		m_TaperAngOld = 0.;  
	m_GCodeOld = m_nDiaComOld = m_nEDMOld = m_nOffsetOld = m_dFeedOld = -1;

	m_bDiaCom = TRUE;
	if(postdlg->IsWriteOriginPoint())
	{
		if((noCut == 0) || (m_pGrpCur->IsPunchAddBridgeCut(noCut) == TRUE))
			ConvertPost(ORIGIN_POINT,_T(""),_T(""),pEle->GetXYPoint(),0,FALSE,pEle,FALSE);  // DIA Compensation
		else
		{
			if((m_pGrpCur->GetCondition()->GetGridCutModeDir(noCut) == PATH_MODE_CUTOFF) || 
							(m_pGrpCur->GetCondition()->GetGridCutModeDir(noCut) == PATH_MODE_AUTO))
				ConvertPost(ORIGIN_POINT,_T(""),_T(""),pEle->GetXYPoint(),0,FALSE,pEle,FALSE);  // DIA Compensation
			else
				ConvertPost(ORIGIN_POINT_2ND,_T(""),_T(""),pEle->GetXYPoint(),0,FALSE,pEle,FALSE);  // DIA Compensation
		}
	}
	else
	{
		if((noCut == 0) || (m_pGrpCur->IsPunchAddBridgeCut(noCut) == TRUE))
			WriteFile(m_pGrpCur->GetElec1stCode(m_nCutCLNo),str1st,TRUE);
		else
			ConvertPost(ORIGIN_POINT_2ND,_T(""),_T(""),pEle->GetXYPoint(),0,FALSE,pEle,TRUE);  // DIA Compensation
	}

	if(m_pGrpCur->GetCutType() == DRILL_CUT)
	{
		m_bDiaCom = TRUE;
		nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? CYCLE_ABS_FST : CYCLE_INC_FST;
		ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),0,FALSE,pEle,TRUE); // DIA Compensation
		m_bDiaCom = FALSE;
		m_pClOld = NULL;
		return;
	}

	m_bDiaCom = FALSE;
	if(m_pGrpCur->Is4AxisCut() && !postdlg->Get4AxisAttach().IsEmpty())
		WriteFile(postdlg->Get4AxisAttach(),m_strNULL);
	m_pClOld = pEle;
	m_GCodeOld = m_pClOld->GetMoveType();
	if(pEle->GetApproachType() == FALSE)
		pEle = pEle->m_pNext;
//	m_preTaperAng = m_pGrpCur->GetCondition()->GetTaperAngle(noCut,FALSE);
	if(pEle->GetApproachType() == TYPE_JOIN)
	{
		WriteCL2NC(m_pGrpCur->GetAxis(),pEle,0,TRUE);
		bApp = FALSE;
		pEle = pEle->m_pNext;
	}

	while(pEle)
	{
		if(pEle->GetCLType() == INSERT_TAPER_CYLINDER)
		{
			pEle = pEle->m_pNext;
			continue;
		}

		switch(pEle->GetApproachType())
		{
			case TYPE_APPROACH:
			{
				if(noCut == 0)
				{ //  1차 컷팅 일때와 cutoff autocut coreless는 일차 조건으로 한다.
						nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? APP_FST_ABS : APP_FST_INC;
						if(m_pGrpCur->GetAxis() == AXIS_4)
							nConvert += AXIS4SHIFT;
				}
				else
				{
					switch(m_pGrpCur->GetCondition()->GetGridCutModeDir(noCut))
					{
						case PATH_MODE_CORELESS:
						case PATH_MODE_CUTOFF:
						case PATH_MODE_AUTO:
						{
							nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? APP_FST_ABS : APP_FST_INC;
							if(m_pGrpCur->GetAxis() == AXIS_4)
								nConvert += AXIS4SHIFT;
						}break;
						default:
						{
							nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? APP_2ND_ABS : APP_2ND_INC;
							if(m_pGrpCur->GetAxis() == AXIS_4)
								nConvert += AXIS4SHIFT;
						}break;
					}
				}
				if(pEle->GetDiaCompensation() == CODE_DIR_COM_CANCEL)
					m_bDiaCom = FALSE; // 원점으로 이동할땐 false;
				else
					m_bDiaCom = TRUE; // 원점으로 이동할땐 false;
				ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),1,FALSE,pEle,TRUE); // DIA Compensation
			}break;
			case TYPE_RETRACT:
			{
				nConvert = (postdlg->m_dlgGeneral.IsAbsolutMode()) ? RCT_1ST_ABS : RCT_1ST_INC;
				if(m_pGrpCur->GetAxis() == AXIS_4)
					nConvert += AXIS4SHIFT;
				m_bDiaCom = FALSE; // 원점으로 이동할땐 false;
				ConvertPost(nConvert,_T(""),_T(""),pEle->GetXYPoint(),pEle->GetMoveType(),FALSE,pEle,TRUE); // DIA Compensation
////// 4축 해제 코드
				if(m_pGrpCur->Is4AxisCut() && !postdlg->Get4AxisDettach().IsEmpty())
					WriteFile(postdlg->Get4AxisDettach(),m_strNULL);
			}break;
			default:
			{
				WriteCL2NC(m_pGrpCur->GetAxis(),pEle,0);
			}break;
		}
		pEle = pEle->m_pNext;
	}
	m_bDiaCom = FALSE;
	m_pClOld = NULL;
	return;
}

void CPostProcessor::WriteDrill_PCB()
{
#if 0
	int nConvert = 0;
	CWinApp *pApp = AfxGetApp();
  CMainFrame *pFrame = (CMainFrame*)AfxGetApp()->m_pMainWnd;
	BOOL bClSplit = FALSE;

	if(!SetMachine())
		return;
	CString str; //="Drill files(*.nc)|*.nc|All Files (*.*)|*.*||";

	CString extention = postdlg->GetDrillExtentionName();

	str.Format("Drill files(*%s)|*%s|All Files (*.*)|*.*||",extention,extention);
	CString strDir = pApp->GetProfileString("DIRECTORY", "CURRENTDIR", "c:\\");
	::SetCurrentDirectory(strDir);
							
	CFileDialog dlg(FALSE, extention, NULL,OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,str,NULL );
	
	if(dlg.DoModal() ==IDOK)
		str = dlg.GetPathName();	
	else
		return;

	strDir = pFrame->m_pDoc->GetPathName(str);
	pApp->WriteProfileString("DIRECTORY", "CURRENTDIR", strDir);
	pApp->WriteProfileString("DIRECTORY", "NCFILENAME", dlg.GetFileName());
//////////// 포스트 변수를 초기화 한다.

//	SequanceInitial();
	int nn = str.GetLength() - str.ReverseFind('\\');
  pFrame->m_pDoc->SetGlobalString(1,str.Right(nn-1));
	m_file = fopen(str,"wt");	
	int nosqc = postdlg->m_dlgGeneral.m_iSqc;
	postdlg->m_dlgGeneral.m_iSqc = 0;
	ConvertPost(POST_HEAD,"","",CDPoint(0,0),0,FALSE,NULL);  // Head 
////////////////////////////////////////////////////////////
// Head 부문
  CDrawLinkGroup * pGroup = pFrame->m_pDoc->m_pDArray->m_pDrawLinkGroup;
  CString strMain,strSub,sName;
	m_noPcbTool = 1;
	int noGroup = pFrame->m_pDoc->m_pDArray->GetSize();
	int cutsize = 0;
  for(int no = 1; no < noGroup; no++)
  {
		pGroup = pFrame->m_pDoc->m_pDArray->GetPcbDrillNumber(no);
		if(pGroup)
		{
			if(pGroup->m_bIsDraw && pGroup->m_bIsSelect)
			{   // Layer Draw가 On만 한다.
				strMain.Empty();
				if(pGroup->GetPcbCircle() > 0.)
				{
					cutsize += pGroup->GetSizePcbCircle(pGroup->GetPcbCircle());
					if(postdlg->GetSubPGCallCode().GetLength() > 0)
						sName.Format("%s%s%d (%.2f NO = %d)\n",postdlg->GetSubPGCallCode(),postdlg->GetSubProgramCode(),m_noPcbTool,pGroup->GetPcbCircle(),pGroup->GetSizePcbCircle(pGroup->GetPcbCircle()));
					else
						sName.Format("%s%d %.2f NO = %d)\n",postdlg->GetToolHeadCode(),m_noPcbTool,pGroup->GetPcbCircle(),pGroup->GetSizePcbCircle(pGroup->GetPcbCircle()));
					m_noPcbTool++;
					fprintf(m_file,sName);
				}
			}
		}
  }

	sName.Format("%s%d)\n","(TOTAL NO = ",cutsize);
	fprintf(m_file,sName);
	fprintf(m_file,"\n\n");

	ConvertPost(POST_SET,"","",CDPoint(0.,0.),0,FALSE,NULL);  // SET


	WriteFile(postdlg->GetUnitAbsIncr(),m_strNULL);

  WriteFile(postdlg->GetPreSetHeadCode(),"");  //메인과 서브를 분리한다.
  WriteFile(postdlg->GetMainSubSplitCode(),"");  //메인과 서브를 분리한다.
 ///////////////  Sub Programe을 만든다.
  pGroup = pFrame->m_pDoc->m_pDArray->m_pDrawLinkGroup;
  CDraw * pDraw;
  m_noPcbTool = 1;
	postdlg->m_dlgGeneral.m_iSqc = nosqc;
//  SequanceInitial();
	for(no = 1; no < noGroup; no++)
  {
		if(nosqc == 3)
			postdlg->m_dlgGeneral.m_iSqc = 1;
		pGroup = pFrame->m_pDoc->m_pDArray->GetPcbDrillNumber(no);
		if(pGroup)
		{
//			SequanceInitial();
			if(pGroup->m_bIsDraw && pGroup->m_bIsSelect)
			{  // Layer Draw가 On만 한다.
				strMain.Empty();
				if(pGroup->GetPcbCircle() > 0.)
				{
					WriteFile(postdlg->GetEOTCode(),"");
					if(postdlg->GetSubProgramCode().GetLength() > 0)
					{
						sName.Format("%s%d(%.2f)\n",postdlg->GetProgramCode(),m_noPcbTool,pGroup->GetPcbCircle());
						fprintf(m_file,sName);
					}
//					SequanceInitial();
					pDraw = pGroup->m_pEle;
					if(pDraw)
					{
						while(pDraw && (pDraw->m_type != MY_CIRCLE))
							pDraw = pDraw->m_pNext;

						if(!pDraw)
							break;

						sName.Format("%s%d %.2f = %d%s\n",postdlg->GetToolHeadCode(),m_noPcbTool,pGroup->GetPcbCircle(),pGroup->GetSizePcbCircle(pGroup->GetPcbCircle()),postdlg->GetToolTailCode());
						fprintf(m_file,sName);

//						postdlg->m_dlgGeneral.m_iQsc = 0;
						nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? 28 : 29;
						ConvertPost(nConvert,"","",pDraw->m_ptOrigin,0,FALSE,NULL);// 사이클 코드를 출력한다.
//						postdlg->m_dlgGeneral.m_iQsc = nosqc;

						pDraw = pDraw->m_pNext;
						nConvert = (postdlg->m_dlgGeneral.m_iAbs == 0) ? 26 : 27;
						while(pDraw)
						{
							if((pDraw->m_type == MY_CIRCLE) && (pDraw->GetRadius() == pGroup->GetPcbCircle()/2))
								ConvertPost(nConvert,"","",pDraw->m_ptOrigin,0,postdlg->m_dlgGeneral.m_bModal,NULL);// 사이클 코드를 출력한다.
							pDraw = pDraw->m_pNext;
						}
					}
					postdlg->m_dlgGeneral.m_iSqc = 0;
					sName.Format("%s",postdlg->GetSubPGReturnCode());
					WriteFile(sName,"");
					m_noPcbTool++;
					postdlg->m_dlgGeneral.m_iSqc = nosqc;
					if(nosqc == 3)
					{
						postdlg->m_dlgGeneral.m_iSqc = 1;
//						m_numberSqc = m_noSqc;
					}
				}
			}
		}
  }
	postdlg->m_dlgGeneral.m_iSqc = 0;
	ConvertPost(1,"","",CDPoint(0,0),0,FALSE,NULL);		// Tail
  // m_strcmt[21][0][0]
 fclose(m_file);
#endif
 }

