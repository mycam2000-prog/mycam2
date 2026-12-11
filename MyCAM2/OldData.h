#pragma once
#include "afx.h"
class COldData :	public CObject
{
public:
	COldData(void);
	virtual ~COldData(void);

	void Serialize(CArchive& ar);


	DECLARE_SERIAL(COldData)
};

