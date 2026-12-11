// IniWireSetDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "MyCAM2.h"
#include "IniWireSetDlg.h"
#include "afxdialogex.h"

#include "wiresetinfo_old.h"

#include "..\Interface\VC\globalArr.h"
#include "..\mydraw\wiresetinfor.h"
#include "..\mydraw\global_draw.h"
#include "LangApply.h"

// CIniWireSetDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CIniWireSetDlg, CDialogEx)

CIniWireSetDlg::CIniWireSetDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CIniWireSetDlg::IDD, pParent)
{

	m_angCircleApp = 0.0;
	m_lngChain = 0.0;
	m_lngAppPull = 0.0;
	m_angAcuteMax = 0.0;
	m_angAcuteMin = 0.0;
	m_angObtuseMax = 0.0;
	m_angObtuseMin = 0.0;
	m_angObtuseMin = 0.0;
	m_radCornerRound = 0.0;
	m_rateAppHole = 0.0;
	m_rateAcuteHole = 0.0;
	m_rateObtuseHole = 0.0;
	m_bArrow = TRUE;
	//  m_sNameDefailt = _T("");
	m_szDefaultName = _T("");
	m_dLngJoin = 0.0;
	m_dHtPdt = 0.0;
	m_dHtTaper = 0.0;
	m_dTaperMin = 0.0;
	m_dAng_JoinApp = 0.0;
	m_dRadCornerLng = 0.005;
	m_angUnderCut = 0.0;
}

CIniWireSetDlg::~CIniWireSetDlg()
{
}

void CIniWireSetDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_INI_ANGLE_WIREAPP, m_angCircleApp);
	DDX_Text(pDX, IDC_INI_LNG_CHAIN, m_lngChain);
	DDX_Text(pDX, IDC_INI_ACUTE_MAX, m_angAcuteMax);
	DDX_Text(pDX, IDC_INI_ACUTE_MIN, m_angAcuteMin);
	DDX_Text(pDX, IDC_INI_OBTUSE_MAX, m_angObtuseMax);
	DDX_Text(pDX, IDC_INI_OBTUSE_MIN, m_angObtuseMin);
	DDX_Text(pDX, IDC_INI_RAD_CORNER, m_radCornerRound);
	DDX_Text(pDX, IDC_INI_RATE_APP_PULL, m_rateAppHole);
	DDX_Text(pDX, IDC_INI_RATE_ACUTE, m_rateAcuteHole);
	DDX_Text(pDX, IDC_INI_RATE_OBTUSE, m_rateObtuseHole);
	//  DDX_Control(pDX, IDC_INT_WIRE_ARROW, m_ctrArrow);
	DDX_Check(pDX, IDC_INT_WIRE_ARROW, m_bArrow);
	DDX_Check(pDX, IDC_INT_WIRE_DEFAULT_LOAD, m_bDefaultLoad);
	DDX_Text(pDX, IDC_INI_DEFAULT_FNAME, m_szDefaultName);
	DDX_Text(pDX, IDC_INI_LNG_ABS, m_dLngJoin);
	DDX_Check(pDX, IDC_INT_DRAW_TAPER, m_bDrawTaper);
	DDX_Text(pDX, IDC_INI_HT_PDT, m_dHtPdt);
	DDX_Text(pDX, IDC_INI_HT_TAPER, m_dHtTaper);
	DDX_Check(pDX, IDC_AUTO_CHG_ADD, m_bAutoChgMach);
	DDX_Check(pDX, IDC_AUTO_CHG_ADD2, m_bAutoChgThread);
	DDX_Text(pDX, IDC_INI_HT_MIN, m_dTaperMin);
	DDX_Check(pDX, IDC_AUTO_CHG_ORG, m_bOrigin);
	DDX_Check(pDX, IDC_POSTANDINFOR, m_bShowInfor);
	DDX_Check(pDX, IDC_LAND_GLOBAL_VAL, m_bLandGlobal);
	DDX_Text(pDX, IDC_ANG_JOIN_APP, m_dAng_JoinApp);
	DDX_Text(pDX, IDC_CL_NUM_HT, m_dNumHt);

	DDX_Check(pDX, IDC_USED_ANGLE_VAL, m_bUseAngleVal);
	DDX_Check(pDX, IDC_TAPER_CYLINDER_4AXIS, m_bCylinder4Axis);
	DDX_Check(pDX, IDC_CIRCLE_ONEBLOCK, m_bCircleOneBlock);
	DDX_Check(pDX, IDC_DRAW_OFFSET_CL, m_bDrawOffsetCl);
	DDX_Check(pDX, IDC_WIRE_OPEN_COM_AUTO, m_bOpenComAuto);

	DDX_Text(pDX, IDC_INI_RAD_CORNER_LNG, m_dRadCornerLng);
	DDX_Check(pDX, IDC_IS_DRAW_TXT, m_bIsDrawTxt);
	DDX_Check(pDX, IDC_MOVE_BOTH, m_bMoveOriginOnly);
	DDX_Text(pDX, IDC_INI_ANG_UNDERCUT, m_angUnderCut);
}


BEGIN_MESSAGE_MAP(CIniWireSetDlg, CDialogEx)
//	ON_BN_CLICKED(IDC_INT_WIRE_ARROW, &CIniWireSetDlg::OnClickedIntWireArrow)
//	ON_BN_CLICKED(IDC_LOAD_WIRE_OLD, &CIniWireSetDlg::OnClickedLoadWireOld)
END_MESSAGE_MAP()


// CIniWireSetDlg 메시지 처리기입니다.

void CIniWireSetDlg::UpDate(double * pdoubleArr ,TCHAR ** pArr ,BOOL bSave)
{
	if(bSave)
	{
		UpdateData(bSave);
		pdoubleArr[ANGLE_CIRCLE] = m_angCircleApp;
		pdoubleArr[LNG_APP_WIRE_CHAIN] = m_lngChain;
		pdoubleArr[ANG_ACUTE_MAX] = m_angAcuteMax;
		pdoubleArr[ANG_ACUTE_MIN] = m_angAcuteMin;
		pdoubleArr[ANG_OBTUSE_MAX] = m_angObtuseMax;
		pdoubleArr[ANG_OBTUSE_MIN] = m_angObtuseMin;
	  pdoubleArr[RAD_CORNER_ROUND] = m_radCornerRound; 
		pdoubleArr[LNG_APP_WIRE_JOIN] = m_dLngJoin;

		pdoubleArr[RATE_APP_WIRE_APP_HOLE] = m_rateAppHole;
		pdoubleArr[RATE_APP_WIRE_ACUTE_HOLE] = m_rateAcuteHole;
		pdoubleArr[RATE_APP_WIRE_OBTUSE_HOLE] = m_rateObtuseHole;
		pdoubleArr[LNG_SELECT_ELE] = m_dAng_JoinApp;

		pdoubleArr[LNG_HT_TAPER_Z5] = m_dHtPdt;
		pdoubleArr[LNG_HT_TAPER_Z1] = m_dHtTaper;
		pdoubleArr[LNG_ANG_TP_MIN] = m_dTaperMin;
		pdoubleArr[LNG_CL_NUM] = m_dNumHt;
		pdoubleArr[LNG_CL_CORNER_FILLET] = m_dRadCornerLng;
		pdoubleArr[ANG_WIRE_UNDERCUT] = m_angUnderCut;
		
		/*
		bBit;
		0   m_bArrow;
		1   m_bDefaultLoad; 
		2   m_bDrawTaper
*/
		UINT bBit;
		bBit = 0;
		bBit |= m_bArrow;
		bBit |= m_bDefaultLoad << G_DRAW_ARROW;
		bBit |= m_bDrawTaper << G_DRAW_TAPER;
		bBit |= m_bAutoChgMach << G_CHG_MACH;
		bBit |= m_bAutoChgThread << G_CHG_THREAD;
		bBit |= m_bOrigin << G_CHANGE_AUTO_ORIGIN;
		bBit |= m_bShowInfor << G_SHOW_INFOR;
		bBit |= m_bLandGlobal << G_LAND_GLOABL;
		bBit |= m_bUseAngleVal << G_USED_ANG_VAL;
		bBit |= m_bCylinder4Axis << G_CYLINDER_4AXIS;
		bBit |= m_bCircleOneBlock << G_CIRCLE_ONEBLOCK;
		bBit |= m_bDrawOffsetCl << G_DRAW_CL_OFFSET;
		bBit |= m_bOpenComAuto << G_OPEN_COM_AUTO;
		bBit |= m_bIsDrawTxt << G_DRAW_EXT;
		bBit |= m_bMoveOriginOnly << G_MOVE_ORIGIN;

		pdoubleArr[CHECK_ARROW] = (double)bBit;

//		g_SetWire_Ini_DrawText(m_bIsDrawTxt);

		_tcscpy_s(pArr[NO_INW_FILENAME], m_szDefaultName.GetLength()+1,m_szDefaultName);

	}
	else
	{ // load
		UINT bBit;
		bBit = (UINT)pdoubleArr[CHECK_ARROW];
		m_bArrow = bBit & 1;
		m_bDefaultLoad =  bBit & 2;
		m_bDefaultLoad >>= G_DRAW_ARROW;
		m_bDrawTaper = bBit & 4;
		m_bDrawTaper >>= G_DRAW_TAPER;
		m_bAutoChgMach = bBit & 8;
		m_bAutoChgMach >>= G_CHG_MACH;
		m_bAutoChgThread = bBit & 0x10;
		m_bAutoChgThread >>= G_CHG_THREAD;
		m_bOrigin = bBit & 0x2000;
		m_bOrigin >>=G_CHANGE_AUTO_ORIGIN;
		m_bShowInfor = bBit & 0x8000;
		m_bShowInfor >>=G_SHOW_INFOR;
		m_bLandGlobal = bBit & 0x10000;
		m_bLandGlobal >>=G_LAND_GLOABL;
		m_bUseAngleVal = bBit & 0x20000;
		m_bUseAngleVal >>= G_USED_ANG_VAL;
		m_bCylinder4Axis = bBit & 0x40000;
		m_bCylinder4Axis >>= G_CYLINDER_4AXIS;
		m_bCircleOneBlock = bBit & 0x80000;
		m_bCircleOneBlock >>= G_CIRCLE_ONEBLOCK;
		m_bDrawOffsetCl = bBit & INI_WIRE_DRAW_OFFSET;
		m_bDrawOffsetCl >>= G_DRAW_CL_OFFSET;
		m_bOpenComAuto = bBit & INI_WIRE_OPENCOM_AUTO;
		m_bOpenComAuto >>= G_OPEN_COM_AUTO;
		m_bIsDrawTxt = bBit & 0x800000;;//g_isWire_Ini_DrawText();
		m_bIsDrawTxt >>= G_DRAW_EXT;
		m_bMoveOriginOnly = bBit & 0x2000000;//g_isMoveUCSOnly
		m_bMoveOriginOnly >>= G_MOVE_ORIGIN;


		m_szDefaultName = pArr[NO_INW_FILENAME];
		if(m_szDefaultName.IsEmpty() == TRUE)
			m_szDefaultName = _T("mycam2");
		m_angCircleApp = pdoubleArr[ANGLE_CIRCLE];
		m_lngChain = pdoubleArr[LNG_APP_WIRE_CHAIN];
		m_angAcuteMax = pdoubleArr[ANG_ACUTE_MAX];
		m_angAcuteMin = pdoubleArr[ANG_ACUTE_MIN];
		m_angObtuseMax = pdoubleArr[ANG_OBTUSE_MAX];
		m_angObtuseMin = pdoubleArr[ANG_OBTUSE_MIN];
		m_radCornerRound  = pdoubleArr[RAD_CORNER_ROUND];
		m_dLngJoin = pdoubleArr[LNG_APP_WIRE_JOIN];
		m_dHtPdt = pdoubleArr[LNG_HT_TAPER_Z5];
		m_dHtTaper = pdoubleArr[LNG_HT_TAPER_Z1];
		m_dTaperMin = pdoubleArr[LNG_ANG_TP_MIN];
		m_rateAppHole  = pdoubleArr[RATE_APP_WIRE_APP_HOLE];
		m_rateAcuteHole  = pdoubleArr[RATE_APP_WIRE_ACUTE_HOLE];
		m_rateObtuseHole  = pdoubleArr[RATE_APP_WIRE_OBTUSE_HOLE];
		m_dAng_JoinApp = pdoubleArr[LNG_SELECT_ELE];
		m_dNumHt = pdoubleArr[LNG_CL_NUM];
		m_dRadCornerLng = pdoubleArr[LNG_CL_CORNER_FILLET];
		m_angUnderCut = pdoubleArr[ANG_WIRE_UNDERCUT];
		UpdateData(FALSE);
	}
}

void CIniWireSetDlg::OnEnChangeIniObtuseMax2()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}



BOOL CIniWireSetDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if( pMsg->message == WM_KEYDOWN )
	{
		if(pMsg->wParam == VK_RETURN)
		{
			::TranslateMessage(pMsg);
			::DispatchMessage(pMsg);
			return TRUE;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}

CString CIniWireSetDlg::GetFolderPath(CString path)
{
	if(path.Right(1) == _T('\\'))
	{
		return path;
	}
	else
	{
		CString strFolderPath;
		strFolderPath = path.Left(path.ReverseFind(_T('\\'))+1);
		return strFolderPath;
	}
}

int CIniWireSetDlg::GetMachineID(double dno)
{
	int no;
	no = (int)dno;
	no >>= 8;
	return no;
}


BOOL CIniWireSetDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	ApplyDialogLabels(this);
	return TRUE;
}
void CIniWireSetDlg::SaveWireInfor(CString filename,int *pIndi)
{
	int nVer,noCut,nMat,nThk,cnt;
	CWireSetInfo_Old m_Infor;
	m_Infor.FileLoad(filename,FALSE,nVer);
	noCut = m_Infor.GetCuttingNo();
	cnt = pIndi[(int)m_Infor.SetHeader[6]];
	nMat = cnt / MAX_ROW_GRID;
	nThk = cnt % MAX_ROW_GRID;
	cnt++;
	pIndi[(int)m_Infor.SetHeader[6]] = cnt;
	m_pWireInfor->SetCuttingNo((int)m_Infor.SetHeader[6]);
	m_pWireInfor->SetMachineNo(0);
	m_pWireInfor->SetMatrialNo(nMat);
	m_pWireInfor->SetThickNo(nThk);
//	noCut = m_pWireInfor->GetCuttingNo();
	m_pWireInfor->SetPathType(m_Infor.GetPathType());
	m_pWireInfor->SetTurnType(m_Infor.GetTurnType());
	m_pWireInfor->SetCoreTotalLength(m_Infor.GetCoreTotalLength());
	m_pWireInfor->SetCoreTolerance(m_Infor.GetCoreTolerance());
	m_pWireInfor->SetCoreStepLength(m_Infor.GetCoreStepLength());
	m_pWireInfor->SetCorelessCut(m_Infor.IsCorelessCut());
	m_pWireInfor->SetPauseLength(m_Infor.GetPauseLength());
	m_pWireInfor->SetPause((m_Infor.GetPauseLength() > 0) ? TRUE : FALSE);
	m_pWireInfor->SetAppEdgeType(m_Infor.GetAppEdgeType());
	m_pWireInfor->SetSequenceMode(m_Infor.GetFinishandNextGroup());
	m_pWireInfor->SetReturnHome((int)m_Infor.IsReturnHome());
	m_pWireInfor->SetCodeBefor_Rct(0,(m_Infor.IsRetractStop() == TRUE) ? 0 : 2);
	m_pWireInfor->SetTaperHt(0);
	m_pWireInfor->SetTaperEndHt(0);
	m_pWireInfor->SetEDMHt(0);
	m_pWireInfor->SetHtProduct(0);
	m_pWireInfor->SetLengthBridge(0);

	int noOldMach = m_Infor.GetMachineID();
	for(int i=0;i < noCut; i++)
	{
		for(int noGrid = 0; noGrid < OLD_MAX_ROW_GRID; noGrid++)
		{
			m_pWireInfor->SetGridData(i,noGrid,0,m_Infor.GridHeader[noOldMach][i][noGrid]);
		}
		for(int noGrid = 0; noGrid < OLD_MAX_ROW_GRID_2; noGrid++)
		{
			m_pWireInfor->SetGridData_2(i,noGrid,m_Infor.GridHeader_2[noOldMach][i][noGrid]);
		}
	}

	m_pWireInfor->SetOutcornerUnused(m_Infor.IsOutcornerUnused());
	m_pWireInfor->SetIncornerUnused(m_Infor.IsIncornerUnused());
	m_pWireInfor->SetStriperUnused(m_Infor.IsStriperUnused());
	m_pWireInfor->SetCuttingAble(m_Infor.GetCuttingAble());
	m_pWireInfor->SetUnderCutRecover(m_Infor.IsUnderCutRecover());
	m_pWireInfor->SetApp2nd(m_Infor.IsApp2nd());
	m_pWireInfor->SetElec2ndCondition(m_Infor.GetElec2ndCondition());
	m_pWireInfor->SetLength2ndCondition(m_Infor.GetElec2ndLength());
	m_pWireInfor->SetElec3rdCondition(m_Infor.GetElec3rdCondition());
	m_pWireInfor->SetLength3rdCondition(m_Infor.GetElec3rdLength());
	m_pWireInfor->SetPunchApplyOffset(FALSE);
	m_pWireInfor->SetLengthPunchOffsetDist(0);
	m_pWireInfor->SetLengthPunchJoinDist(0);
	if(m_Infor.IsCutoffApp() == TRUE)
		m_pWireInfor->SetCutoffApp(2);
	else
		m_pWireInfor->SetCutoffApp(0);

	int nocol = g_RGB2ColorNo(m_Infor.GetColor());
	m_pWireInfor->SetColor(nocol);
	filename = filename.Right( filename.GetLength()-filename.ReverseFind( _T('\\') )-1 );
	// 경로를 제외한 파일명       
	filename = filename.Left( filename.GetLength() - 4 );
              // 확장자 제거 ( ex - .jpg )

	_tcscpy_s(m_pWireInfor->m_pCutName[(int)m_Infor.SetHeader[6]-1][cnt-1], filename.GetLength()+1, filename);
	m_pWireInfor->SetComment(m_Infor.GetComment());

}

#if 0
void CIniWireSetDlg::OnClickedLoadWireOld()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString filePath,filename,strFileList;
	TCHAR exeFolder[1024];
	GetModuleFileName(NULL,exeFolder,MAX_PATH);
	filePath.Format(_T("%s"),exeFolder);
	filePath = filePath.Left(filePath.ReverseFind('\\'));
	filePath = filePath + _T("\\post\\*.inw");
	CFileDialog dlg(TRUE,_T("*.inw"),filePath,OFN_READONLY | OFN_EXPLORER |OFN_ENABLESIZING|OFN_ALLOWMULTISELECT,_T("*.inw"), NULL);
  const int c_cMaxFiles = 5000 /*선택할 파일 숫자*/ ;     
                            // 메모리 부족현상으로 확장 안해주면 몇개 못씀
    const int c_cbBuffSize = (c_cMaxFiles * (MAX_PATH + 1)) + 1;
    dlg.GetOFN().lpstrFile = strFileList.GetBuffer(c_cbBuffSize);
    dlg.GetOFN().nMaxFile = c_cbBuffSize;

	CString ext;
	if (dlg.DoModal() == IDOK)
	{
	// 	filename.Format(_T("%s%s.log"), CurTime.Format(_T("\\%Y%m%d")),_T("-MyCAM2"));
		int CountIndi[10]={0};
		int cnt;
//			memset(CountIndi,0,sizeof(int)*10);
      for(POSITION pos=dlg.GetStartPosition(); pos != NULL;)
      {
              // 전체삭제는 ResetContent
				filePath = dlg.GetNextPathName(pos);
				cnt = filePath.ReverseFind( _T('.'));
				ext = filePath.Right(filePath.GetLength() - cnt -1);
				ext.MakeLower();
TRACE(_T("FileName = %s\n"),filePath);
				if(ext == _T("inw"))
					 SaveWireInfor(filePath,CountIndi);

      }
 
/*

		CFileFind finder;
		BOOL bRes;
		filename = dlg.GetFileName();
		bRes = finder.FindFile(filePath);
		while(bRes)
		{
			bRes = finder.FindNextFile();
			if(!finder.IsDirectory())
			{
				bool bDelete = false;
				filename = finder.GetFileName();
				filePath = GetFolderPath(filePath) + filename;
				CString strLogData;
				strLogData = filename.Left(8);
			}
		}
*/
	}
}
#endif