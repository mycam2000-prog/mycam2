#include "StdAfx.h"
#include "LayerComboBox.h"
#include "..\mydraw\DrawLinkProperty.h"
CLayerComboBox::CLayerComboBox(void)
{
}


CLayerComboBox::~CLayerComboBox(void)
{
}


void CLayerComboBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO:  지정된 항목을 그리는 코드를 추가합니다.
	LPDRAWITEMSTRUCT& p = lpDrawItemStruct;
//	CLayerInfo* pInfo = (CLayerInfo*)GetItemDataPtr(p->itemID);
	CDrawLinkProperty* pInfo = (CDrawLinkProperty*)GetItemDataPtr(p->itemID);
	CRect rect(p->rcItem);
	CString str;

	if ((int)pInfo != -1 && (int)p->itemData != -1)
	{
		str.Format(_T("%d"),p->itemID+1);
		DrawText(p->hDC, (LPCTSTR)str, -1, &rect, DT_LEFT|DT_NOPREFIX|DT_VCENTER|DT_WORD_ELLIPSIS);
		rect.left = 20;
		if(m_pImageList != NULL)
		{
			IMAGEINFO info;
			if(m_pImageList->GetImageInfo(0, &info))
			{
				const int nImageWidth = info.rcImage.right - info.rcImage.left + 1 + 3/*margin*/;
				CDC* pDC = CDC::FromHandle(p->hDC);
				// 전구 (On/Off)
				int nImage = pInfo->IsDraw() ? 0 : 1;
				m_pImageList->Draw(pDC, nImage, rect.TopLeft(), ILD_NORMAL);
				rect.left += nImageWidth;
				// 자물쇠 (Locked/Unlocked)
				nImage = pInfo->IsSelected() ? 2 : 3;
				m_pImageList->Draw(pDC, nImage, rect.TopLeft(), ILD_NORMAL);
				rect.left += nImageWidth;
			}
		}
		DrawText(p->hDC, (LPCTSTR)pInfo->GetName(), -1, &rect, DT_LEFT|DT_NOPREFIX|DT_VCENTER|DT_WORD_ELLIPSIS);
	}

}
