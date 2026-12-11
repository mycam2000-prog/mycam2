// LayerInfo.h: interface for the CLayerInfo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LAYERINFO_H__B11A13AD_7627_11D3_B2E7_00001CD3E917__INCLUDED_)
#define AFX_LAYERINFO_H__B11A13AD_7627_11D3_B2E7_00001CD3E917__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
class CLayerInfo
{
public:
	CLayerInfo();
	// test용 간단한 constructor
	CLayerInfo(LPCTSTR name, BOOL bOn, BOOL bLocked, LPCTSTR remark, double dia, double pinsize,int iDrillCutNo)
		: m_name(name), m_bOn(bOn), m_bLocked(bLocked), m_remark(remark), m_circle(dia), m_pinsize(pinsize),m_iDrillCutNo(iDrillCutNo)
	{
    m_bOnCL = TRUE;
	}
	~CLayerInfo();
// Attributes
	CString& GetName() { return m_name;}
	void SetName(LPCTSTR name) { m_name = name;}
	BOOL IsOn() const { return m_bOn;}
	BOOL IsOnCL() const { return m_bOnCL;}
	void SetOn(BOOL bOn = TRUE) { m_bOn = bOn;}
	void SetOnCL(BOOL bOnCL = TRUE) { m_bOnCL = bOnCL;}
	BOOL IsLocked() const { return m_bLocked;}
	void SetLocked(BOOL bLocked = TRUE) { m_bLocked = bLocked;}
//	void SetSymbol(int iSymbol) { m_iSymbol = iSymbol;}

	void SetCircle(double dia){m_circle = dia;}
	void SetPinSize(double size){m_pinsize = size;}
	void SetDrillCutNo(int no){m_iDrillCutNo = no;}

	CString& GetRemark() { return m_remark;}
	void SetRemark(LPCTSTR remark) {m_remark = remark;}
	int GetSymbol(){return m_iSymbol;}
	int GetDrillCutNo(){return m_iDrillCutNo;}
	double GetCircle(){return m_circle;}
	double GetPinSize(){return m_pinsize;}

protected:
	CString m_name;
	CString m_remark;
	double m_circle,m_pinsize;
	int m_iDrillCutNo;
	BOOL m_bOn,m_bOnCL; // on/off
	BOOL m_bLocked;
	BOOL m_iSymbol;
};

class CLayerInfoPtrList : public CTypedPtrList<CPtrList, CLayerInfo*>
{
public:
	CLayerInfoPtrList() { }
	~CLayerInfoPtrList() { }
	void DeleteContents();
	void operator =(CLayerInfoPtrList& list);
	BOOL SetLayerOn(CLayerInfoPtrList& list, int i);
	BOOL SetDrawCLOnOff(CLayerInfoPtrList& list, int i,BOOL bDraw);
};

#endif // !defined(AFX_LAYERINFO_H__B11A13AD_7627_11D3_B2E7_00001CD3E917__INCLUDED_)
