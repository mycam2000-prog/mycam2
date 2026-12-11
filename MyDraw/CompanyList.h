#pragma once
#include "stdafx.h"
#include "../interface/vc/drawingdef.h"

#define COMPANY_ADD 0
#define COMPANY_DELETE 1

// CCompany 대화 상자입니다.
class DRAW_EXPORT CCompanyList :	public CObject
{
public:
	CCompanyList(void);
	virtual ~CCompanyList(void);

public:
	CPtrArray m_arrAdd;
	CPtrArray m_arrBusiness;
	CStringArray m_arrItem;
	COMPANYHEADER m_MyCmp; 
	void ReadData();
	void WriteData();
	void ReadItem();

	BOOL Sort(BUSINESS_TABLE * p1st,BUSINESS_TABLE * p2nd,int mode=0);
	void AddBusiness(BUSINESS_TABLE * pdata);
	void RemoveAtBuss(NO_TAX * pNoTax,int cnt);
	PCOMPANYHEADER Add(PCOMPANYHEADER data);
	CString GetNameCompany(int i);
	COMPANYHEADER *  GetCompanyData(int i);
	double GetRegidtTotal(BUSINESS_TABLE* pHead,unsigned short month);
	int GetSizeCompany(){return m_arrAdd.GetSize();}
	BUSINESS_TABLE* GetBusinessSize(NO_TAX * pNoTax);
	int GetRegidtSize(BUSINESS_TABLE* pHead,unsigned short month);
	BUSINESS_TABLE * GetAtBusiness(NO_TAX * pNoTax,int cnt,unsigned short month);
	BUSINESS_TABLE * GetAtRegist(BUSINESS_TABLE* pHead,int no);

	DECLARE_SERIAL(CCompanyList)

	virtual void Serialize(CArchive& ar);
};

