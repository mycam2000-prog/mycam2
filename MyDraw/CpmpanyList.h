#pragma once
#include "stdafx.h"
// CCompany 대화 상자입니다.
typedef struct tag_COMPANYHEADER
{
	unsigned int	ID;			// Entity type
	TCHAR name_cpm[16];   // 회사명
	TCHAR name_pst[5];  // 대표자명
	TCHAR address[64];  // 주소
	unsigned int	noTel;
	unsigned int	noTax;
} COMPANYHEADER, *PCOMPANYHEADER;


class CCpmpanyList :	public CObject
{
public:
	CCpmpanyList(void);
	virtual ~CCpmpanyList(void);

public:
	CPtrArray m_arrAdd;

	DECLARE_SERIAL(CCpmpanyList)

};

