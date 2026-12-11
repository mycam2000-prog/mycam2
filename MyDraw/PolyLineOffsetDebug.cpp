// PolyLineOffsetDebug.cpp 에 넣거나 PolyLineOffset.cpp 맨 아래에 붙여서 쓰세요.
// CP949 로 저장.

#include "stdafx.h"

#include "line.h"
#include "arc.h"
#include "global_draw.h"

#include "PolyLineOffset.h"
#include "PolyLine.h"
#include <math.h>

// ---------------------------------------------------------------------------
// 폴리라인의 요소를 한 줄씩 출력한다.
//   L : 시작(x,y) -> 끝(x,y)  길이
//   A : 중심(x,y) 반지름 dir(1=CCW) 시작각~끝각(도) 회전각(도) 시작점 -> 끝점
// ---------------------------------------------------------------------------
void DumpPolyLine(LPCTSTR szTitle, CPolyLine* pPoly)
{
	if(pPoly == NULL) { TRACE(_T("%s : NULL\n"), szTitle); return; }

	TRACE(_T("===== %s  closed=%d  count=%d\n"),
		  szTitle, (int)pPoly->IsClosed(), (int)pPoly->GetSize());

	int no = 0;
	CDraw* p = pPoly->GetHead();
	while(p)
	{
		CDPoint ps = p->GetPoint(TRUE);
		CDPoint pe = p->GetPoint(FALSE);

		if(p->GetShapeType() == ENT_ARC)
		{
			CArc* pA = (CArc*)p;
			TRACE(_T("[%02d] A c(%.4f,%.4f) r=%.4f dir=%d sa=%.2f ea=%.2f sw=%.2f  (%.4f,%.4f)->(%.4f,%.4f) len=%.4f\n"),
				  no,
				  pA->GetCenterPoint().x, pA->GetCenterPoint().y,
				  pA->GetRadius(), pA->GetDir(),
				  pA->GetAngleStart() * 180.0 / PI,
				  pA->GetAngleEnd()   * 180.0 / PI,
				  pA->GetBetweenAng() * 180.0 / PI,
				  ps.x, ps.y, pe.x, pe.y, p->GetLength());
		}
		else if(p->GetShapeType() == ENT_LINE)
		{
			TRACE(_T("[%02d] L (%.4f,%.4f)->(%.4f,%.4f) len=%.4f\n"),
				  no, ps.x, ps.y, pe.x, pe.y, p->GetLength());
		}
		else
		{
			TRACE(_T("[%02d] type=%d (%.4f,%.4f)->(%.4f,%.4f)\n"),
				  no, p->GetShapeType(), ps.x, ps.y, pe.x, pe.y);
		}
		no++;
		p = p->m_pNext;
	}
	TRACE(_T("=====\n"));
}

// ---------------------------------------------------------------------------
// 사용법 : 오프셋을 부르는 자리에서
//
//   DumpPolyLine(_T("SRC"), pPoly);
//
//   CPolyLineOffset off;
//   off.SetRemoveInterference(FALSE);          // 먼저 간섭제거 OFF 로
//   CPolyLine* pRaw = off.Execute(pPoly, 0.15, ptCursor);
//   DumpPolyLine(_T("RAW"), pRaw);
//   delete pRaw;
//
//   off.SetRemoveInterference(TRUE);           // 그다음 ON 으로
//   CPolyLine* pNew = off.Execute(pPoly, 0.15, ptCursor);
//   DumpPolyLine(_T("RESULT"), pNew);
//   TRACE(_T("degen=%d dist=%d loop=%d\n"),
//         off.GetRemovedDegenerate(), off.GetRemovedByDistance(), off.GetRemovedByLoop());
// ---------------------------------------------------------------------------
