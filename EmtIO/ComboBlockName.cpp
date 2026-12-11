// ComboBlockName.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ComboBlockName.h"

#include "..\mydraw\drawlinkarray.h"

// CComboBlockName

IMPLEMENT_DYNAMIC(CComboBlockName, CComboBox)

CComboBlockName::CComboBlockName()
{

}

CComboBlockName::~CComboBlockName()
{
}


BEGIN_MESSAGE_MAP(CComboBlockName, CComboBox)
END_MESSAGE_MAP()



// CComboBlockName 메시지 처리기입니다.




//void CComboBlockName::DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct)
//{
//	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
//
//	CComboBox::DeleteItem(lpDeleteItemStruct);
//}


void CComboBlockName::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO:  지정된 항목을 그리는 코드를 추가합니다.
	LPDRAWITEMSTRUCT& p = lpDrawItemStruct;
	CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemDataPtr(p->itemID);
	CRect rect(p->rcItem);
	CString str;
	if ((int)pInfo != -1 && (int)p->itemData != -1)
	{
		str.Format(_T("%d"),p->itemID+1);
		DrawText(p->hDC, (LPCTSTR)str, -1, &rect, DT_LEFT|DT_NOPREFIX|DT_VCENTER|DT_WORD_ELLIPSIS);
		CClientDC dc(this);
		CSize size = dc.GetTextExtent(str);

		rect.left = size.cx+10;
		DrawText(p->hDC, pInfo->GetBlockName(), -1, &rect, DT_LEFT|DT_NOPREFIX|DT_VCENTER|DT_WORD_ELLIPSIS);
	}

}


void CComboBlockName::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{

	// TODO:  지정된 항목의 크기를 확인하는 코드를 추가합니다.
}
