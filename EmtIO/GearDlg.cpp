// GearDlg.cpp : implementation file.
//

#include "stdafx.h"
#include "../mydraw/polyline.h"
#include "../mydraw/line.h"
#include "../mydraw/arc.h"

#include "GearDlg.h"

#include "afxdialogex.h"
#include "LangApply.h"

#include "global.h"
#define DIG_MODI 3
// CGearDlg dialog.

IMPLEMENT_DYNAMIC(CGearDlg, CDialogEx)

CGearDlg::CGearDlg(CPolyLine &pLine,int col,int lay,CWnd* pParent /*=NULL*/)
	: CDialogEx(CGearDlg::IDD, pParent),m_pLine(pLine),m_col(col),m_lay(lay)
{
	m_dSm = 0.0;
	m_dZm = 0;
	m_dAdd = 0.0;
	m_dck = 0.25;
	m_dDen = 0.0;
	m_iExtGear = 0;
	m_dModi = 0.0;
	m_dModule = 0.0;
	m_dOverPinDia = 0.0;
	m_dOverPinDist = 0.0;
	m_dPCD = 0.0;
	m_dAngle = 20.0;
	m_dFr = 0.3;
	m_nToothNo = 0;
	m_nIncStep = 10;
	m_iFactorType = 0;
	m_dg = 0.0;
}

CGearDlg::~CGearDlg()
{
}

void CGearDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_BASETOOTH_LENGTH, m_dSm);
	DDX_Text(pDX, IDC_BASETOOTH_NO, m_dZm);
	DDX_Text(pDX, IDC_GEAR_ADDENDUM, m_dAdd);
	DDX_Text(pDX, IDC_GEAR_CLEARANCE, m_dck);
	DDX_Text(pDX, IDC_GEAR_DEDENDUM, m_dDen);
	DDX_Radio(pDX, IDC_GEARTYPE, m_iExtGear);
	DDX_Text(pDX, IDC_MODI_FACTOR, m_dModi);
	DDX_Text(pDX, IDC_MODULE, m_dModule);
	DDX_Text(pDX, IDC_OVERPIN_DIA, m_dOverPinDia);
	DDX_Text(pDX, IDC_OVERPIN_DIST, m_dOverPinDist);
	DDX_Text(pDX, IDC_PCDDIA, m_dPCD);
	DDX_Text(pDX, IDC_PRESSUREANGLE, m_dAngle);
	DDX_Text(pDX, IDC_ROOT_RADIUS, m_dFr);
	DDX_Text(pDX, IDC_TOOTH_NO, m_nToothNo);
	DDX_Text(pDX, IDC_GEARENT_NO, m_nIncStep);
	DDV_MinMaxInt(pDX, m_nIncStep, 3, 100);
	DDX_Radio(pDX, IDC_GEAR_DIR, m_iFactorType);
	DDX_Text(pDX, IDC_BASEDIA, m_dg);
}


BEGIN_MESSAGE_MAP(CGearDlg, CDialogEx)
	ON_EN_KILLFOCUS(IDC_TOOTH_NO, OnKillfocusToothNo)
	ON_BN_CLICKED(IDC_GEAR_BASE, OnGearBase)
	ON_BN_CLICKED(IDC_GEAR_OVER, OnGearOver)
	ON_BN_CLICKED(IDC_GEAR_DIR, OnGearDir)
	ON_BN_CLICKED(IDC_GEAR_CALCU, OnGearCalcu)
END_MESSAGE_MAP()


// CGearDlg message handlers.


BOOL CGearDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here.
	GetDlgItem(IDC_BASETOOTH_NO)->EnableWindow(FALSE);
	GetDlgItem(IDC_BASETOOTH_LENGTH)->EnableWindow(FALSE);

	GetDlgItem(IDC_OVERPIN_DIA)->EnableWindow(FALSE);
	GetDlgItem(IDC_OVERPIN_DIST)->EnableWindow(FALSE);
//	GetDlgItem(IDC_GEARTYPE_INT)->EnableWindow(FALSE);

	ApplyDialogLabels(this);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE.
}
void CGearDlg::OnKillfocusToothNo() 
{
	// TODO: Add your control notification handler code here
	OnFirstCalculator();
	m_dFr = m_dModule * 0.3;
	UpdateData(FALSE);
}

void CGearDlg::OnFirstCalculator() 
{
	UpdateData();
	m_dHelix = m_dHelix_d = 0.;
	m_dalpha = m_dAngle * PI / 180.;
	m_dAlpha_s = atan(tan(m_dalpha)/cos(m_dHelix));
	m_dHelix_g = atan(tan(m_dHelix)/cos(m_dAlpha_s));
	m_dPCD = (m_dModule * m_nToothNo) / cos(m_dHelix);
	m_dg = (m_dModule * m_nToothNo) * cos(m_dalpha) / cos(m_dHelix_g);
	m_dg = ROUNDING(m_dg,3);
	m_rg = m_dg / 2.;
	UpdateData(FALSE);
}

void CGearDlg::root_cir()    //  root circle radius
{
	UpdateData(TRUE);

	switch(m_iExtGear)       
	{
		case 0 :
		{
			m_dAdd = ((m_dPCD / 2.) + ((m_dModi + 1.) * m_dModule)) * 2;
		  m_dDen = m_dModule * ( m_nToothNo/cos(m_dHelix) + 2.0 * m_dModi_Factor - 2.0 - 2.0* m_dck );
		}break;
		case 1 :
		{
			m_dAdd = ((m_dPCD / 2.) - ((m_dModi + 1) * m_dModule)) * 2;
		  m_dDen = m_dModule * ( m_nToothNo/cos(m_dHelix) + 2.0 * m_dModi_Factor + 2.0 + 2.0 * m_dck );
		}break;
	}
//	m_drk = m_dAdd / 2.;  //base circle radius
	m_drr = m_dDen/2.;
	UpdateData(FALSE);
	return;
}

void CGearDlg::OnGearBase() 
{
	// TODO: Add your control notification handler code here
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_BASETOOTH_NO);
	pWnd->EnableWindow(TRUE);
	pWnd = GetDlgItem(IDC_BASETOOTH_LENGTH);
	pWnd->EnableWindow(TRUE);

	pWnd = GetDlgItem(IDC_OVERPIN_DIA);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_OVERPIN_DIST);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_MODI_FACTOR);
	pWnd->EnableWindow(FALSE);
}

void CGearDlg::OnGearOver() 
{
	// TODO: Add your control notification handler code here
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_OVERPIN_DIA);
	pWnd->EnableWindow(TRUE);
	pWnd = GetDlgItem(IDC_OVERPIN_DIST);
	pWnd->EnableWindow(TRUE);

	pWnd = GetDlgItem(IDC_BASETOOTH_NO);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_BASETOOTH_LENGTH);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_MODI_FACTOR);
	pWnd->EnableWindow(FALSE);
}

void CGearDlg::OnGearDir() 
{
	// TODO: Add your control notification handler code here
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_MODI_FACTOR);
	pWnd->EnableWindow(TRUE);

	pWnd = GetDlgItem(IDC_OVERPIN_DIA);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_OVERPIN_DIST);
	pWnd->EnableWindow(FALSE);

	pWnd = GetDlgItem(IDC_BASETOOTH_NO);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_BASETOOTH_LENGTH);
	pWnd->EnableWindow(FALSE);

	pWnd = GetDlgItem(IDC_GEAR_ADDENDUM);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDC_GEAR_DEDENDUM);
	pWnd->EnableWindow(FALSE);
	pWnd = GetDlgItem(IDOK);
	pWnd->EnableWindow(FALSE);
}

double CGearDlg::inv(double x)
{
	return(tan(x) -x );
}  // Involute Function
double CGearDlg::invr(double x)
{
	double co,ta;
	co = acos(1./x);
	ta = inv(co);
	return ta;
}  // Polar Involute Function

void CGearDlg::Input_Modi_Factor()
{
	if(m_iFactorType == 1)
		Base_Tangent();
	else if(m_iFactorType == 2)
		Over_pin();
	m_dModi_Factor = m_dModi;
	return;
}

//  root circle radius
void CGearDlg::Base_Tangent() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	int zm;
	double sm,sm_modi;
	zm = (int)(m_nToothNo * m_dAngle / 180. + tan(m_dAlpha_s) * pow(tan(m_dHelix_g),2) / PI + 0.5);
	sm = (m_nToothNo * inv(m_dAlpha_s) + PI * (zm-0.5)) * m_dModule * cos(m_dalpha);
	sm_modi = (m_dZm - zm) * PI * m_dModule * cos(m_dalpha);
	m_dModi = (m_dSm - sm - sm_modi) / (2. * m_dModule * sin(m_dalpha));
	m_dModi_Factor = m_dModi;  //모듈
	m_dModi = ROUNDING(m_dModi,DIG_MODI);
	UpdateData(FALSE);
	root_cir();  // root circle radius
	return;
}


void CGearDlg::Over_pin() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	double phi;
	switch(m_iExtGear)       
	{
		case 0: //profile shift factor
		{
			if((m_nToothNo % 2) == 0)
				phi = acos(m_dg/(m_dOverPinDist - m_dOverPinDia));
			else
				phi = acos(m_dg*cos(0.5 * PI / m_nToothNo) / (m_dOverPinDist - m_dOverPinDia));
			m_dModi = (inv(phi) - inv(m_dAlpha_s) + PI / (2 * m_nToothNo) - m_dOverPinDia / (m_nToothNo*m_dModule*cos(m_dalpha))) * 
				m_nToothNo /(2*tan(m_dalpha));
		}break;
		case 1:  // profile shift factor
		{
			if((m_nToothNo%2) == 0) 
				phi = acos(m_dg/(m_dOverPinDist + m_dOverPinDia));
			else
				phi = acos(m_dg*cos(0.5 * PI / m_nToothNo) / (m_dOverPinDist + m_dOverPinDia));
			m_dModi = (inv(phi) - inv(m_dAlpha_s) - PI / (2 * m_nToothNo) + m_dOverPinDia / (m_nToothNo*m_dModule*cos(m_dalpha))) * m_nToothNo /(2*tan(m_dalpha));
		}break;
	}
	m_dModi = ROUNDING(m_dModi,DIG_MODI);
	m_dModi_Factor = m_dModi;  //profile shift factor
	UpdateData(FALSE);
	root_cir();  // root circle radius
	return;
}


void CGearDlg::OnGearCalcu() 
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
  CWnd* pWnd;
	pWnd = GetDlgItem(IDC_GEAR_ADDENDUM);
	pWnd->EnableWindow(TRUE);
	pWnd = GetDlgItem(IDC_GEAR_DEDENDUM);
	pWnd->EnableWindow(TRUE);
	pWnd = GetDlgItem(IDOK);
	pWnd->EnableWindow(TRUE);

	OnFirstCalculator();
	Input_Modi_Factor();
	root_cir();
	UpdateData(FALSE);
	return;	
}
void CGearDlg::tooth_angle()   // tooth angle calculation
{
	switch(m_iExtGear)
	{
		case 0:
		{
			m_dChi = ((PI -  4.0*m_dModi_Factor*tan(m_dAlpha_s) ) / m_nToothNo) - 2.0*inv(m_dAlpha_s);
			double aa = 4.0*m_dModi_Factor*tan(m_dAlpha_s);
			double bb = inv(m_dAlpha_s);
			double phink = acos(m_rg/m_drk);
			m_dsigma = PI/m_nToothNo - m_dChi/2.0 - invr(m_drk/m_rg);   // half tooth space angle 1/2
			m_dtooth_half = m_dsigma + invr(m_drk/m_rg);                // half of tooth thickness: tooth space/2 + involute )
		}break;
		case 1:
			{
				m_dthetag = ( PI + 4.0*m_dModi_Factor*tan(m_dAlpha_s) ) / m_nToothNo + 2.0*inv(m_dAlpha_s);
										// tooth space angle at pitch point
			  m_dsigma = m_dthetag/2. - invr(m_drr/m_rg);			// root circle tooth space half angle 1/2
			  m_dS_thetag = ( 2.*PI/m_nToothNo - m_dthetag )/2.;
	        								// pitch circle arc tooth space, half 1/2
			}break;
	}
}


void CGearDlg::AddMirror()
{
		m_pLine.Reverse();
		CDraw * pFirst,* pTail,* pNew;
		pFirst = m_pLine.GetHead();
		pTail = m_pLine.GetTail();
		pTail = pTail->m_pPre;
		while(pFirst != pTail)
		{
			pNew = pTail->CreateEle();
			pNew->Mirror(CDPoint(0,0),CDPoint(0,10));
			pNew->SwapData();
			m_pLine.AddVertex(pNew);
			pTail = pTail->m_pPre;
		}
}

void CGearDlg::AddRotate()
{
	CDraw * pPoly,* pOrg;
	pOrg = m_pLine.CreateEle();
	double incang = (PI + PI ) / m_nToothNo;
	double ang;
	for(int i = 1; i < m_nToothNo; i++)
	{
		ang = incang * i;
		pPoly = pOrg->CreateEle();
		pPoly->Rotate(CDPoint(0,0),ang);
		m_pLine.AddVertex(pPoly);
//		delete pPoly;
		pPoly = NULL;
	}
	m_pLine.SetCountinue(TRUE);
	delete pOrg;
}

CDPoint CGearDlg::involute_line(double inv_end_radius, double tip_radius, double base_circle_radius,
				   double half_tooth_tip_angle,int inc_step, double startx, double starty)
{
	int i;
	double delta_r,rp,theta_p,rad;
	
	delta_r = ( tip_radius-inv_end_radius)/inc_step;			
	CArc * pArc;
	CDPoint ptCen;
	CDPoint pt1,pt2,pt3;
	pt1.x = startx;
	pt1.y = starty;

	rp = tip_radius - delta_r * 1;
	theta_p = half_tooth_tip_angle + invr(tip_radius/base_circle_radius) - invr(rp/base_circle_radius);
	pt2.x = Center_X + rp * sin(theta_p);
	pt2.y = Center_Y + rp * cos(theta_p);

	rp = tip_radius - delta_r * 2;
	theta_p = half_tooth_tip_angle + invr(tip_radius/base_circle_radius) - invr(rp/base_circle_radius);
	pt3.x = Center_X + rp * sin(theta_p);
	pt3.y = Center_Y + rp * cos(theta_p);
	g_GetCen_3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptCen.x,ptCen.y,rad);

	for(i=1; i<=inc_step ;i++)
	{	
		rp = tip_radius - delta_r * i;
	  theta_p = half_tooth_tip_angle + invr(tip_radius/base_circle_radius) - invr(rp/base_circle_radius);
		pt2.x = Center_X + rp * sin(theta_p);
		pt2.y = Center_Y + rp * cos(theta_p);

		pt3 = pt2.Mirror(ptCen,pt1);
		g_GetCen_3Point(pt1.x,pt1.y,pt2.x,pt2.y,pt3.x,pt3.y,ptCen.x,ptCen.y,rad);
		pArc = new CArc(m_col,m_lay,ptCen,rad,pt1,pt2,0);
		m_pLine.AddVertex(pArc);  
//		pLine = new CLine(RGB(255,255,255),1,CDPoint(xp1,yp1),CDPoint(xp2,yp2));
		pt1 = pt2;
	}
	return pt2;
}

BOOL CGearDlg::external_gear_pf()
{
	double rrfr, root_fillet_start_radius, rs,theta_fillet;
	double theta_f_start;
	double xp1,yp1,xp2,yp2,fillet_centerx,fillet_centery,rad;
	CDPoint pt1,pt2,ptCen;
	CLine * pLine;
	CArc * pArcAdd, * pArcFillet, * pArcRoot;
	CDPoint ptBase = CDPoint(0.,0.);

	xp1 = -m_drk*sin(m_dsigma);
	xp2 = m_drk*sin(m_dsigma);
	yp1 = m_drk*cos(m_dsigma);
	yp2 = m_drk*cos(m_dsigma);
 // create to addendum
	rad = ptBase.Length(CDPoint(xp2,yp2));
	pArcAdd = new CArc(m_col,m_lay,ptBase,rad,CDPoint(xp1,yp1),CDPoint(xp2,yp2),0);
	m_pLine.AddVertex(pArcAdd);  
//	fprintf(result1,"arc %f,%f c %f,%f %f,%f\n",xp2,yp2,CenterX,CenterY,xp1,yp1);

	rrfr = m_drr + m_dFr;
	theta_fillet = asin(m_dFr/rrfr);
/*
	if(theta_fillet > (m_dChi /2.))
	{  //Too large fillet radius
		pFrame->m_pMDlg->AddString("Too large fillet radius");
		MessageBeep((WORD)-1);
		return FALSE;
	}
*/
	root_fillet_start_radius = rrfr*cos(theta_fillet);
	if(root_fillet_start_radius <= m_rg)		// root fillet start radius is within the base circle
	{
		pt1 = involute_line(m_rg, m_drk, m_rg, m_dsigma, m_nIncStep, xp2, yp2);
		theta_fillet = asin(m_dFr/rrfr);
		theta_f_start = m_dsigma + invr(m_drk/m_rg);
		xp2 = Center_X + rrfr * cos(theta_fillet)*sin(theta_f_start);
		yp2 = Center_Y + rrfr * cos(theta_fillet)*cos(theta_f_start);

		if(root_fillet_start_radius < m_rg)
		{
			pLine = new CLine(m_col,m_lay,pt1,CDPoint(xp2,yp2));
			m_pLine.AddVertex(pLine);  
		} 
		pt1.x = xp2; pt1.y = yp2;
		fillet_centerx = Center_X + rrfr * sin(theta_f_start+theta_fillet);
		fillet_centery = Center_Y + rrfr * cos(theta_f_start+theta_fillet);
		xp2 = Center_X + m_drr * sin(theta_f_start+theta_fillet);
		yp2 = Center_Y + m_drr * cos(theta_f_start+theta_fillet);
//create to fillet radius
		if(theta_fillet > 0.)
		{
			rad = CDPoint(fillet_centerx,fillet_centery).Length(pt1);
			pArcFillet = new CArc(m_col,m_lay,CDPoint(fillet_centerx,fillet_centery),rad,pt1,CDPoint(xp2,yp2),1);
			m_pLine.AddVertex(pArcFillet);  
		}


		pt1.x = xp2; pt1.y = yp2;
		rad = ptBase.Length(pt1);
		xp2 = Center_X + m_drr * sin(2.*PI/m_nToothNo - theta_f_start - theta_fillet);
		yp2 = Center_Y + m_drr * cos(2.*PI/m_nToothNo - theta_f_start - theta_fillet);
//create to root arc
		pArcRoot = new CArc(m_col,m_lay,ptBase,rad,pt1,CDPoint(xp2,yp2),0);
		m_pLine.AddVertex(pArcRoot);  
	} 
	else
	{	
		rs = sqrt( pow((sqrt(rrfr*rrfr-m_rg*m_rg)-m_dFr),2) + m_rg*m_rg );  
									// when the fillet start radius is larger than rg
		pt1 = involute_line(rs, m_drk, m_rg, m_dsigma, m_nIncStep, xp2, yp2);
		theta_f_start = m_dsigma + invr(m_drk/m_rg) - invr(rs/m_rg);
		theta_fillet = acos((rs*rs+rrfr*rrfr-m_dFr*m_dFr)/(2*rs*rrfr));	// fillet angle 
		fillet_centerx = Center_X + rrfr * sin(theta_f_start+theta_fillet);
		fillet_centery = Center_Y + rrfr * cos(theta_f_start+theta_fillet);
		xp2 = Center_X + m_drr * sin(theta_f_start+theta_fillet);
		yp2 = Center_Y + m_drr * cos(theta_f_start+theta_fillet);
//create to fillet radius
		if(theta_fillet > 0.)
		{
			g_GetCen_3Point(fillet_centerx,fillet_centery,pt1.x,pt1.y,xp2,yp2,ptCen.x,ptCen.y,rad);
			pArcFillet = new CArc(m_col,m_lay,ptBase,rad,CDPoint(xp2,yp2),CDPoint(fillet_centerx,fillet_centery),0);
			m_pLine.AddVertex(pArcFillet);  
		}
//
		pt1.x = xp2; pt1.y = yp2;
		rad = ptBase.Length(pt1);
		xp2 = Center_X + m_drr * sin(2.*PI/m_nToothNo - theta_f_start - theta_fillet);
		yp2 = Center_Y + m_drr * cos(2.*PI/m_nToothNo - theta_f_start - theta_fillet);
//create to root arc
		pArcRoot = new CArc(m_col,m_lay,ptBase,rad,pt1,CDPoint(xp2,yp2),0);
		m_pLine.AddVertex(pArcRoot);  
	}
	return TRUE;
}

#if 0
void CGearDlg::internal_gear_pf()
{
 	double rrfr, rs,theta_fillet;
	double theta_f_start,rad;
	double xp1,yp1,xp2,yp2,fillet_centerx,fillet_centery,half_tip_angle;
	CArc* pArc;
	CDPoint pt1;
	CDPoint ptBase = CDPoint(0.,0.);


	double zz;
	zz = m_rg/m_drk;
	double zzz;
	zzz = invr(zz);
	half_tip_angle = m_dS_thetag + zzz;
    
//	half_tip_angle = m_dS_thetag + invr(m_drk/m_rg);   // tip tooth thickness angle 1/2
	xp1 = Center_X-m_drk*sin(half_tip_angle);
	xp2 = Center_X+m_drk*sin(half_tip_angle);
	yp1 = Center_Y+m_drk*cos(half_tip_angle);
	yp2 = Center_Y+m_drk*cos(half_tip_angle);
	rad = ptBase.Length(CDPoint(xp2,yp2));
	pArc = new CArc(m_col,m_lay,ptBase,rad,CDPoint(xp2,yp2),CDPoint(xp1,yp1));
	m_pLine.AddVertex(pArc); //Addendum

	rrfr = m_drr - m_dFr;
	theta_fillet = asin(m_dFr/rrfr);

	rs = sqrt(pow((sqrt(rrfr*rrfr-m_rg*m_rg)+m_dFr),2) + m_rg*m_rg );  
	pt1 = involute_line_internal(rs, m_drk, m_rg, m_dS_thetag, m_nIncStep, xp2, yp2);
	theta_f_start = m_dS_thetag + invr(rs/m_rg);
	theta_fillet = acos((rs*rs+rrfr*rrfr-m_dFr*m_dFr)/(2.*rs*rrfr));	// fillet angle 
	if(theta_fillet > m_dsigma )
		return;

	fillet_centerx = Center_X + rrfr * sin(theta_f_start+theta_fillet);
	fillet_centery = Center_Y + rrfr * cos(theta_f_start+theta_fillet);
	xp2 = Center_X + m_drr * sin(theta_f_start+theta_fillet);
	yp2 = Center_Y + m_drr * cos(theta_f_start+theta_fillet);
	rad = pt1.Length(CDPoint(fillet_centerx,fillet_centery));
	pArc = new CArc(m_col,m_lay,CDPoint(fillet_centerx,fillet_centery),rad,CDPoint(xp2,yp2),pt1);
	m_pLine.AddVertex(pArc);   // Fillet
//	fprintf(result1,"arc %f,%f c %f,%f %f,%f\n",
//						xp2,yp2,fillet_centerx,fillet_centery,xp1,yp1);
	pt1.x = xp2; pt1.y = yp2;
	xp2 = Center_X + m_drr * sin(2.*PI/m_nToothNo - theta_f_start - theta_fillet);
	yp2 = Center_Y + m_drr * cos(2.*PI/m_nToothNo - theta_f_start - theta_fillet);
//	fprintf(result1,"arc %f,%f c %f,%f %f,%f\n",xp2,yp2,CenterX,CenterY,xp1,yp1);
	rad = ptBase.Length(pt1);
	pArc = new CArc(m_col,m_lay,ptBase,rad,CDPoint(xp2,yp2),pt1);
	m_pLine.AddVertex(pArc);   // Root
}
#endif

void CGearDlg::internal_gear_pf()
{
    double rrfr, rs, theta_fillet;
    double theta_f_start, rad;
    double xp1, yp1, xp2, yp2, fillet_centerx, fillet_centery, half_tip_angle;
    CArc*  pArc;
    CDPoint pt1;
    CDPoint ptBase = CDPoint(0., 0.);

    // [수정1] half_tip_angle: invr(rTip/rBase)
    double zz  = m_drk / m_rg;
    double zzz = (zz > 1.0) ? invr(zz) : 0.0;
    half_tip_angle = m_dS_thetag + zzz;

    xp1 = Center_X - m_drk * sin(half_tip_angle);
    xp2 = Center_X + m_drk * sin(half_tip_angle);
    yp1 = Center_Y + m_drk * cos(half_tip_angle);
    yp2 = Center_Y + m_drk * cos(half_tip_angle);
    rad = ptBase.Length(CDPoint(xp2, yp2));

    // [수정2] 이끝호 방향: xp1->xp2
    pArc = new CArc(m_col, m_lay, ptBase, rad, CDPoint(xp1, yp1), CDPoint(xp2, yp2));
    pArc->SetDir(DIR_CW);
    m_pLine.AddVertex(pArc);   // Addendum

    rrfr = m_drr - m_dFr;
    rs = sqrt(pow((sqrt(rrfr * rrfr - m_rg * m_rg) + m_dFr), 2) + m_rg * m_rg);

    pt1 = involute_line_internal(rs, m_drk, m_rg, m_dS_thetag, m_nIncStep, xp2, yp2);

    theta_f_start = m_dS_thetag + invr(rs / m_rg);
    theta_fillet  = acos((rs * rs + rrfr * rrfr - m_dFr * m_dFr) / (2. * rs * rrfr));

    // [수정3] 올바른 조건: 필렛 중심이 치 범위 안에 있는지
    if (theta_f_start + theta_fillet >= PI / m_nToothNo)
    {
        // 필렛 없이 직선으로 이뿌리원 연결
        xp2 = Center_X + m_drr * sin(theta_f_start);
        yp2 = Center_Y + m_drr * cos(theta_f_start);
        CLine* pLine = new CLine(m_col, m_lay, pt1, CDPoint(xp2, yp2));
        m_pLine.AddVertex(pLine);
        pt1.x = xp2; pt1.y = yp2;
        xp2 = Center_X + m_drr * sin(2. * PI / m_nToothNo - theta_f_start);
        yp2 = Center_Y + m_drr * cos(2. * PI / m_nToothNo - theta_f_start);
        rad = ptBase.Length(pt1);
        pArc = new CArc(m_col, m_lay, ptBase, rad, pt1, CDPoint(xp2, yp2));
        m_pLine.AddVertex(pArc);
        return;
    }

    fillet_centerx = Center_X + rrfr * sin(theta_f_start + theta_fillet);
    fillet_centery = Center_Y + rrfr * cos(theta_f_start + theta_fillet);
    xp2 = Center_X + m_drr * sin(theta_f_start + theta_fillet);
    yp2 = Center_Y + m_drr * cos(theta_f_start + theta_fillet);

    // [수정4] 필렛 원호 방향: dir=1 (CW) 추가
    // pt1(인볼류트 끝) -> xp2(이뿌리원 접점) 방향은 CW가 짧은 호
    // external_gear_pf의 필렛과 동일하게 dir=1 사용
    // 원본: new CArc(..., pt1, CDPoint(xp2,yp2))  [dir 미지정=CCW -> 긴 호 300도 그려짐]
    // 수정: new CArc(..., pt1, CDPoint(xp2,yp2), 1) [CW -> 짧은 호 ~1.3도 그려짐]
    rad = pt1.Length(CDPoint(fillet_centerx, fillet_centery));
    pArc = new CArc(m_col, m_lay, CDPoint(fillet_centerx, fillet_centery),
                    rad, pt1, CDPoint(xp2, yp2), DIR_CW);  // dir=1 (CW)
    m_pLine.AddVertex(pArc);   // Fillet

    pt1.x = xp2; pt1.y = yp2;

    xp2 = Center_X + m_drr * sin(2. * PI / m_nToothNo - theta_f_start - theta_fillet);
    yp2 = Center_Y + m_drr * cos(2. * PI / m_nToothNo - theta_f_start - theta_fillet);

    // [수정5] Root arc 방향: pt1->xp2 (오른쪽->왼쪽, CCW)
    rad = ptBase.Length(pt1);
    pArc = new CArc(m_col, m_lay, ptBase, rad, pt1, CDPoint(xp2, yp2),DIR_CW);
    m_pLine.AddVertex(pArc);   // Root
}


CDPoint CGearDlg::involute_line_internal(
    double inv_end_radius,
    double tip_radius,
    double base_circle_radius,
    double base_half_tooth_tip_angle,
    int    inc_step,
    double startx, double starty)
{
    int i;
    double delta_r, rp, theta_p, rad;
    CDPoint pt1, pt2, pt3, ptCen;

    delta_r = (inv_end_radius - tip_radius) / inc_step;

    rp = tip_radius + delta_r * inc_step;
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt1.x = Center_X + rp * sin(theta_p);
    pt1.y = Center_Y + rp * cos(theta_p);

    rp = tip_radius + delta_r * (inc_step - 1);
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt2.x = Center_X + rp * sin(theta_p);
    pt2.y = Center_Y + rp * cos(theta_p);

    rp = tip_radius + delta_r * (inc_step - 2);
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt3.x = Center_X + rp * sin(theta_p);
    pt3.y = Center_Y + rp * cos(theta_p);

    g_GetCen_3Point(pt1.x, pt1.y, pt2.x, pt2.y, pt3.x, pt3.y, ptCen.x, ptCen.y, rad);

    CLine* pLine = NULL;

    // [수정6] 루프: i=0까지 (원본 i>=1 -> 마지막 구간 누락)
    for (i = inc_step - 1; i >= 0; i--)
    {
        rp = tip_radius + delta_r * i;
        theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
        pt2.x = Center_X + rp * sin(theta_p);
        pt2.y = Center_Y + rp * cos(theta_p);

        if (i == 0)
        {
            // 마지막: 이끝호 끝점(startxy)에 정확히 연결
            pt2.x = startx;
            pt2.y = starty;
        }

        pt3 = pt2.Mirror(ptCen, pt1);
        g_GetCen_3Point(pt1.x, pt1.y, pt2.x, pt2.y, pt3.x, pt3.y, ptCen.x, ptCen.y, rad);

        pLine = new CLine(m_col, m_lay, pt1, pt2);
        m_pLine.AddVertex(pLine);

        pt1 = pt2;
    }

    // 반환: rs 위의 점 (필렛 시작점)
    rp = tip_radius + delta_r * inc_step;
    theta_p = base_half_tooth_tip_angle + invr(rp / base_circle_radius);
    pt1.x = Center_X + rp * sin(theta_p);
    pt1.y = Center_Y + rp * cos(theta_p);
    return pt1;
}

void CGearDlg::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class.
	UpdateData(TRUE);
	OnFirstCalculator();

	m_rg = m_dg / 2.;
	m_drk  = m_dAdd / 2.;
	m_drr  = m_dDen / 2.;
	m_dModi_Factor = m_dModi;
	tooth_angle();
/*
	if(m_iExtGear == 0)
	{
		if((m_drk-m_rg) < 0.05)
		{
			AfxMessageBox(_T("Too large addendum diameter."));
			return;
		}
		external_gear_pf();
	}
	else
	{
		if((m_rg - m_drk) < 0.05)
		{
			AfxMessageBox(_T("Too large addendum diameter."));
			return;
		}
		internal_gear_pf();
	}

	AddMirror();
	AddRotate();

	m_pLine.SetRect();
	m_pLine.SetCountinue(TRUE);
*/

  m_spec.bInternalGear  = m_iExtGear;
  m_spec.dModule        = m_dModule;
  m_spec.nTeeth         = m_nToothNo;
  m_spec.dPressureAngle = m_dAngle;
  m_spec.dClearance     = m_dck;
  m_spec.dShiftCoeff    = m_dModi;
  m_spec.dRootFilletR   = m_dFr;
  m_spec.nCurveSegments = m_nIncStep;
  m_spec.dPitchDiam     = m_dPCD;
  m_spec.dBaseDiam      = m_dg;
  m_spec.dAddendum      = m_dAdd;
  m_spec.dDedendum      = m_dDen;
  m_spec.dSpanTeeth     = m_dZm;
  m_spec.dSpanThickness = m_dSm;
  m_spec.dOverPinDiam   = m_dOverPinDia;
  m_spec.dOverPinDist   = m_dOverPinDist;
 	CDialogEx::OnOK();
}
