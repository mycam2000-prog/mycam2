#include "StdAfx.h"
#include "CAD_IO.h"

#include "ProgDlg.h"
#include "../dxffile/base/simpleList.h"
#include <atlstr.h> 
#include "locale.h"
int		GCode;
TCHAR	strValue[2048];

#include "insert.h"
#include "global_draw.h"

CCAD_IO::CCAD_IO(void)
{
	m_bUTF_8 = false;
	m_ver = 2000;
	m_bNotFindBlock = false;
	m_dxfHandle = 0xFF;
	m_dxfCurrentTableHandle = 0;
}


CCAD_IO::~CCAD_IO(void)
{
// delete [] m_pDxf->Read.pHead;
}


PDXF CCAD_IO::InitilizePDXF(HDXF hDxf)
{
	PDXF pDxf;

	if( hDxf == NULL )
	{
		// No DXF file is open
		return NULL;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		return NULL;
	}

	return pDxf;
}

/*-------------------------------------------------------------------*
 |  dxfWriteParamInteger                                             |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      int GroupCode = group code                                   |
 |      int value = an integer value to put in dxf file              |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfWriteParamInteger( HDXF hDxf, int GroupCode, int value )
{
	PDXF	pDxf;

	if( hDxf == NULL )
	{
		// No DXF file is open
		return FALSE;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		return FALSE;
	}

	if(_ftprintf( pDxf->pStream, _T("%d\n%d\n"), GroupCode, value )<=0)
	{
		// file write error
		return FALSE;
	}

	// Unlock hDxf ----------------------
	GlobalUnlock(hDxf);
/*	if(!GlobalUnlock(hDxf) && (GetLastError()!=NO_ERROR))
	{
		// memory error
		return FALSE;
	}*/

	return TRUE;
}

/*-------------------------------------------------------------------*
 |  dxfWriteParamDouble                                              |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      int GroupCode = group code                                   |
 |      double value = a real value to put in DXF file               |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfWriteParamDouble( HDXF hDxf, int GroupCode, double value )
{
	PDXF	pDxf;

	if( hDxf == NULL )
	{
		// No DXF file is open
		return FALSE;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		return FALSE;
	}

	if(_ftprintf( pDxf->pStream, _T("%d\n%f\n"), GroupCode, value )<=0)
	{
		// file write error
		return FALSE;
	}

	// Unlock hDxf ----------------------
	GlobalUnlock(hDxf);
/*	if(!GlobalUnlock(hDxf) && (GetLastError()!=NO_ERROR))
	{
		// memory error
		return FALSE;
	}*/

	return TRUE;
}

BOOL CCAD_IO::dxfWriteUniCode( HDXF hDxf)
{
	PDXF	pDxf;

	if( hDxf == NULL )
	{
		// No DXF file is open
		return FALSE;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		return FALSE;
	}
	fputwc((_TCHAR)0xFEFF, pDxf->pStream);
	/*
	if(_ftprintf( pDxf->pStream, _T("%x"), 0xfeff)<=0)
	{
		// file write error
		return FALSE;
	}
*/
	// Unlock hDxf ----------------------
	GlobalUnlock(hDxf);
/*	if(!GlobalUnlock(hDxf) && (GetLastError()!=NO_ERROR))
	{
		// memory error
		return FALSE;
	}*/

	return TRUE;
}
BOOL CCAD_IO::dxfWriteParamString( HDXF hDxf, int GroupCode, LPCTSTR value )
{
	PDXF	pDxf;

	if( hDxf == NULL )
	{
		// No DXF file is open
		return FALSE;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		return FALSE;
	}

	if(_ftprintf( pDxf->pStream, _T("%d\n%s\n"), GroupCode, value )<=0)
	{
		// file write error
		return FALSE;
	}

	// Unlock hDxf ----------------------
	GlobalUnlock(hDxf);
/*	if(!GlobalUnlock(hDxf) && (GetLastError()!=NO_ERROR))
	{
		// memory error
		return FALSE;
	}*/

	return TRUE;
}


BOOL CCAD_IO::dxfSectionBegin( HDXF hDxf, DWORD dwSection )
{
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Process Section ------------------
	if(pDxf->Write.CurrentSection!=SEC_NOTSET)
	{
		// Last section is not closed
		GlobalUnlock(hDxf);
		return FALSE;
	}
	else
	{
		if(dwSection==SEC_HEADER)
		{
			if((pDxf->Write.DoneSections&SEC_HEADER)!=0)
			{
				// Section HEADER is already done
				GlobalUnlock(hDxf);
				return FALSE;
			}

			pDxf->Write.CurrentSection = SEC_HEADER;
			if(!dxfWriteParamString(hDxf, 0, _T("SECTION")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("HEADER")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 9, _T("$ACADVER")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 1, _T("AC1015")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwSection==SEC_TABLES)
		{
			if((pDxf->Write.DoneSections&SEC_TABLES)!=0)
			{
				// Section TABLES is already done
				GlobalUnlock(hDxf);
				return FALSE;
			}

			pDxf->Write.CurrentSection = SEC_TABLES;
			if(!dxfWriteParamString(hDxf, 0, _T("SECTION")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("TABLES")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwSection==SEC_ENTITIES)
		{
			if((pDxf->Write.DoneSections&SEC_ENTITIES)!=0)
			{
				// Section ENTITIES is already done
				GlobalUnlock(hDxf);
				return FALSE;
			}

			pDxf->Write.CurrentSection = SEC_ENTITIES;
			if(!dxfWriteParamString(hDxf, 0, _T("SECTION")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("ENTITIES")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwSection==SEC_BLOCKS)
		{
			if((pDxf->Write.DoneSections&SEC_BLOCKS)!=0)
			{
				// Section BLOCKS is already done
				GlobalUnlock(hDxf);
				return FALSE;
			}

			pDxf->Write.CurrentSection = SEC_BLOCKS;
			if(!dxfWriteParamString(hDxf, 0, _T("SECTION")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("BLOCKS")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwSection==SEC_CLASSES)
		{
			if((pDxf->Write.DoneSections&SEC_CLASSES)!=0)
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}

			pDxf->Write.CurrentSection = SEC_CLASSES;
			if(!dxfWriteParamString(hDxf, 0, _T("SECTION")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("CLASSES")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwSection==SEC_OBJECTS)
		{
			if((pDxf->Write.DoneSections&SEC_OBJECTS)!=0)
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}

			pDxf->Write.CurrentSection = SEC_OBJECTS;
			if(!dxfWriteParamString(hDxf, 0, _T("SECTION")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("OBJECTS")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else
		{
			// Section Not Allowed
			GlobalUnlock(hDxf);
			return FALSE;
		}
	}

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

 /*-------------------------------------------------------------------*
  |  dxfSectionEnd                                                    |
  |  Inputs:                                                          |
  |      HDXF hDxf = handle to the openning DXF file structure        |
  |  Output: TRUE if everything is ok                                 |
  *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfSectionEnd( HDXF hDxf )
{
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if there is any opened section
	if(pDxf->Write.CurrentSection==SEC_NOTSET)
	{
		// No section is opened
		GlobalUnlock(hDxf);
		return FALSE;
	}

	if(!dxfWriteParamString(hDxf, 0, _T("ENDSEC")))
	{
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// ----------------------------------
	pDxf->Write.DoneSections |= pDxf->Write.CurrentSection;
	pDxf->Write.CurrentSection = SEC_NOTSET;

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}


/********************************************************************
 * TABLES Section                                                   *
 ********************************************************************/

/*-------------------------------------------------------------------*
 |  dxfTableTypeBegin                                                |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      DWORD dwTableType = ID of table type to begin                |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfTableTypeBegin( HDXF hDxf, DWORD dwTableType )
{
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Process Table Type ---------------
	if(pDxf->Write.CurrentTableType!=TAB_NOTSET)
	{
		// Last table type is not closed
		GlobalUnlock(hDxf);
		return FALSE;
	}

	if((pDxf->Write.DoneTableTypes & dwTableType)!=0)
	{
		// Table type is already done
		GlobalUnlock(hDxf);
		return FALSE;
	}
	else
	{
		if(dwTableType==TAB_LAYER)
		{
			pDxf->Write.CurrentTableType = TAB_LAYER;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("LAYER")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_LTYPE)
		{
			pDxf->Write.CurrentTableType = TAB_LTYPE;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("LTYPE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_STYLE)
		{
			pDxf->Write.CurrentTableType = TAB_STYLE;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("STYLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_DIMSTYLE)
		{
			pDxf->Write.CurrentTableType = TAB_DIMSTYLE;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("DIMSTYLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_APPID)
		{
			pDxf->Write.CurrentTableType = TAB_APPID;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("APPID")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_VPORT)
		{
			pDxf->Write.CurrentTableType = TAB_VPORT;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("VPORT")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_VIEW)
		{
			pDxf->Write.CurrentTableType = TAB_VIEW;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("VIEW")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_UCS)
		{
			pDxf->Write.CurrentTableType = TAB_UCS;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("UCS")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else if(dwTableType==TAB_BLOCKRECORD)
		{
			pDxf->Write.CurrentTableType = TAB_BLOCKRECORD;
			if(!dxfWriteParamString(hDxf, 0, _T("TABLE")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
			if(!dxfWriteParamString(hDxf, 2, _T("BLOCK_RECORD")))
			{
				GlobalUnlock(hDxf);
				return FALSE;
			}
		}
		else
		{
			// Table type Not Allowed
			GlobalUnlock(hDxf);
			return FALSE;
		}
	}

	// AC1015: handle, owner, subclass marker required in TABLE header
	m_dxfCurrentTableHandle = ++m_dxfHandle;
	TCHAR hbuf[16];
	_stprintf(hbuf, _T("%X"), m_dxfCurrentTableHandle);
	dxfWriteParamString(hDxf, 5, hbuf);
	dxfWriteParamString(hDxf, 330, _T("0"));
	dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTable"));

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

/*-------------------------------------------------------------------*
 |  dxfTableTypeEnd                                                  |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfTableTypeEnd( HDXF hDxf )
{
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check is there any table type not closed
	if(pDxf->Write.CurrentTableType==TAB_NOTSET)
	{
		// No table type is open
		GlobalUnlock(hDxf);
		return FALSE;
	}

	if(!dxfWriteParamString(hDxf, 0, _T("ENDTAB")))
	{
		GlobalUnlock(hDxf);
		return FALSE;
	}
	
	// ----------------------------------
	pDxf->Write.DoneTableTypes |= pDxf->Write.CurrentTableType;
	pDxf->Write.CurrentTableType = TAB_NOTSET;

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

// LTYPE /////////////////

/*-------------------------------------------------------------------*
 |  dxfAddLinetype                                                   |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      PDXFLTYPE pLineType = pointer to linetype structure          |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfAddLinetype( HDXF hDxf, PDXFLTYPE pLineType )
{
	PDXF	pDxf;
	BOOL	result;

	if(pLineType==NULL)
	{
		// pLineType shall not be NULL
		return FALSE;
	}

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Check if current type is LTYPE
	if(pDxf->Write.CurrentTableType!=TAB_LTYPE)
	{
		// Current table type is not LTYPE
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Write data to output file
	result = TRUE;
	result &= dxfWriteParamString(hDxf, 0, _T("LTYPE"));
	{ TCHAR hb[16], ob[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle); _stprintf(ob, _T("%X"), m_dxfCurrentTableHandle);
	  result &= dxfWriteParamString(hDxf, 5, hb); result &= dxfWriteParamString(hDxf, 330, ob); }
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbLinetypeTableRecord"));
	TCHAR * pch;
	pch = _tcsstr(pLineType->Name,_T("."));
	if(pch != NULL)
	{
		 _tcsncpy( pch, _T("_"), 1 );
	}
	result &= dxfWriteParamString(hDxf, 2, pLineType->Name);			// Linetype Name
	result &= dxfWriteParamInteger(hDxf, 70, pLineType->StandardFlags); // Standard flags
	result &= dxfWriteParamString(hDxf, 3, pLineType->DescriptiveText); // Descriptive text for linetype
	result &= dxfWriteParamInteger(hDxf, 72, 65);						// Alignment code
	result &= dxfWriteParamInteger(hDxf, 73, pLineType->ElementsNumber);// Number of linetype elements
	result &= dxfWriteParamDouble(hDxf, 40, pLineType->TotalPatternLength);// Total pattern length
	for(int i=0; i<pLineType->ElementsNumber; i++)
	{
		result &= dxfWriteParamDouble(hDxf, 49, pLineType->Elements[i]); // Dash, dot or space length
		result &= dxfWriteParamInteger(hDxf, 74, 0); // AC1015: element type (0=plain)
	}

	if(!result)
	{
		GlobalUnlock(hDxf);
		return FALSE;
	}
	
	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

// LAYER /////////////////
/*-------------------------------------------------------------------*
 |  dxfAddLayer                                                      |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      char* Name = layer name to be added                          |
 |      int Color = current layer's color number                     |
 |      char* Linetype = current layer's linetype name               |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfAddLayer( HDXF hDxf, TCHAR* Name, int Color, TCHAR* Linetype )
{
	PDXF	pDxf;
	BOOL	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Check if current type is LAYER
	if(pDxf->Write.CurrentTableType!=TAB_LAYER)
	{
		// Current table type is not LAYER
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Write data to output file
	result = TRUE;
	result &= dxfWriteParamString(hDxf, 0, _T("LAYER"));
	{ TCHAR hb[16], ob[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle); _stprintf(ob, _T("%X"), m_dxfCurrentTableHandle);
	  result &= dxfWriteParamString(hDxf, 5, hb); result &= dxfWriteParamString(hDxf, 330, ob); }
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbLayerTableRecord"));
	result &= dxfWriteParamString(hDxf, 2, Name);
	result &= dxfWriteParamInteger(hDxf, 70, 0);
	result &= dxfWriteParamInteger(hDxf, 62, Color);
	result &= dxfWriteParamString(hDxf, 6, Linetype ? Linetype : _T("Continuous"));
	result &= dxfWriteParamInteger(hDxf, 370, -3); // AC1015: lineweight (default)
	result &= dxfWriteParamString(hDxf, 390, _T("0")); // AC1015: plot style handle (null=default)
	{ int plotFlag = (_tcsicmp(Name, _T("DEFPOINTS")) == 0) ? 0 : 1;
	  result &= dxfWriteParamInteger(hDxf, 290, plotFlag); } // AC1015: plot flag (case-insensitive)
	if(!result)
	{
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

// APPID /////////////////
/*-------------------------------------------------------------------*
 |  dxfAddAppid                                                      |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      char* Name = layer name to be added                          |
 |      int Color = current layer's color number                     |
 |      char* Linetype = current layer's linetype name               |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfAddAppid( HDXF hDxf, TCHAR* Name, int Color, TCHAR* Linetype )
{
	PDXF	pDxf;
	BOOL	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Check if current type is LAYER
	if(pDxf->Write.CurrentTableType!=TAB_APPID)
	{
		// Current table type is not LAYER
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Write data to output file
	result = TRUE;
	result &= dxfWriteParamString(hDxf, 0, _T("APPID"));
	{ TCHAR hb[16], ob[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle); _stprintf(ob, _T("%X"), m_dxfCurrentTableHandle);
	  result &= dxfWriteParamString(hDxf, 5, hb); result &= dxfWriteParamString(hDxf, 330, ob); }
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbRegAppTableRecord"));
	result &= dxfWriteParamString(hDxf, 2, Name);
	result &= dxfWriteParamInteger(hDxf, 70, 0);
	if(!result)
	{
		GlobalUnlock(hDxf);
		return FALSE;
	}
	
	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}


// STYLE /////////////////

/*-------------------------------------------------------------------*
 |  dxfAddTextStyle                                                  |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      PDXFSTYLE pTextStyle = pointer to textstyle structure        |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfAddTextStyle( HDXF hDxf, PDXFSTYLE pTextStyle )
{
	PDXF	pDxf;
	BOOL	result;

	if(pTextStyle==NULL)
	{
		// pTextStyle shall not be NULL
		return FALSE;
	}

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Check if current type is STYLE
	if(pDxf->Write.CurrentTableType!=TAB_STYLE)
	{
		// Current table type is not STYLE
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Write data to output file
	result = TRUE;
	result &= dxfWriteParamString(hDxf, 0, _T("STYLE"));
	{ TCHAR hb[16], ob[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle); _stprintf(ob, _T("%X"), m_dxfCurrentTableHandle);
	  result &= dxfWriteParamString(hDxf, 5, hb); result &= dxfWriteParamString(hDxf, 330, ob); }
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbTextStyleTableRecord"));
	result &= dxfWriteParamString(hDxf, 2, pTextStyle->Name);
	result &= dxfWriteParamInteger(hDxf, 70, pTextStyle->StandardFlags);
	result &= dxfWriteParamDouble(hDxf, 40, pTextStyle->FixedTextHeight);
	result &= dxfWriteParamDouble(hDxf, 41, pTextStyle->WidthFactor);
	result &= dxfWriteParamDouble(hDxf, 50, pTextStyle->ObliqueAngle);
	result &= dxfWriteParamInteger(hDxf, 71, pTextStyle->TextGenerationFlags);
	result &= dxfWriteParamDouble(hDxf, 42, pTextStyle->Height);
	result &= dxfWriteParamString(hDxf, 3, pTextStyle->PrimaryFontFilename);
	result &= dxfWriteParamString(hDxf, 4, _T(""));

	if(!result)
	{
		GlobalUnlock(hDxf);
		return FALSE;
	}
	
	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

BOOL CCAD_IO::dxfAddZoomSize( HDXF hDxf, CDPoint lb,CDPoint ru)
{
	PDXF	pDxf;
	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_HEADER)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}
	BOOL result = TRUE;

	// Entity type
	result &= dxfWriteParamString(hDxf, 9, _T("$EXTMIN"));
	result &= dxfWriteParamDouble(hDxf, 10, lb.x);
	result &= dxfWriteParamDouble(hDxf, 20, lb.y);
	result &= dxfWriteParamDouble(hDxf, 30, lb.z);
	result &= dxfWriteParamString(hDxf, 9, _T("$EXTMAX"));
	result &= dxfWriteParamDouble(hDxf, 10, ru.x);
	result &= dxfWriteParamDouble(hDxf, 20, ru.y);
	result &= dxfWriteParamDouble(hDxf, 30, ru.z);
	// $HANDSEED: next available handle (must exceed all handles used in file)
	result &= dxfWriteParamString(hDxf, 9, _T("$HANDSEED"));
	result &= dxfWriteParamString(hDxf, 5, _T("10000"));

	if(!result)
	{
		UnInitilizePDXF(hDxf);
		return FALSE;
	}
	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

BOOL CCAD_IO::dxfAddViewCenter(HDXF hDxf,  double cx,double cy)
{
	PDXF	pDxf;
	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Write.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Check if current type is STYLE
	if(pDxf->Write.CurrentTableType!=TAB_VPORT)
	{
		// Current table type is not STYLE
		GlobalUnlock(hDxf);
		return FALSE;
	}
	BOOL result = TRUE;

	// Entity type
//	result &= dxfWriteParamString(hDxf, 70, _T("$EXTMIN"));
	result &= dxfWriteParamInteger(hDxf, 70, 1);
	result &= dxfWriteParamString(hDxf, 0, _T("VPORT"));
	result &= dxfWriteParamString(hDxf, 2, _T("*ACTIVE"));
	result &= dxfWriteParamInteger(hDxf, 70, 0);
	result &= dxfWriteParamDouble(hDxf, 10,0/*g_GetVIEW()->ViewLeft*/);//g_GetVIEW()
	result &= dxfWriteParamDouble(hDxf, 20, 0/*g_GetVIEW()->ViewBottom*/);
	result &= dxfWriteParamDouble(hDxf, 11,1/*g_GetVIEW()->ViewRight*/);//g_GetVIEW()
	result &= dxfWriteParamDouble(hDxf, 21, 1/*g_GetVIEW()->ViewTop*/);
	result &= dxfWriteParamDouble(hDxf, 12, cx);
	result &= dxfWriteParamDouble(hDxf, 22, cy);
	result &= dxfWriteParamDouble(hDxf, 13,0);
	result &= dxfWriteParamDouble(hDxf, 23, 0);
	result &= dxfWriteParamDouble(hDxf, 14,1);
	result &= dxfWriteParamDouble(hDxf, 24,1);
	result &= dxfWriteParamDouble(hDxf, 15,0);
	result &= dxfWriteParamDouble(hDxf, 25,0);

	result &= dxfWriteParamDouble(hDxf, 16,0);
	result &= dxfWriteParamDouble(hDxf, 26,0);
	result &= dxfWriteParamDouble(hDxf, 36,1);

	result &= dxfWriteParamDouble(hDxf, 17,0);
	result &= dxfWriteParamDouble(hDxf, 27,0);
	result &= dxfWriteParamDouble(hDxf, 37,0);

	if(!result)
	{
		UnInitilizePDXF(hDxf);
		return FALSE;
	}
	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}


/*-------------------------------------------------------------------*
 |  dxfBlockBegin                                                    |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |      LPCTSTR	BlockName = block name                               |
 |      LPCTSTR LayerName = layer name                               |
 |      double bx = x position of base point                         |
 |      double by = y position of base point                         |
 |      char flags = flags                                           |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfBlockBegin(	HDXF hDxf, LPCTSTR BlockName, LPCTSTR LayerName, double bx, double by, char flags )
{
	PDXF	pDxf;
	BOOL	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is BLOCKS
	if(!(pDxf->Write.CurrentSection & SEC_BLOCKS))
	{
		// Current section is not BLOCKS
		UnInitilizePDXF(hDxf);
		return FALSE;
	}

	// Process new block ----------------
	if(pDxf->Write.CurrentSection & SEC_ENTITIES)
	{
		// Last block is not closed
		UnInitilizePDXF(hDxf);
		return FALSE;
	}
	else
		pDxf->Write.CurrentSection |= SEC_ENTITIES;

	// Write data to output file
	result = TRUE;

	result &= dxfWriteParamString(hDxf, 0, _T("BLOCK"));
	{ TCHAR hb[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle);
	  result &= dxfWriteParamString(hDxf, 5, hb); result &= dxfWriteParamString(hDxf, 330, _T("0")); }
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbEntity"));
	result &= dxfWriteParamString(hDxf, 8, LayerName);
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbBlockBegin"));
	result &= dxfWriteParamString(hDxf, 2, BlockName);
	result &= dxfWriteParamInteger(hDxf, 70, flags);
	result &= dxfWriteParamDouble(hDxf, 10, bx);
	result &= dxfWriteParamDouble(hDxf, 20, by);
	result &= dxfWriteParamDouble(hDxf, 30, 0.0);
	result &= dxfWriteParamString(hDxf, 3, BlockName);
	result &= dxfWriteParamString(hDxf, 1, _T(""));

	if(!result)
	{
		UnInitilizePDXF(hDxf);
		return FALSE;
	}

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}

/*-------------------------------------------------------------------*
 |  dxfBlockEnd                                                      |
 |  Inputs:                                                          |
 |      HDXF hDxf = handle to the openning DXF file structure        |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfBlockEnd( HDXF hDxf )
{
	PDXF	pDxf;
	BOOL	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is BLOCKS
	if(!(pDxf->Write.CurrentSection & SEC_BLOCKS))
	{
		// Current section is not BLOCKS
		UnInitilizePDXF(hDxf);
		return FALSE;
	}

	// Check if new block is began
	if(!(pDxf->Write.CurrentSection & SEC_ENTITIES))
	{
		// There is not any new block began
		UnInitilizePDXF(hDxf);
		return FALSE;
	}
	else
		pDxf->Write.CurrentSection = SEC_BLOCKS;

	// Write data to output file
	result = TRUE;

	result &= dxfWriteParamString(hDxf, 0, _T("ENDBLK"));
	{ TCHAR hb[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle);
	  result &= dxfWriteParamString(hDxf, 5, hb); result &= dxfWriteParamString(hDxf, 330, _T("0")); }
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbEntity"));
	result &= dxfWriteParamString(hDxf, 8, _T("0"));
	result &= dxfWriteParamString(hDxf, 100, _T("AcDbBlockEnd"));

	if(!result)
	{
		UnInitilizePDXF(hDxf);
		return FALSE;
	}

	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}


HDXF CCAD_IO::dxfCreateFile( LPCTSTR FileName)
{
	HDXF	hDxf;
	FILE*	pStream;
	PDXF	pDxf;

	if( (pStream = _tfopen( FileName, _T("wt") )) == NULL )
	{
		// Cannot create new file
		return NULL;
	}

	hDxf = (HDXF)GlobalAlloc(GHND, 65536);
	if(hDxf==NULL)
	{
		// GlobalAlloc error
		return NULL;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		GlobalFree(hDxf);
		return NULL;
	}
	pDxf->pStream = pStream;
	pDxf->Size = sizeof(DXF);
	pDxf->isWriteMode = TRUE;

	strcpy( pDxf->Write.CurrentLayer, "0" );
	strcpy( pDxf->Write.CurrentLine, "" ); // BYLAYER
	strcpy( pDxf->Write.CurrentTextStyle, "" );// STANDARD
	strcpy( pDxf->Write.CurrentDimStyle, "ClosedFilled");
	pDxf->Write.CurrentColor = 256; // ByLayer

	pDxf->Write.DoneSections = SEC_NOTSET;
	pDxf->Write.CurrentSection = SEC_NOTSET;
	pDxf->Write.DoneTableTypes = TAB_NOTSET;
	pDxf->Write.CurrentTableType = TAB_NOTSET;
	pDxf->Write.DimStylesNumber = 0;

	GlobalUnlock(hDxf);

	return hDxf;
}


BOOL CCAD_IO::UnInitilizePDXF(HDXF hDxf)
{
	// Unlock hDxf ----------------------
	GlobalUnlock(hDxf);
/*	if(!GlobalUnlock(hDxf) && (GetLastError()!=NO_ERROR))
	{
		// memory error
		return FALSE;
	}*/

	return TRUE;
}


HDXF CCAD_IO::dxfOpenFile( LPCTSTR FileName )
{
	HDXF	hDxf;
	FILE*	pStream;
//	char * chfilename  = StringToChar(FileName);

//FILE *fStream;
//errno_t e = _tfopen_s(&fStream, FileName, _T("rt,ccs=UNICODE")); // or ccs=UTF_8
//if (e == 0) m_bUTF_8 = true;
//if (e != 0) return NULL; // failed..CString sRead;


//	errno_t e = _tfopen_s(&pStream, FileName, _T("rt,ccs=UNICODE")); // or ccs=UTF_8
//	if (e == 0) m_bUTF_8 = true;
//	if (e != 0) return NULL; // failed..CString sRead;
	if( (pStream = _tfopen( FileName, _T("rb") )) == NULL )
	{
		// Cannot create new file
//		delete chfilename;
		return NULL;
	}

	hDxf = (HDXF)GlobalAlloc(GHND, sizeof(DXF));
	if(hDxf==NULL)
	{
		// GlobalAlloc error
//		delete chfilename;
		return NULL;
	}

	m_pDxf = (PDXF)GlobalLock(hDxf);
	if(m_pDxf==NULL)
	{
		// GlobalLock error
		GlobalFree(hDxf);
		return NULL;
	}
	m_pDxf->pStream = pStream;
	m_pDxf->Size = sizeof(DXF);
	m_pDxf->isWriteMode = FALSE;

	m_pDxf->Read.CurrentSection = SEC_NOTSET;
	m_pDxf->Read.CurrentTableType = TAB_NOTSET;
	m_pDxf->Read.isBlockOpen = FALSE;
	m_pDxf->Read.StoredStreamPos = 0;

  fseek(pStream, 0, SEEK_END);
	m_pDxf->Read.FileSize = ftell(pStream);
	rewind(pStream);

//	m_pDxf->Read.pHead = new char[m_pDxf->Read.FileSize];
//	m_pDxf->Read.BufferDataSize = fread(m_pDxf->Read.pHead, 1, m_pDxf->Read.FileSize, m_pDxf->pStream);
//	rewind(pStream);

	m_pDxf->Read.CurrentPos = 0;
	m_pDxf->Read.BufferPos = 0;
	m_pDxf->Read.BufferDataSize = fread(m_pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, m_pDxf->pStream);
/*	int nMax = m_pDxf->Read.BufferDataSize;
	WCHAR * wbuf = new WCHAR[nMax];
	MultiByteToWideChar(CP_UTF8,0,m_pDxf->Read.ReadBuffer,strlen(m_pDxf->Read.ReadBuffer)+1,wbuf,nMax);
	LPTSTR lpsz;
	wcsncpy(lpsz,wbuf,nMax);
*/
	GlobalUnlock(hDxf);
//	delete chfilename;
	return hDxf;
}

BOOL CCAD_IO::SaveDXFList(LPCTSTR stFilename,CPtrList * pDrawList,CDrawLinkArray * pDrawArr,CDPoint ptBase)
{
	HDXF		hDxf;
	PDXF		pDxf;

	hDxf = dxfCreateFile(stFilename);
	if((pDxf = InitilizePDXF(hDxf))==NULL)
	{
		return FALSE;
	}
//	setlocale(LC_ALL, "Korean"); // setlocale(LC_ALL, ".949"); 
	dxfWriteUniCode(hDxf);
// Header Section ------------------------------------------
	dxfSectionBegin(hDxf, SEC_HEADER);
	dxfSectionEnd(hDxf);
	// Tables Section ------------------------------------------
	dxfSectionBegin(hDxf, SEC_TABLES);

	//  LTYPE table type -------------------------
	dxfTableTypeBegin(hDxf, TAB_LTYPE);
	dxfTableTypeEnd(hDxf);
	//  LAYER table type -------------------------
	dxfTableTypeBegin(hDxf, TAB_LAYER);
	dxfTableTypeEnd(hDxf);
	dxfSectionEnd(hDxf);

	// Entities Section ----------------------------------------
	dxfSectionBegin(hDxf, SEC_ENTITIES);

	CDraw * pDraw;
	POSITION pos;
	pos = pDrawList->GetHeadPosition();
	while(pos != NULL)
	{
		pDraw = (CDraw*)pDrawList->GetNext(pos);
		pDraw->dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.LType[1].Name);
	}
	CLinePoint point;
	point.SetPoint(CDPoint(0,0));
	point.SetLayer(pDraw->GetLayer());
	point.SetColor(pDraw->GetColorNo());
	point.dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.LType[1].Name);
	dxfSectionEnd(hDxf);

	// Close dxf file
//	pDxf->Write.CurrentSection=SEC_NOTSET;
	dxfCloseFile(hDxf);
	UnInitilizePDXF(hDxf);
	return TRUE;
}

BOOL CCAD_IO::SaveDXFList_CL(LPCTSTR stFilename,CPtrList * pDrawList,CDrawLinkArray * pDrawArr,CDPoint ptBase,BOOL bptOnly)
{
	HDXF		hDxf;
	PDXF		pDxf;

	hDxf = dxfCreateFile(stFilename);
	if((pDxf = InitilizePDXF(hDxf))==NULL)
	{
		return FALSE;
	}
//	setlocale(LC_ALL, "Korean"); // setlocale(LC_ALL, ".949"); 
	dxfWriteUniCode(hDxf);
// Header Section ------------------------------------------
	dxfSectionBegin(hDxf, SEC_HEADER);
	dxfSectionEnd(hDxf);
	// Tables Section ------------------------------------------
	dxfSectionBegin(hDxf, SEC_TABLES);

	//  LTYPE table type -------------------------
	dxfTableTypeBegin(hDxf, TAB_LTYPE);
	dxfTableTypeEnd(hDxf);
	//  LAYER table type -------------------------
	dxfTableTypeBegin(hDxf, TAB_LAYER);
	dxfTableTypeEnd(hDxf);
	dxfSectionEnd(hDxf);

	// Entities Section ----------------------------------------
	dxfSectionBegin(hDxf, SEC_ENTITIES);

	CCl_Group * pGrp;
	CCl_Ele * pEle;
	POSITION pos;
	pos = pDrawList->GetHeadPosition();
	while(pos != NULL)
	{
		pGrp = (CCl_Group*)pDrawList->GetNext(pos);
		if(pGrp->GetPathType() == PATH_PUNCH)
		{
			int cnt = pGrp->GetCutSize();
			int noBrg = pGrp->GetCondition()->GetPunchBridgeNo();
			int noMain = cnt -1;
			int noCutBrg = noMain * noBrg;
			for(int i = 0; i < noBrg; i++)
			{
				// main
				pEle = pGrp->GetAtIndi(i*noMain,0);
				pEle->GetElement()->dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.Layer[0].Name);
				if(bptOnly == FALSE)
				{
					pEle = pEle->GetNext();
					while(pEle)
					{
						pEle->GetElement()->dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.Layer[0].Name);
						pEle = pEle->GetNext();
					}
					pEle = pGrp->GetAtIndi(noCutBrg,0);
					pEle = pEle->GetNext();
					while(pEle)
					{
						pEle->GetElement()->dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.Layer[0].Name);
						pEle = pEle->GetNext();
					}
				}
				// main
//bridge
				noCutBrg++;
			} // for bridge
		}
		else
		{
			pEle = pGrp->GetAtIndi(0,0);
			pEle->GetElement()->dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.Layer[0].Name);
			if(bptOnly == FALSE)
			{
				pEle = pEle->GetNext();
				while(pEle)
				{
					pEle->GetElement()->dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.Layer[0].Name);
					pEle = pEle->GetNext();
				}
			}
		}
	} // while

	CLinePoint point;
	point.SetPoint(CDPoint(0,0));
	point.SetLayer(pEle->GetElement()->GetLayer());
	point.SetColor(pEle->GetElement()->GetColorNo());
	point.dxfSaveLine(pDxf->pStream,pDrawArr->m_Table.LType[1].Name);
	dxfSectionEnd(hDxf);

	// Close dxf file
//	pDxf->Write.CurrentSection=SEC_NOTSET;
	dxfCloseFile(hDxf);
	UnInitilizePDXF(hDxf);
	return TRUE;
}

BOOL CCAD_IO::SaveDXF(LPCTSTR stFilename,CDrawLinkArray * pDrawArr)
{
	HDXF		hDxf;
	PDXF		pDxf;

	hDxf = dxfCreateFile(stFilename);
	if((pDxf = InitilizePDXF(hDxf))==NULL)
	{
		return FALSE;
	}
	m_dxfHandle = 0xFF;
	m_dxfCurrentTableHandle = 0;
//	setlocale(LC_ALL, "Korean");
	setlocale(LC_ALL, ".949");
	dxfWriteUniCode(hDxf);
// Header Section ------------------------------------------
	dxfSectionBegin(hDxf, SEC_HEADER);
	dxfAddZoomSize(hDxf,CDPoint(g_GetVIEW()->ViewLeft,g_GetVIEW()->ViewBottom),CDPoint(g_GetVIEW()->ViewRight,g_GetVIEW()->ViewTop));
	dxfSectionEnd(hDxf);
// Classes Section (AC1015 required, empty) ----------------
	dxfSectionBegin(hDxf, SEC_CLASSES);
	dxfSectionEnd(hDxf);
	// Tables Section ------------------------------------------
	dxfSectionBegin(hDxf, SEC_TABLES);

////////////////////VPORT table type with *Active record ---
	{
		PVIEW pV = g_GetVIEW();
		double vLeft = pV->ViewLeft, vBottom = pV->ViewBottom;
		double vRight = pV->ViewRight, vTop = pV->ViewTop;
		double cx = (vLeft + vRight) * 0.5;
		double cy = (vBottom + vTop) * 0.5;
		double vHeight = (vTop > vBottom) ? (vTop - vBottom) : 1.0;
		double aspect = (vHeight > 0.0) ? (vRight - vLeft) / vHeight : 1.0;
		dxfTableTypeBegin(hDxf, TAB_VPORT);
		dxfWriteParamInteger(hDxf, 70, 1);
		TCHAR szVH[20], szTO[20];
		_stprintf(szVH, _T("%X"), ++m_dxfHandle);
		_stprintf(szTO, _T("%X"), m_dxfCurrentTableHandle);
		dxfWriteParamString(hDxf, 0, _T("VPORT"));
		dxfWriteParamString(hDxf, 5, szVH);
		dxfWriteParamString(hDxf, 330, szTO);
		dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
		dxfWriteParamString(hDxf, 100, _T("AcDbViewportTableRecord"));
		dxfWriteParamString(hDxf, 2, _T("*Active"));
		dxfWriteParamInteger(hDxf, 70, 0);
		dxfWriteParamDouble(hDxf, 10, 0.0);
		dxfWriteParamDouble(hDxf, 20, 0.0);
		dxfWriteParamDouble(hDxf, 11, 1.0);
		dxfWriteParamDouble(hDxf, 21, 1.0);
		dxfWriteParamDouble(hDxf, 12, cx);
		dxfWriteParamDouble(hDxf, 22, cy);
		dxfWriteParamDouble(hDxf, 13, 0.0);
		dxfWriteParamDouble(hDxf, 23, 0.0);
		dxfWriteParamDouble(hDxf, 14, 1.0);
		dxfWriteParamDouble(hDxf, 24, 1.0);
		dxfWriteParamDouble(hDxf, 15, 0.0);
		dxfWriteParamDouble(hDxf, 25, 0.0);
		dxfWriteParamDouble(hDxf, 16, 0.0);
		dxfWriteParamDouble(hDxf, 26, 0.0);
		dxfWriteParamDouble(hDxf, 36, 1.0);
		dxfWriteParamDouble(hDxf, 17, 0.0);
		dxfWriteParamDouble(hDxf, 27, 0.0);
		dxfWriteParamDouble(hDxf, 37, 0.0);
		dxfWriteParamDouble(hDxf, 40, vHeight);
		dxfWriteParamDouble(hDxf, 41, aspect);
		dxfWriteParamDouble(hDxf, 42, 50.0);
		dxfWriteParamDouble(hDxf, 43, 0.0);
		dxfWriteParamDouble(hDxf, 44, 0.0);
		dxfWriteParamDouble(hDxf, 50, 0.0);
		dxfWriteParamDouble(hDxf, 51, 0.0);
		dxfWriteParamInteger(hDxf, 71, 0);
		dxfWriteParamInteger(hDxf, 72, 100);
		dxfWriteParamInteger(hDxf, 73, 1);
		dxfWriteParamInteger(hDxf, 74, 1);
		dxfWriteParamInteger(hDxf, 75, 0);
		dxfWriteParamInteger(hDxf, 76, 0);
		dxfWriteParamInteger(hDxf, 77, 0);
		dxfWriteParamInteger(hDxf, 78, 0);
		dxfTableTypeEnd(hDxf);
	}

/////////  LTYPE table type -------------------------
	DXFLTYPE	ltype;
	int noTable =	pDrawArr->m_Table.NumLTypes;
	dxfTableTypeBegin(hDxf, TAB_LTYPE);
	dxfWriteParamInteger(hDxf, 70, noTable + 2); // +2: ByBlock and ByLayer are mandatory in AC1015
	// Standard pseudo-linetypes required by AC1015 (must exist even if not explicitly referenced)
	{ DXFLTYPE stdLt; memset(&stdLt, 0, sizeof(stdLt)); _tcscpy(stdLt.Name, _T("ByBlock")); dxfAddLinetype(hDxf, &stdLt); }
	{ DXFLTYPE stdLt; memset(&stdLt, 0, sizeof(stdLt)); _tcscpy(stdLt.Name, _T("ByLayer")); dxfAddLinetype(hDxf, &stdLt); }
	for(int i=0;i<noTable;i++)
	{
		_tcscpy(ltype.Name, pDrawArr->m_Table.LType[i].Name);
		ltype.StandardFlags = pDrawArr->m_Table.LType[i].StandardFlags;
		_tcscpy(ltype.DescriptiveText, pDrawArr->m_Table.LType[i].DescriptiveText);
		ltype.ElementsNumber = pDrawArr->m_Table.LType[i].ElementsNumber;
		CopyMemory(ltype.Elements, pDrawArr->m_Table.LType[i].Elements, sizeof(double)*30);
		ltype.TotalPatternLength = pDrawArr->m_Table.LType[i].PatternLength;
		dxfAddLinetype(hDxf, &ltype);
	}
	dxfTableTypeEnd(hDxf);

/////////  LAYER table type -------------------------
	dxfTableTypeBegin(hDxf, TAB_LAYER);
	dxfWriteParamInteger(hDxf, 70, (int)pDrawArr->m_Table.NumLayers);
	for(unsigned int i=0; i<pDrawArr->m_Table.NumLayers; i++)
	{
		LTYPE	LType;
		TCHAR*	pLTypeName;
		LType.Objhandle = pDrawArr->m_Table.Layer[i].LineTypeObjhandle;
		pLTypeName = pDrawArr->GetLineTypeHandle(LType.Objhandle)->Name;
		dxfAddLayer(
			hDxf,
			pDrawArr->m_Table.Layer[i].Name,
			pDrawArr->m_Table.Layer[i].Color,
			pLTypeName
		);
	}
	dxfTableTypeEnd(hDxf);

/////////  STYLE table type (required for AC1015) -----------
	{
		int styleCount = (pDrawArr->m_Table.NumStyles > 0) ? (int)pDrawArr->m_Table.NumStyles : 1;
		dxfTableTypeBegin(hDxf, TAB_STYLE);
		dxfWriteParamInteger(hDxf, 70, styleCount);
		if(pDrawArr->m_Table.NumStyles > 0)
		{
			DXFSTYLE tstyle;
			for(unsigned int si=0; si<pDrawArr->m_Table.NumStyles; si++)
			{
				_tcscpy(tstyle.Name, pDrawArr->m_Table.Style[si].Name);
				_tcscpy(tstyle.PrimaryFontFilename, pDrawArr->m_Table.Style[si].PrimaryFontFilename);
				tstyle.StandardFlags = pDrawArr->m_Table.Style[si].StandardFlags;
				tstyle.TextGenerationFlags = pDrawArr->m_Table.Style[si].TextGenerationFlags;
				tstyle.FixedTextHeight = pDrawArr->m_Table.Style[si].FixedTextHeight;
				tstyle.WidthFactor = pDrawArr->m_Table.Style[si].WidthFactor;
				tstyle.Height = pDrawArr->m_Table.Style[si].LastHeightUsed;
				tstyle.ObliqueAngle = pDrawArr->m_Table.Style[si].ObliqueAngle;
				dxfAddTextStyle(hDxf, &tstyle);
			}
		}
		else
		{
			// default Standard style
			dxfWriteParamString(hDxf, 0, _T("STYLE"));
			{ TCHAR hb[16], ob[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle); _stprintf(ob, _T("%X"), m_dxfCurrentTableHandle);
			  dxfWriteParamString(hDxf, 5, hb); dxfWriteParamString(hDxf, 330, ob); }
			dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
			dxfWriteParamString(hDxf, 100, _T("AcDbTextStyleTableRecord"));
			dxfWriteParamString(hDxf, 2, _T("Standard"));
			dxfWriteParamInteger(hDxf, 70, 0);
			dxfWriteParamDouble(hDxf, 40, 0.0);
			dxfWriteParamDouble(hDxf, 41, 1.0);
			dxfWriteParamDouble(hDxf, 50, 0.0);
			dxfWriteParamInteger(hDxf, 71, 0);
			dxfWriteParamDouble(hDxf, 42, 0.2);
			dxfWriteParamString(hDxf, 3, _T("txt"));
			dxfWriteParamString(hDxf, 4, _T(""));
		}
		dxfTableTypeEnd(hDxf);
	}

/////////  VIEW table type (required, empty) ----------------
	dxfTableTypeBegin(hDxf, TAB_VIEW);
	dxfWriteParamInteger(hDxf, 70, 0);
	dxfTableTypeEnd(hDxf);

/////////  UCS table type (required, empty) -----------------
	dxfTableTypeBegin(hDxf, TAB_UCS);
	dxfWriteParamInteger(hDxf, 70, 0);
	dxfTableTypeEnd(hDxf);

////////////////////APPID table type -------------------------
	dxfTableTypeBegin(hDxf, TAB_APPID);
	dxfWriteParamInteger(hDxf, 70, 1); // ACAD is mandatory in AC1015
	dxfAddAppid(hDxf, _T("ACAD"), 0, NULL);
	dxfTableTypeEnd(hDxf);

/////////  DIMSTYLE table type (required) -------------------
	dxfTableTypeBegin(hDxf, TAB_DIMSTYLE);
	dxfWriteParamInteger(hDxf, 70, 1);
	dxfWriteParamString(hDxf, 100, _T("AcDbDimStyleTable"));
	dxfWriteParamInteger(hDxf, 71, 0);
	// DIMSTYLE record uses group code 105 (not 5) for handle in AC1015
	{
		TCHAR szDH[20], szDO[20];
		_stprintf(szDH, _T("%X"), ++m_dxfHandle);
		_stprintf(szDO, _T("%X"), m_dxfCurrentTableHandle);
		dxfWriteParamString(hDxf, 0, _T("DIMSTYLE"));
		dxfWriteParamString(hDxf, 105, szDH);
		dxfWriteParamString(hDxf, 330, szDO);
		dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
		dxfWriteParamString(hDxf, 100, _T("AcDbDimStyleTableRecord"));
		dxfWriteParamString(hDxf, 2, _T("ISO-25"));
		dxfWriteParamInteger(hDxf, 70, 0);
	}
	dxfTableTypeEnd(hDxf);

/////////  BLOCK_RECORD table type (required for AC1015) ----
	{
		// count: *Model_Space + *Paper_Space + user blocks
		int brCount = 2;
		CDrawLinkProperty * pBRcount = pDrawArr->GetAtBlock(0);
		while(pBRcount)
		{
			LPCTSTR bn = pBRcount->GetBlockName();
			if(_tcscmp(bn, _T("*Model_Space")) != 0 && _tcscmp(bn, _T("*Paper_Space")) != 0 &&
			   _tcscmp(bn, _T("*MODEL_SPACE")) != 0 && _tcscmp(bn, _T("*PAPER_SPACE")) != 0)
				brCount++;
			pBRcount = pBRcount->m_pNext;
		}
		dxfTableTypeBegin(hDxf, TAB_BLOCKRECORD);
		dxfWriteParamInteger(hDxf, 70, brCount);
		dxfWriteParamString(hDxf, 0, _T("BLOCK_RECORD"));
		{ TCHAR hb[16], ob[16]; _stprintf(hb, _T("%X"), ++m_dxfHandle); _stprintf(ob, _T("%X"), m_dxfCurrentTableHandle);
		  dxfWriteParamString(hDxf, 5, hb); dxfWriteParamString(hDxf, 330, ob); }
		dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
		dxfWriteParamString(hDxf, 100, _T("AcDbBlockTableRecord"));
		dxfWriteParamString(hDxf, 2, _T("*Model_Space"));
		dxfWriteParamString(hDxf, 0, _T("BLOCK_RECORD"));
		{ TCHAR hb2[16], ob2[16]; _stprintf(hb2, _T("%X"), ++m_dxfHandle); _stprintf(ob2, _T("%X"), m_dxfCurrentTableHandle);
		  dxfWriteParamString(hDxf, 5, hb2); dxfWriteParamString(hDxf, 330, ob2); }
		dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
		dxfWriteParamString(hDxf, 100, _T("AcDbBlockTableRecord"));
		dxfWriteParamString(hDxf, 2, _T("*Paper_Space"));
		CDrawLinkProperty * pBR = pDrawArr->GetAtBlock(0);
		while(pBR)
		{
			LPCTSTR bname = pBR->GetBlockName();
			if(_tcscmp(bname, _T("*Model_Space")) != 0 &&
			   _tcscmp(bname, _T("*Paper_Space")) != 0 &&
			   _tcscmp(bname, _T("*MODEL_SPACE")) != 0 &&
			   _tcscmp(bname, _T("*PAPER_SPACE")) != 0)
			{
				dxfWriteParamString(hDxf, 0, _T("BLOCK_RECORD"));
				{ TCHAR hb3[16], ob3[16]; _stprintf(hb3, _T("%X"), ++m_dxfHandle); _stprintf(ob3, _T("%X"), m_dxfCurrentTableHandle);
				  dxfWriteParamString(hDxf, 5, hb3); dxfWriteParamString(hDxf, 330, ob3); }
				dxfWriteParamString(hDxf, 100, _T("AcDbSymbolTableRecord"));
				dxfWriteParamString(hDxf, 100, _T("AcDbBlockTableRecord"));
				dxfWriteParamString(hDxf, 2, bname);
			}
			pBR = pBR->m_pNext;
		}
		dxfTableTypeEnd(hDxf);
	}

// Tables Section End------------------------------------------
	dxfSectionEnd(hDxf);


// Blocks Section ------------------------------------------
	CDraw * pDraw;
	LTYPE * pType;
	TCHAR * pName;
	dxfSectionBegin(hDxf, SEC_BLOCKS);

	// AC1015 requires *Model_Space and *Paper_Space block definitions
	// Check which special blocks are already in the list
	{
		BOOL bHasModel = FALSE, bHasPaper = FALSE;
		CDrawLinkProperty * pChk = pDrawArr->GetAtBlock(0);
		while(pChk)
		{
			LPCTSTR bn = pChk->GetBlockName();
			if(_tcscmp(bn, _T("*Model_Space")) == 0 || _tcscmp(bn, _T("*MODEL_SPACE")) == 0)
				bHasModel = TRUE;
			if(_tcscmp(bn, _T("*Paper_Space")) == 0 || _tcscmp(bn, _T("*PAPER_SPACE")) == 0)
				bHasPaper = TRUE;
			pChk = pChk->m_pNext;
		}
		if(!bHasModel)
		{
			dxfBlockBegin(hDxf, _T("*Model_Space"), _T("0"), 0.0, 0.0, 0);
			dxfBlockEnd(hDxf);
		}
		if(!bHasPaper)
		{
			dxfBlockBegin(hDxf, _T("*Paper_Space"), _T("0"), 0.0, 0.0, 0);
			dxfBlockEnd(hDxf);
		}
	}

	CDrawLinkProperty * pBlock;
	pBlock = pDrawArr->GetAtBlock(0);
	while(pBlock)
	{
		dxfBlockBegin(hDxf,pBlock->GetBlockName(),pBlock->GetName(),
			pBlock->GetOriginPoint().x,
			pBlock->GetOriginPoint().y,
			pBlock->GetBlockHeader()->Flags);

			pDraw = pBlock->GetHead()->GetAt(0);
			while(pDraw)
			{
				pType = pDraw->GetLineTypePoint();
				if(pType->Objhandle > 1)
					pName = pType->Name;
				else
					pName = NULL;
				pDraw->dxfSaveLine(pDxf->pStream,pName);
				pDraw = pDraw->m_pNext;
			}

		dxfBlockEnd(hDxf);
		pBlock = pBlock->m_pNext;
	}


	dxfSectionEnd(hDxf);
	// Entities Section ----------------------------------------
	dxfSectionBegin(hDxf, SEC_ENTITIES);
	CDrawLinkProperty * pGroup;
	pGroup = pDrawArr->GetAt(1);
	while(pGroup)
	{
		pDraw = pGroup->GetHead()->GetAt(0);
		while(pDraw)
		{
			pType = pDraw->GetLineTypePoint();
			if(pType->Objhandle > 1)
				pName = pType->Name;
			else
				pName = NULL;
			pDraw->dxfSaveLine(pDxf->pStream,pName);
			pDraw = pDraw->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}
	dxfSectionEnd(hDxf);

// Objects Section (required for AC1015) ------------------
	dxfSectionBegin(hDxf, SEC_OBJECTS);
	// AC1015 requires a root named objects dictionary
	{
		int hRootDict = ++m_dxfHandle;
		int hGroupDict = ++m_dxfHandle;
		TCHAR szH1[20], szH2[20];
		_stprintf(szH1, _T("%X"), hRootDict);
		_stprintf(szH2, _T("%X"), hGroupDict);
		dxfWriteParamString(hDxf, 0, _T("DICTIONARY"));
		dxfWriteParamString(hDxf, 5, szH1);
		dxfWriteParamString(hDxf, 330, _T("0"));
		dxfWriteParamString(hDxf, 100, _T("AcDbDictionary"));
		dxfWriteParamString(hDxf, 3, _T("ACAD_GROUP"));
		dxfWriteParamString(hDxf, 350, szH2);
		dxfWriteParamString(hDxf, 0, _T("DICTIONARY"));
		dxfWriteParamString(hDxf, 5, szH2);
		dxfWriteParamString(hDxf, 330, szH1);
		dxfWriteParamString(hDxf, 100, _T("AcDbDictionary"));
	}
	dxfSectionEnd(hDxf);

	// Close dxf file
//	pDxf->Write.CurrentSection=SEC_NOTSET;
	dxfCloseFile(hDxf);
	UnInitilizePDXF(hDxf);
	return TRUE;
}

BOOL CCAD_IO::SaveDXFAC1014(LPCTSTR stFilename, CDrawLinkArray* pDrawArr)
{
	HDXF hDxf;
	PDXF pDxf;
	hDxf = dxfCreateFile(stFilename);
	if((pDxf = InitilizePDXF(hDxf)) == NULL)
		return FALSE;
	setlocale(LC_ALL, ".949");
	dxfWriteUniCode(hDxf);
	FILE* pFile = pDxf->pStream;
	int h = 0x10;

	// HEADER
	_ftprintf(pFile, _T("0\nSECTION\n2\nHEADER\n"));
	_ftprintf(pFile, _T("9\n$ACADVER\n1\nAC1014\n"));
	_ftprintf(pFile, _T("9\n$INSBASE\n10\n0.0\n20\n0.0\n30\n0.0\n"));
	_ftprintf(pFile, _T("9\n$EXTMIN\n10\n%0.16f\n20\n%0.16f\n30\n0.0\n"),
		g_GetVIEW()->ViewLeft, g_GetVIEW()->ViewBottom);
	_ftprintf(pFile, _T("9\n$EXTMAX\n10\n%0.16f\n20\n%0.16f\n30\n0.0\n"),
		g_GetVIEW()->ViewRight, g_GetVIEW()->ViewTop);
	_ftprintf(pFile, _T("9\n$HANDSEED\n5\nFFFFF\n"));
	_ftprintf(pFile, _T("0\nENDSEC\n"));

	// TABLES
	_ftprintf(pFile, _T("0\nSECTION\n2\nTABLES\n"));

	// VPORT table (required in AC1014)
	{
		double vw = g_GetVIEW()->ViewRight - g_GetVIEW()->ViewLeft;
		double vh = g_GetVIEW()->ViewTop  - g_GetVIEW()->ViewBottom;
		double vcx = (g_GetVIEW()->ViewLeft + g_GetVIEW()->ViewRight) / 2.0;
		double vcy = (g_GetVIEW()->ViewBottom + g_GetVIEW()->ViewTop) / 2.0;
		if(vh <= 0.0) vh = 297.0;
		if(vw <= 0.0) vw = 420.0;
		double aspect = vw / vh;
		_ftprintf(pFile, _T("0\nTABLE\n2\nVPORT\n5\n%X\n100\nAcDbSymbolTable\n70\n1\n"), ++h);
		_ftprintf(pFile, _T("0\nVPORT\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbViewportTableRecord\n"), ++h);
		_ftprintf(pFile, _T("2\n*Active\n70\n0\n"));
		_ftprintf(pFile, _T("10\n0.0\n20\n0.0\n11\n1.0\n21\n1.0\n"));
		_ftprintf(pFile, _T("12\n%0.6f\n22\n%0.6f\n"), vcx, vcy);
		_ftprintf(pFile, _T("13\n0.0\n23\n0.0\n14\n10.0\n24\n10.0\n15\n10.0\n25\n10.0\n"));
		_ftprintf(pFile, _T("16\n0.0\n26\n0.0\n36\n1.0\n17\n0.0\n27\n0.0\n37\n0.0\n"));
		_ftprintf(pFile, _T("40\n%0.6f\n41\n%0.6f\n42\n50.0\n43\n0.0\n44\n4.0\n45\n%0.6f\n"), vh, aspect, vh);
		_ftprintf(pFile, _T("50\n0.0\n51\n0.0\n71\n0\n72\n1000\n73\n1\n74\n3\n75\n0\n76\n0\n77\n0\n78\n0\n"));
		_ftprintf(pFile, _T("0\nENDTAB\n"));
	}

	// LTYPE table: count user types excluding standard names
	int noLTypes = pDrawArr->m_Table.NumLTypes;
	int nRealLTypes = 3; // ByBlock + ByLayer + Continuous
	for(int i = 0; i < noLTypes; i++)
	{
		if(_tcsicmp(pDrawArr->m_Table.LType[i].Name, _T("BYBLOCK")) == 0) continue;
		if(_tcsicmp(pDrawArr->m_Table.LType[i].Name, _T("BYLAYER")) == 0) continue;
		if(_tcsicmp(pDrawArr->m_Table.LType[i].Name, _T("CONTINUOUS")) == 0) continue;
		nRealLTypes++;
	}
	_ftprintf(pFile, _T("0\nTABLE\n2\nLTYPE\n5\n%X\n100\nAcDbSymbolTable\n70\n%d\n"), ++h, nRealLTypes);
	_ftprintf(pFile, _T("0\nLTYPE\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbLinetypeTableRecord\n2\nByBlock\n70\n0\n3\n\n72\n65\n73\n0\n40\n0.0\n"), ++h);
	_ftprintf(pFile, _T("0\nLTYPE\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbLinetypeTableRecord\n2\nByLayer\n70\n0\n3\n\n72\n65\n73\n0\n40\n0.0\n"), ++h);
	_ftprintf(pFile, _T("0\nLTYPE\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbLinetypeTableRecord\n2\nContinuous\n70\n0\n3\nSolid line\n72\n65\n73\n0\n40\n0.0\n"), ++h);
	for(int i = 0; i < noLTypes; i++)
	{
		if(_tcsicmp(pDrawArr->m_Table.LType[i].Name, _T("BYBLOCK")) == 0) continue;
		if(_tcsicmp(pDrawArr->m_Table.LType[i].Name, _T("BYLAYER")) == 0) continue;
		if(_tcsicmp(pDrawArr->m_Table.LType[i].Name, _T("CONTINUOUS")) == 0) continue;
		_ftprintf(pFile, _T("0\nLTYPE\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbLinetypeTableRecord\n2\n%s\n70\n%d\n3\n%s\n72\n65\n73\n%d\n40\n%0.4f\n"),
			++h,
			pDrawArr->m_Table.LType[i].Name,
			pDrawArr->m_Table.LType[i].StandardFlags,
			pDrawArr->m_Table.LType[i].DescriptiveText,
			pDrawArr->m_Table.LType[i].ElementsNumber,
			pDrawArr->m_Table.LType[i].PatternLength);
		for(int j = 0; j < pDrawArr->m_Table.LType[i].ElementsNumber; j++)
			_ftprintf(pFile, _T("49\n%0.4f\n74\n0\n"), pDrawArr->m_Table.LType[i].Elements[j]);
	}
	_ftprintf(pFile, _T("0\nENDTAB\n"));

	// LAYER table
	{
		// Count layers, ensuring layer "0" is not duplicated
		int nLayers = 1; // layer "0" always written first
		for(unsigned int li = 0; li < pDrawArr->m_Table.NumLayers; li++)
			if(_tcscmp(pDrawArr->m_Table.Layer[li].Name, _T("0")) != 0) nLayers++;
		_ftprintf(pFile, _T("0\nTABLE\n2\nLAYER\n5\n%X\n100\nAcDbSymbolTable\n70\n%d\n"), ++h, nLayers);
		_ftprintf(pFile, _T("0\nLAYER\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbLayerTableRecord\n2\n0\n70\n0\n62\n7\n6\nContinuous\n"), ++h);
		for(unsigned int li = 0; li < pDrawArr->m_Table.NumLayers; li++)
		{
			if(_tcscmp(pDrawArr->m_Table.Layer[li].Name, _T("0")) == 0) continue;
			LTYPE ltRef;
			ltRef.Objhandle = pDrawArr->m_Table.Layer[li].LineTypeObjhandle;
			TCHAR* pLTypeName = pDrawArr->GetLineTypeHandle(ltRef.Objhandle)->Name;
			_ftprintf(pFile, _T("0\nLAYER\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbLayerTableRecord\n2\n%s\n70\n0\n62\n%d\n6\n%s\n"),
				++h,
				pDrawArr->m_Table.Layer[li].Name,
				pDrawArr->m_Table.Layer[li].Color,
				pLTypeName);
		}
		_ftprintf(pFile, _T("0\nENDTAB\n"));
	}

	// STYLE table
	_ftprintf(pFile, _T("0\nTABLE\n2\nSTYLE\n5\n%X\n100\nAcDbSymbolTable\n70\n1\n"), ++h);
	_ftprintf(pFile, _T("0\nSTYLE\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbTextStyleTableRecord\n2\nStandard\n70\n0\n40\n0.0\n41\n1.0\n50\n0.0\n71\n0\n42\n0.2\n3\ntxt\n4\n\n"), ++h);
	_ftprintf(pFile, _T("0\nENDTAB\n"));

	// VIEW table (empty)
	_ftprintf(pFile, _T("0\nTABLE\n2\nVIEW\n5\n%X\n100\nAcDbSymbolTable\n70\n0\n0\nENDTAB\n"), ++h);

	// UCS table (empty)
	_ftprintf(pFile, _T("0\nTABLE\n2\nUCS\n5\n%X\n100\nAcDbSymbolTable\n70\n0\n0\nENDTAB\n"), ++h);

	// APPID table (required; ACAD entry mandatory)
	_ftprintf(pFile, _T("0\nTABLE\n2\nAPPID\n5\n%X\n100\nAcDbSymbolTable\n70\n1\n"), ++h);
	_ftprintf(pFile, _T("0\nAPPID\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbRegAppTableRecord\n2\nACAD\n70\n0\n"), ++h);
	_ftprintf(pFile, _T("0\nENDTAB\n"));

	// DIMSTYLE table (required in AC1014; handle code is 105, not 5)
	_ftprintf(pFile, _T("0\nTABLE\n2\nDIMSTYLE\n5\n%X\n100\nAcDbSymbolTable\n70\n1\n"), ++h);
	_ftprintf(pFile, _T("0\nDIMSTYLE\n105\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbDimStyleTableRecord\n"), ++h);
	_ftprintf(pFile, _T("2\nStandard\n70\n0\n3\n\n4\n\n5\n\n6\n\n7\n\n"));
	_ftprintf(pFile, _T("40\n1.0\n41\n0.18\n42\n0.0625\n43\n0.38\n44\n0.18\n45\n0.0\n46\n0.0\n47\n0.0\n48\n0.0\n"));
	_ftprintf(pFile, _T("140\n0.18\n141\n0.09\n142\n0.0\n143\n25.4\n144\n1.0\n145\n0.0\n146\n1.0\n147\n0.09\n"));
	_ftprintf(pFile, _T("71\n0\n72\n0\n73\n0\n74\n0\n75\n0\n76\n0\n77\n1\n78\n8\n"));
	_ftprintf(pFile, _T("170\n0\n171\n2\n172\n0\n173\n0\n174\n0\n175\n0\n176\n0\n177\n0\n178\n0\n"));
	_ftprintf(pFile, _T("0\nENDTAB\n"));

	// BLOCK_RECORD table (required in AC1014+)
	{
		int nBlkRecs = 2; // *Model_Space + *Paper_Space
		CDrawLinkProperty* pBlkCnt = pDrawArr->GetAtBlock(0);
		while(pBlkCnt)
		{
			LPCTSTR bn = pBlkCnt->GetBlockName();
			if(_tcsicmp(bn, _T("*Model_Space")) != 0 && _tcsicmp(bn, _T("*MODEL_SPACE")) != 0 &&
			   _tcsicmp(bn, _T("*Paper_Space")) != 0 && _tcsicmp(bn, _T("*PAPER_SPACE")) != 0)
				nBlkRecs++;
			pBlkCnt = pBlkCnt->m_pNext;
		}
		_ftprintf(pFile, _T("0\nTABLE\n2\nBLOCK_RECORD\n5\n%X\n100\nAcDbSymbolTable\n70\n%d\n"), ++h, nBlkRecs);
		_ftprintf(pFile, _T("0\nBLOCK_RECORD\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbBlockTableRecord\n2\n*Model_Space\n"), ++h);
		_ftprintf(pFile, _T("0\nBLOCK_RECORD\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbBlockTableRecord\n2\n*Paper_Space\n"), ++h);
		CDrawLinkProperty* pBlkRec = pDrawArr->GetAtBlock(0);
		while(pBlkRec)
		{
			LPCTSTR bn = pBlkRec->GetBlockName();
			if(_tcsicmp(bn, _T("*Model_Space")) != 0 && _tcsicmp(bn, _T("*MODEL_SPACE")) != 0 &&
			   _tcsicmp(bn, _T("*Paper_Space")) != 0 && _tcsicmp(bn, _T("*PAPER_SPACE")) != 0)
				_ftprintf(pFile, _T("0\nBLOCK_RECORD\n5\n%X\n100\nAcDbSymbolTableRecord\n100\nAcDbBlockTableRecord\n2\n%s\n"),
					++h, bn);
			pBlkRec = pBlkRec->m_pNext;
		}
		_ftprintf(pFile, _T("0\nENDTAB\n"));
	}

	_ftprintf(pFile, _T("0\nENDSEC\n"));

	// BLOCKS
	_ftprintf(pFile, _T("0\nSECTION\n2\nBLOCKS\n"));
	{
		BOOL bHasModel = FALSE, bHasPaper = FALSE;
		CDrawLinkProperty* pChk = pDrawArr->GetAtBlock(0);
		while(pChk)
		{
			LPCTSTR bn = pChk->GetBlockName();
			if(_tcscmp(bn, _T("*Model_Space")) == 0 || _tcscmp(bn, _T("*MODEL_SPACE")) == 0) bHasModel = TRUE;
			if(_tcscmp(bn, _T("*Paper_Space")) == 0 || _tcscmp(bn, _T("*PAPER_SPACE")) == 0) bHasPaper = TRUE;
			pChk = pChk->m_pNext;
		}
		if(!bHasModel)
		{
			_ftprintf(pFile, _T("0\nBLOCK\n5\n%X\n100\nAcDbEntity\n8\n0\n100\nAcDbBlockBegin\n2\n*Model_Space\n70\n0\n10\n0.0\n20\n0.0\n30\n0.0\n3\n*Model_Space\n1\n\n"), ++h);
			_ftprintf(pFile, _T("0\nENDBLK\n5\n%X\n100\nAcDbEntity\n8\n0\n100\nAcDbBlockEnd\n"), ++h);
		}
		if(!bHasPaper)
		{
			_ftprintf(pFile, _T("0\nBLOCK\n5\n%X\n100\nAcDbEntity\n8\n0\n100\nAcDbBlockBegin\n2\n*Paper_Space\n70\n0\n10\n0.0\n20\n0.0\n30\n0.0\n3\n*Paper_Space\n1\n\n"), ++h);
			_ftprintf(pFile, _T("0\nENDBLK\n5\n%X\n100\nAcDbEntity\n8\n0\n100\nAcDbBlockEnd\n"), ++h);
		}
	}
	CDraw* pDraw;
	LTYPE* pType;
	TCHAR* pName;
	CDrawLinkProperty* pBlock = pDrawArr->GetAtBlock(0);
	while(pBlock)
	{
		_ftprintf(pFile, _T("0\nBLOCK\n5\n%X\n100\nAcDbEntity\n8\n%s\n100\nAcDbBlockBegin\n2\n%s\n70\n%d\n10\n%0.16f\n20\n%0.16f\n30\n0.0\n3\n%s\n1\n\n"),
			++h, pBlock->GetName(), pBlock->GetBlockName(),
			pBlock->GetBlockHeader()->Flags,
			pBlock->GetOriginPoint().x, pBlock->GetOriginPoint().y,
			pBlock->GetBlockName());
		pDraw = pBlock->GetHead()->GetAt(0);
		while(pDraw)
		{
			pType = pDraw->GetLineTypePoint();
			pName = (pType->Objhandle > 1) ? pType->Name : NULL;
			pDraw->dxfSaveLine(pFile, pName);
			pDraw = pDraw->m_pNext;
		}
		_ftprintf(pFile, _T("0\nENDBLK\n5\n%X\n100\nAcDbEntity\n8\n0\n100\nAcDbBlockEnd\n"), ++h);
		pBlock = pBlock->m_pNext;
	}
	_ftprintf(pFile, _T("0\nENDSEC\n"));

	// ENTITIES
	_ftprintf(pFile, _T("0\nSECTION\n2\nENTITIES\n"));
	CDrawLinkProperty* pGroup = pDrawArr->GetAt(1);
	while(pGroup)
	{
		pDraw = pGroup->GetHead()->GetAt(0);
		while(pDraw)
		{
			pType = pDraw->GetLineTypePoint();
			pName = (pType->Objhandle > 1) ? pType->Name : NULL;
			pDraw->dxfSaveLine(pFile, pName);
			pDraw = pDraw->m_pNext;
		}
		pGroup = pGroup->m_pNext;
	}
	_ftprintf(pFile, _T("0\nENDSEC\n"));

	// OBJECTS section (required in AC1014: named-object dictionary + group dict)
	_ftprintf(pFile, _T("0\nSECTION\n2\nOBJECTS\n"));
	_ftprintf(pFile, _T("0\nDICTIONARY\n5\n%X\n100\nAcDbDictionary\n3\nACAD_GROUP\n350\n%X\n"), ++h, h + 1);
	_ftprintf(pFile, _T("0\nDICTIONARY\n5\n%X\n100\nAcDbDictionary\n"), ++h);
	_ftprintf(pFile, _T("0\nENDSEC\n"));

	_ftprintf(pFile, _T("0\nEOF\n"));

	dxfCloseFile(hDxf);
	UnInitilizePDXF(hDxf);
	return TRUE;
}

/*
size_t UnicodeToUTF8(wchar_t uc, char* UTF8)
{
         size_t tRequiredSize = 0;
 
         if (uc <= 0x7f)
         {
                  if( NULL != UTF8 )
                  {
                           UTF8[0] = (char) uc;
                           UTF8[1] = (char) '\0';
                  }
                  tRequiredSize = 1;
         }
         else if (uc <= 0x7ff)
         {
                  if( NULL != UTF8 )
                  {
                           UTF8[0] = (char)(0xc0 + uc / (0x01 << 6));
                           UTF8[1] = (char)(0x80 + uc % (0x01 << 6));
                           UTF8[2] = (char) '\0';
                  }
                  tRequiredSize = 2;
         }
         else if (uc <= 0xffff)
         {
                  if( NULL != UTF8 )
                  {
                           UTF8[0] = (char)(0xe0 + uc / (0x01 <<12));
                           UTF8[1] = (char)(0x80 + uc / (0x01 << 6) % (0x01 << 6));
                           UTF8[2] = (char)(0x80 + uc % (0x01 << 6));
                           UTF8[3] = (char) '\0';
                  }
                  tRequiredSize = 3;
         }
 
         return tRequiredSize;
}
size_t UTF8ToUnicode(char* UTF8, wchar_t& uc)
{
        size_t tRequiredSize = 0;
 
        uc = 0x0000;

        // ASCII byte 
        if( 0 == (UTF8[0] & 0x80) )
        {
               uc = UTF8[0];
               tRequiredSize = 1;
        }
        else // Start byte for 2byte
        if( 0xC0 == (UTF8[0] & 0xE0) &&
               0x80 == (UTF8[1] & 0xC0) )
        {
               uc += (UTF8[0] & 0x1F) << 6;
               uc += (UTF8[1] & 0x3F) << 0;
               tRequiredSize = 2;
        }
        else // Start byte for 3byte
        if( 0xE0 == (UTF8[0] & 0xE0) &&
               0x80 == (UTF8[1] & 0xC0) &&
               0x80 == (UTF8[2] & 0xC0) )
        {
               uc += (UTF8[0] & 0x1F) << 12;
               uc += (UTF8[1] & 0x3F) << 6;
               uc += (UTF8[2] & 0x3F) << 0;
               tRequiredSize = 3;
        }
        else
        {
               // Invalid case
               assert(false);
        }
 
        return tRequiredSize;
}

size_t UnicodeStrToUTF8Str(wchar_t *szUni,char *szUTF8)
{
         size_t tRequiredSize = 0;
 
         int i=0;
         for(i=0;szUni[i];i++)
         {
                  size_t tSize = 0;
                  if( NULL != szUTF8 )
                           tSize = UnicodeToUTF8(szUni[i], szUTF8 + tRequiredSize);
                  else
                           tSize = UnicodeToUTF8(szUni[i], NULL);
                  tRequiredSize += tSize;
         }
         return tRequiredSize;
}
 
size_t UTF8StrToUnicodeStr(char* szUTF8, size_t tUTF8Len, wchar_t* szUni)
{
         size_t tReadPos = 0;
 
         size_t i=0;
         for(i=0; tReadPos<tUTF8Len; i++)
         {
                  wchar_t tTempUnicodeChar = 0;
                  size_t tSize = UTF8ToUnicode(szUTF8 + tReadPos, tTempUnicodeChar);
                  if( NULL != szUni )
                           szUni[i] = tTempUnicodeChar;
                  tReadPos += tSize;
         }
         return i;
}

*/
BOOL CCAD_IO::LoadDXF(LPCTSTR stFilename,CDrawLinkArray * pDrawArr)
{
	HDXF		hDxf;
	PDXF		pDxf;
	CDrawLinkArray * pDrawing;
	DWORD		dwCurrentSection;
	DWORD		dwCurrentTableType;

	DXFDIMSTYLE	DxfDimStyle;
	DXFLAYER	DxfLayer;
	DXFLTYPE	DxfLType;
	DXFSTYLE	DxfStyle;
	DIMSTYLE	DimStyle;
	LAYER		Layer;
	LTYPE		LType;
	STYLE		Style;
	pDrawing = pDrawArr;

	CProgressDlg ProgDlg;
	ProgDlg.Create(pDrawArr->GetMainView());
	ProgDlg.SetRange(0, 100);
	m_hProgWnd = ProgDlg.m_hWnd;
	m_ProgPercent = 0;
	SendMessage(m_hProgWnd, WM_PROGRESS, m_ProgPercent, 0);

	hDxf = dxfOpenFile(stFilename);
	if((pDxf = InitilizePDXF(hDxf))==NULL)
	{
//		ProgDlg.DestroyWindow();
		return FALSE;
	}
#ifdef _DEBUG
		clock_t start_time, end_time; 
		start_time = clock();
#endif

	pDrawArr->LastObjhandle =15;
UINT cnt = 0;

		// Initialize Progressbar
// Set Progress Percent to 100
//	m_ProgPercent = 100;
//	SendMessage(m_hProgWnd, WM_PROGRESS, m_ProgPercent, 0);
	BOOL rt = dxfDecision(hDxf);
	if(rt == TRUE)
	{
		dwCurrentSection = dxfFindNextSection(hDxf);
		while(dwCurrentSection!=SEC_NOTSET)
		{
			switch(dwCurrentSection)
			{
				case SEC_HEADER:	// Header Section
				{
					if(dxfReadHeader(hDxf) == FALSE)
						return FALSE;
				 TRACE(_T("case SEC_HEADER:\n"));  
				}break;

				case SEC_TABLES:	// Tables Section
				{
					do{
						if((dwCurrentTableType = dxf_FindNextTableType(hDxf))==TAB_NOTSET)
							break;
						switch(dwCurrentTableType)
						{
						case TAB_DIMSTYLE:	// DimStyle TableType
							do{
								if(dxfReadTableType(hDxf, &DxfDimStyle)!=TAB_DIMSTYLE)
									break;

								_tcscpy_s(DimStyle.Name, _countof(DimStyle.Name),DxfDimStyle.Name);
								DimStyle.StandardFlags = DxfDimStyle.StandardFlags;
								DimStyle.dimasz = DxfDimStyle.DIMASZ;
								_tcscpy(DimStyle.dimblk1, DxfDimStyle.DIMBLK1);
								_tcscpy(DimStyle.dimblk2, DxfDimStyle.DIMBLK2);
								DimStyle.dimclrd = DxfDimStyle.DIMCLRD;
								DimStyle.dimclre = DxfDimStyle.DIMCLRE;
								DimStyle.dimclrt = DxfDimStyle.DIMCLRT;
								DimStyle.dimdle = DxfDimStyle.DIMDLE;
								DimStyle.dimexe = DxfDimStyle.DIMEXE;
								DimStyle.dimexo = DxfDimStyle.DIMEXO;
								DimStyle.dimgap = DxfDimStyle.DIMGAP;
								DimStyle.dimtxt = DxfDimStyle.DIMTXT;
								DimStyle.dimtad = DxfDimStyle.DIMTAD;

								_tcscpy(Style.Name, DxfDimStyle.DIMTXSTY);
								if(pDrawing->FindTableType(TAB_STYLE, FIND_BYNAME, &Style)>0)
									DimStyle.dimtxstyObjhandle = Style.Objhandle;
								else
								{
									// Text style is unavailable
									// Using default text style
								}

								drwAddTableType(pDrawing, TAB_DIMSTYLE, &DimStyle);
							} while(dxfGetCurrentTableType(hDxf)==TAB_DIMSTYLE);
							break;

						case TAB_LAYER:		// Layer TableType
							do{
								if(dxfReadTableType(hDxf, &DxfLayer)!=TAB_LAYER)
									break;


		/*
		int nMax = m_pDxf->Read.BufferDataSize;
			WCHAR * wbuf = new WCHAR[nMax];
			MultiByteToWideChar(CP_UTF8,0,m_pDxf->Read.ReadBuffer,strlen(m_pDxf->Read.ReadBuffer)+1,wbuf,nMax);
			LPTSTR lpsz;
			wcsncpy(lpsz,wbuf,nMax);

		*/
						_tcscpy(Layer.Name, DxfLayer.Name);
						Layer.StandardFlags = DxfLayer.StandardFlags;
						Layer.Color = DxfLayer.Color;
		//						Layer.LineWeight = DxfLayer.LineWeight;
		//						Layer.PlotFlag = DxfLayer.PlotFlag;
								Layer.PlotStyleObjhandle;


		/*				wchar_t strUnicode[256] = {0,};
						char	strUTF8[256] = {0,};
						strcpy_s(strUTF8,256,"utf-8글자..");// 이건 사실 멀티바이트지만 UTF8이라고 생각해주세요 -_-;;
						int nLen = MultiByteToWideChar(CP_UTF8, 0, strUTF8, strlen(strUTF8), NULL, NULL);
						MultiByteToWideChar(CP_UTF8, 0, strUTF8, strlen(strUTF8), strUnicode, nLen);
		//	CString strUTF8 = CW2A(L"유니코드를 UTF8로변환",CP_UTF8);
		*/

								_tcscpy(LType.Name, DxfLayer.LineType);
								if(pDrawing->FindTableType(TAB_LTYPE, FIND_BYNAME, &LType)>0)
									Layer.LineTypeObjhandle = LType.Objhandle;
								else
								{
									// Line type is unavailable
									dxfCloseFile(hDxf);
									return FALSE;
								}

								drwAddTableType(pDrawing, TAB_LAYER, &Layer);
							} while(dxfGetCurrentTableType(hDxf)==TAB_LAYER);
							break;

						case TAB_LTYPE:		// LType TableType
							do{
								if(dxfReadTableType(hDxf, &DxfLType)!=TAB_LTYPE)
									break;

								_tcscpy(LType.Name, DxfLType.Name);
								LType.StandardFlags = DxfLType.StandardFlags;
								_tcscpy(LType.DescriptiveText, DxfLType.DescriptiveText);
								LType.ElementsNumber = DxfLType.ElementsNumber;
								memcpy(LType.Elements, DxfLType.Elements, sizeof(double)*30);			// Line Elements (Max=30)
								LType.PatternLength = DxfLType.TotalPatternLength;

								drwAddTableType(pDrawing, TAB_LTYPE, &LType);
							} while(dxfGetCurrentTableType(hDxf)==TAB_LTYPE);
							break;

						case TAB_STYLE:		// Style TableType
							do{
								if(dxfReadTableType(hDxf, &DxfStyle)!=TAB_STYLE)
									break;

								_tcscpy(Style.Name, DxfStyle.Name);
								Style.StandardFlags = DxfStyle.StandardFlags;
								Style.TextGenerationFlags = DxfStyle.TextGenerationFlags;
								_tcscpy(Style.PrimaryFontFilename, DxfStyle.PrimaryFontFilename);
		//						_tcscpy(Style.BigFontFilename, DxfStyle.BigFontFilename);
								Style.ObliqueAngle = DxfStyle.ObliqueAngle;
								Style.FixedTextHeight = DxfStyle.FixedTextHeight;
								Style.WidthFactor = DxfStyle.WidthFactor;
								Style.LastHeightUsed = DxfStyle.Height;

								drwAddTableType(pDrawing, TAB_STYLE, &Style);
							} while(dxfGetCurrentTableType(hDxf)==TAB_STYLE);
							break;
						}

					} while(dxfGetCurrentSection(hDxf)==SEC_TABLES);
		#ifdef _DEBUG
				end_time = clock();
				 TRACE(_T(" Time to SEC_TABLES : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
		#endif
				}break;
				case SEC_BLOCKS:	// Blocks Section
				{
					DXFBLOCKHEADER	DxfBlockHeader;
					BLOCKHEADER		BlockHeader;
					OBJHANDLE		BlockObjhandle1;
					do{
						if(dxfFindBlockHeader(hDxf, &DxfBlockHeader))
						{
							// Adding new block
							ZeroMemory(&BlockHeader, sizeof(BLOCKHEADER));
							_tcscpy(BlockHeader.Name, DxfBlockHeader.Name);
							BlockHeader.Flags = DxfBlockHeader.Flags;
							BlockHeader.BasePoint = DxfBlockHeader.BasePoint;

							_tcscpy(Layer.Name, DxfBlockHeader.LayerName);
							if(pDrawing->FindTableType(TAB_LAYER, FIND_BYNAME, &Layer)>0)
								BlockHeader.LayerObjhandle = Layer.Objhandle;
							else
							{
								// Layer is unavailable
								// Using default layer "0"
							}
							BlockObjhandle1 = pDrawing->AddBlockHeader(BlockHeader);

							// Add new block's entities data
							dxfReadEntitiesDataFromFile(pDrawing, pDxf, BlockObjhandle1);
						}
						else
							break;
					} while(dxfGetCurrentSection(hDxf)==SEC_BLOCKS);
					if(m_bNotFindBlock == true)
						pDrawing->BlockRecovery();
		#ifdef _DEBUG
				end_time = clock();
				 TRACE(_T(" End Time to SEC_BLOCKS : %f\n"),((double)(end_time-start_time)) / CLOCKS_PER_SEC);  
		#endif
					}break;

				case SEC_ENTITIES:	// Entities Section
				{
					if(m_ver > 2000)
					{
						CDrawLinkProperty * pBlock,* pIns;
						pBlock = pDrawing->GetAtBlock(0);
						int size = pDrawing->GetSizeBlock();
						CDraw * pDraw;
						int i=0;
						while(pBlock)
						{
							pDraw = pBlock->GetHead()->GetAt(0);
							while(pDraw)
							{
								if(pDraw->GetShapeType() == ENT_INSERT)
								{
									if(((CInsert*)pDraw)->GetBlock() == NULL)
									{
										pIns = pDrawing->FindBlockName(((CInsert*)pDraw)->GetBlockData().BlockName);
										if(pIns == NULL)
										{
											 TRACE(_T(" case SEC_ENTITIES: Insert = NULL\n"));  
										}
										else
										{
										((CInsert*)pDraw)->SetBlock(pIns);
										_tcscpy(((CInsert*)pDraw)->m_blockHeader.Name,pIns->GetBlockName());
										}
									}
								}
								pDraw = pDraw->m_pNext;
							}
							i++;
							pBlock = pBlock->m_pNext;
						}
					}
					dxfReadEntitiesDataFromFile(pDrawing, pDxf, 0);
				}break;
			}
			dwCurrentSection = dxfFindNextSection(hDxf);
		}
		pDrawing->MoveDXF_Recovery();
	}
#ifdef _DEBUG
		end_time = clock();
		 TRACE(_T(" Time to Loading dxf : %f\n"),((double
			 )(end_time-start_time)) / CLOCKS_PER_SEC);  
#endif

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	// Close dxf file
	if(!dxfCloseFile(hDxf))
	{
		return FALSE;
	}

//		ProgDlg.DestroyWindow();
	// UnInitilize pDrawing -----------------
	return TRUE;
}

void CCAD_IO::ReadLineUniCode( PDXF pDxf,  LPTSTR valuestr)
{
	char ch;
	int  i = 0;
//	valuestr.Empty();
/*	if(ch = fgetc(pDxf->pStream)==0x0a)
		ch = fgetc(pDxf->pStream);
	while(!feof(pDxf->pStream))
	{
		if(ch==0x0a)
		{
			valuestr[i]=0;
			break;
		}
		valuestr[i++] = ch;
		ch = fgetc(pDxf->pStream);
	}*/
	char sRead[2048];
	memset(sRead,0,sizeof(char)*2048);
	bool bhan = false;
	while(pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
		ch = pDxf->Read.ReadBuffer[pDxf->Read.CurrentPos-pDxf->Read.BufferPos];
		if(ch==0x0d)
		{
			sRead[i]=0;
			break;
		}
		if(ch & 0x80)
		{
			bhan = true;
			sRead[i++] = ch;
		}
		else
			sRead[i++] = ch;

		pDxf->Read.CurrentPos++;
		if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
		{
			pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
			pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
		}
	}

	pDxf->Read.CurrentPos++;
	if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
	{
		pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
		pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
	}

	ch = pDxf->Read.ReadBuffer[pDxf->Read.CurrentPos-pDxf->Read.BufferPos];
	if(ch==0x0a)
	{
		pDxf->Read.CurrentPos++;
		if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
		{
			pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
			pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
		}
	}

//	int len = MultiByteToWideChar(CP_ACP,0,sRead,strlen(sRead),NULL,NULL);
/*	char sTemp[2048] = "하측냉각";
	int len1 = strlen(sTemp)+1;
	size_t convertedChars = 0;
	mbstowcs_s(&convertedChars, valuestr, len1, sTemp, _TRUNCATE);
*/
	// Branch on m_bUTF_8 (set in dxfReadHeader based on $ACADVER)
	if(m_bUTF_8)
	{
		int nNeeded = MultiByteToWideChar(CP_UTF8, 0, sRead, -1, NULL, 0);
		if(nNeeded > 0 && nNeeded <= 2048)
		{
			WCHAR wbuf[2048];
			MultiByteToWideChar(CP_UTF8, 0, sRead, -1, wbuf, nNeeded);
#ifdef _UNICODE
			_tcscpy(valuestr, wbuf);
#else
			WideCharToMultiByte(949, 0, wbuf, -1, valuestr, 2048, NULL, NULL);
#endif
		}
		else
		{
			USES_CONVERSION;
			_tcscpy(valuestr, A2W(sRead));
		}
	}
	else
	{
		USES_CONVERSION;
		_tcscpy(valuestr, A2W(sRead));
	}
//  valuestr.Format(_T("%s"), buff);
}
BOOL CCAD_IO::ReadLine( PDXF pDxf,  LPTSTR valuestr)
{
	char ch;
	int  i = 0;
//	valuestr.Empty();
/*	if(ch = fgetc(pDxf->pStream)==0x0a)
		ch = fgetc(pDxf->pStream);
	while(!feof(pDxf->pStream))
	{
		if(ch==0x0a)
		{
			valuestr[i]=0;
			break;
		}
		valuestr[i++] = ch;
		ch = fgetc(pDxf->pStream);
	}*/
	char sRead[2048];
	int size = sizeof(char)*2048;
	memset(sRead,0,sizeof(char)*2048);
	while(pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
		ch = pDxf->Read.ReadBuffer[pDxf->Read.CurrentPos-pDxf->Read.BufferPos];
		if(ch==0x0d)
		{
			sRead[i]=0;
			break;
		}
		sRead[i++] = ch;
		pDxf->Read.CurrentPos++;
		if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
		{
			pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
			pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
		}
	}

	pDxf->Read.CurrentPos++;
	if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
	{
		pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
		pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
	}

	ch = pDxf->Read.ReadBuffer[pDxf->Read.CurrentPos-pDxf->Read.BufferPos];
	if(ch==0x0a)
	{
		pDxf->Read.CurrentPos++;
		if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
		{
			pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
			pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
		}
	}

//	int len = MultiByteToWideChar(CP_ACP,0,sRead,strlen(sRead),NULL,NULL);
//	char sTemp[2048] = "유니코드다";
	int len = strlen(sRead)+1;
//	memcpy(valuestr,sRead,sizeof(sRead)+1);
	size_t convertedChars = 0;
	mbstowcs_s(&convertedChars, valuestr, len, sRead, _TRUNCATE);
	return TRUE;
}
#if 0
void CCAD_IO::ReadLine( PDXF pDxf,  LPTSTR   valuestr )
{
	char ch;
	int  i = 0;
/*	if(ch = fgetc(pDxf->pStream)==0x0a)
		ch = fgetc(pDxf->pStream);
	while(!feof(pDxf->pStream))
	{
		if(ch==0x0a)
		{
			valuestr[i]=0;
			break;
		}
		valuestr[i++] = ch;
		ch = fgetc(pDxf->pStream);
	}*/
	while(pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
		ch = pDxf->Read.pHead[pDxf->Read.CurrentPos];
		if(ch==0x0d)
		{
			valuestr[i]=0;
			break;
		}

		valuestr[i++] = ch;
		pDxf->Read.CurrentPos++;
	}

	pDxf->Read.CurrentPos++;

	ch = pDxf->Read.pHead[pDxf->Read.CurrentPos];
	if(ch==0x0a)
	{
		pDxf->Read.CurrentPos++;
	}
}
#endif
/*-------------------------------------------------------------------*
 |  dxfStorePos                                                      |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |  Output: TRUE if found else FALSE                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfStorePos( PDXF pDxf )
{
	if(pDxf==NULL)
		return FALSE;

	pDxf->Read.StoredStreamPos = pDxf->Read.CurrentPos/*ftell(pDxf->pStream)*/;

	return TRUE;
}

/*-------------------------------------------------------------------*
 |  dxfRestorePos                                                    |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |  Output: TRUE if found else FALSE                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::dxfRestorePos( PDXF pDxf )
{
	if(pDxf==NULL)
		return FALSE;

	pDxf->Read.CurrentPos = pDxf->Read.StoredStreamPos;
	if(((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)<0) || ((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize))
	{
		fseek(pDxf->pStream, pDxf->Read.StoredStreamPos, SEEK_SET);
		pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
		pDxf->Read.BufferPos = pDxf->Read.StoredStreamPos;
	}

	return TRUE;
}

BOOL CCAD_IO::dxfReadParam( HDXF hDxf, int& GroupCode, LPTSTR valuestr )
{
	PDXF	pDxf;

	if( hDxf == NULL )
	{
		// No DXF file is open
		return FALSE;
	}

	pDxf = (PDXF)GlobalLock(hDxf);
	if(pDxf==NULL)
	{
		// GlobalLock error
		return FALSE;
	}

/*	if(fscanf(pDxf->pStream, "%d", &GroupCode)<=0)
	{
		// file read error
		return FALSE;
	}

	ReadLine(pDxf, valuestr);
*/
	TCHAR strGroupCode[32];
	ReadLine(pDxf, strGroupCode);
	GroupCode = _tstoi(strGroupCode);
	ReadLine(pDxf, valuestr);

	// Unlock hDxf ----------------------
	GlobalUnlock(hDxf);

	return TRUE;
}

BOOL CCAD_IO::dxfReadHeader(HDXF hDxf)
{
	// $ACADVER and $DWGCODEPAGE are both read; UTF-8 is decided after both are known.
	// AC1021+ (AutoCAD 2007+) always stores text as UTF-8 regardless of $DWGCODEPAGE.
	BOOL rt;
	bool bGotVer      = false;
	bool bGotCodePage = false;

	rt = dxfReadParam(hDxf,GCode,strValue);
	while(_tcscmp(strValue,_T("ENDSEC")) != 0)
	{
		if(_tcscmp(strValue,_T("$ACADVER")) == 0)
		{
			rt = dxfReadParam(hDxf,GCode,strValue);
			if     (_tcscmp(strValue,_T("AC1014")) == 0) m_ver = 14;
			else if(_tcscmp(strValue,_T("AC1015")) == 0) m_ver = 2000;
			else if(_tcscmp(strValue,_T("AC1018")) == 0) m_ver = 2004;
			else if(_tcscmp(strValue,_T("AC1021")) == 0) m_ver = 2007;
			else if(_tcscmp(strValue,_T("AC1024")) == 0) m_ver = 2010;
			else if(_tcscmp(strValue,_T("AC1027")) == 0) m_ver = 2013;
			else if(_tcscmp(strValue,_T("AC1032")) == 0) m_ver = 2018;
			else if(_tcscmp(strValue,_T("AC1037")) == 0) m_ver = 2021;
			else
			{
				// Unknown version string: compare numeric part; >=1021 => UTF-8
				int nAcVer = 0;
				if(strValue[0]==_T('A') && strValue[1]==_T('C'))
					nAcVer = _tstoi(strValue+2);
				m_ver = (nAcVer >= 1021) ? 2007 : 2000;
			}
			bGotVer = true;
		}
		else if(_tcscmp(strValue,_T("$DWGCODEPAGE")) == 0)
		{
			rt = dxfReadParam(hDxf,GCode,strValue); // read value (unused; UTF-8 decision is based on m_ver)
			bGotCodePage = true;
		}

		if(bGotVer && bGotCodePage) break;

		rt = dxfReadParam(hDxf,GCode,strValue);
	}

	// UTF-8 decision: AC1021+ always UTF-8
	m_bUTF_8 = (m_ver >= 2007);

	return TRUE;
}

BOOL CCAD_IO::dxfDecision( HDXF hDxf )
{
	BOOL rt = TRUE;
	char ch;
	int  i = 0;
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	int cnt = 0;
	char sRead[2048];
	int size = sizeof(char)*2048;
	memset(sRead,0,sizeof(char)*2048);
	while(pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
		ch = pDxf->Read.ReadBuffer[pDxf->Read.CurrentPos-pDxf->Read.BufferPos];
		if(ch==0x0d)
		{
			sRead[i]=0;
			if(cnt == 1)
			{
				if(strstr(sRead,"SECTION") != NULL)
				{
					dxfRestorePos(pDxf);
					UnInitilizePDXF(hDxf);
					return TRUE;
				}
				else
					return FALSE;
			}
			memset(sRead,0,sizeof(char)*2048);
			pDxf->Read.CurrentPos += 1;
			i=0;
			cnt++;
		}
		else if(i > 2046)
		{
			return FALSE;
		}
		sRead[i++] = ch;
		pDxf->Read.CurrentPos++;
		if((pDxf->Read.CurrentPos-pDxf->Read.BufferPos)>=pDxf->Read.BufferDataSize)
		{
			pDxf->Read.BufferPos += pDxf->Read.BufferDataSize;
			pDxf->Read.BufferDataSize = fread(pDxf->Read.ReadBuffer, 1, READBUFFERSIZE, pDxf->pStream);
		}
	}

	dxfRestorePos(pDxf);
	UnInitilizePDXF(hDxf);
	return rt;
}
DWORD CCAD_IO::dxfFindNextSection( HDXF hDxf )
{
	PDXF	pDxf;
	int		GCode;
	TCHAR 	SectionName[32];

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Set CurrentSection to SEC_NOTSET
	pDxf->Read.CurrentSection = SEC_NOTSET;

	// Search for Section
	if(!dxfFindParam( hDxf, 0, _T("SECTION" )))
	{
		// Invalid Dxf file format
		GlobalUnlock(hDxf);
		return SEC_NOTSET;
	}

	if(/*!feof(pDxf->pStream)*/pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
		dxfReadParam(hDxf, GCode, SectionName);
		if(_tcscmp(SectionName, _T("HEADER"))==0)
			pDxf->Read.CurrentSection = SEC_HEADER;
		else if(_tcscmp(SectionName, _T("TABLES"))==0)
			pDxf->Read.CurrentSection = SEC_TABLES;
		else if(_tcscmp(SectionName, _T("BLOCKS"))==0)
			pDxf->Read.CurrentSection = SEC_BLOCKS;
		else if(_tcscmp(SectionName, _T("ENTITIES"))==0)
			pDxf->Read.CurrentSection = SEC_ENTITIES;
		else
			pDxf->Read.CurrentSection = SEC_UNKNOWN;
	}

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return pDxf->Read.CurrentSection;
}


BOOL CCAD_IO::dxfFindParam( HDXF hDxf, int GroupCode, LPCTSTR valuestr )
{
	PDXF	pDxf;
	int		groupcode;
	BOOL	found;
	TCHAR	value[2048];

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	found = FALSE;
	dxfStorePos(pDxf);
	while(/*!feof(pDxf->pStream)*/pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
/*		if(fscanf(pDxf->pStream, "%d", &groupcode)<=0)
		{
			// file read error
			GlobalUnlock(hDxf);
			return FALSE;
		}

		ReadLine(pDxf, value);*/

		TCHAR strGroupCode[32];
		if(ReadLine(pDxf, strGroupCode) == FALSE)
		{
			return FALSE;
		};
		groupcode = _tstoi(strGroupCode);
		ReadLineUniCode(pDxf, value);

		if((groupcode==GroupCode) && (_tcscmp(valuestr, value)==0))
		{
			found = TRUE;
			break;
		}
	}

	if(!found)
		dxfRestorePos(pDxf);

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return found;
}

DWORD CCAD_IO::dxf_FindNextTableType( HDXF hDxf )
{
	PDXF	pDxf;
	DWORD	result = TRUE;
	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Read.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Find TableType Name
	if(FindParamFromDxfFile(pDxf, 0, _T("TABLE")))
	{
		// Read TableType Name
		ReadTableTypeName(pDxf);
		result = pDxf->Read.CurrentTableType;
	}
	else
		result = TAB_NOTSET;

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);
	return result;
}

BOOL CCAD_IO::dxfCloseFile( HDXF hDxf )
{
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	if(pDxf->isWriteMode)
	{
		// Check for opened sections --------
		if(pDxf->Write.CurrentSection!=SEC_NOTSET)
		{
			// There is an opened section (close it first)
			GlobalUnlock(hDxf);
			return FALSE;
		}

		dxfWriteParamString(hDxf, 0, _T("EOF"));
	}

	// Closing DXF File -----------------
	if(fclose(pDxf->pStream)!=0)
	{
		// error in closing dxf file
		GlobalUnlock(hDxf);
		GlobalFree(hDxf);
		return FALSE;
	}
	
	// Unlock hDxf ----------------------
	DWORD ii;
	if((ii=GlobalUnlock(hDxf))>0/* && (GetLastError()!=NO_ERROR)*/)
	{
		// memory error
		return FALSE;
	}

	if(GlobalFree(hDxf)!=NULL)
	{
		// error in GlobalFree function
		return FALSE;
	}

	return TRUE;
}



void CCAD_IO::dxfReadEntitiesDataFromFile( CDrawLinkArray * pDrawing, PDXF pDxf, OBJHANDLE BlockObjhandle )
{
	DXFENTITYHEADER	DxfEntityHeader;
	ENTITYHEADER	EntityHeader;
	TCHAR			DxfEntityData[4096];

	DIMSTYLE		DimStyle;
	LAYER			Layer;
	LTYPE			LType;
	STYLE			Style;

	ENTLINE			Line;
	ENTARC			Arc;
	ENTCIRCLE		Circle;
	ENTELLIPSE		Ellipse;
	ENTDIMENSION	Dimension;
	ENTINSERT		Insert;
	ENTPOINT		Point;
	ENTSOLID		Solid;
	ENTTEXT			Text;
	ENTMTEXT		MText;
	ENTPOLYLINE		Polyline;
	ENTLWPOLYLINE		lwPolyline;
	ENTSPLINE		Spline;
	ENTLEADER		Leader;

	TCHAR			buf[512];
	UINT cnt = 0;
	while(dxfReadEntityData_Direct(pDxf, &DxfEntityHeader, &DxfEntityData))
	{
		ZeroMemory(&EntityHeader, sizeof(ENTITYHEADER));
		EntityHeader.EntityType = DxfEntityHeader.EntityType;
		EntityHeader.Color = DxfEntityHeader.Color;
		EntityHeader.Visible = DxfEntityHeader.Visible;
		EntityHeader.Thickness = DxfEntityHeader.Thickness;
		EntityHeader.LineTypeScale = DxfEntityHeader.LineTypeScale;
		memcpy(EntityHeader.ExtrusionDirection, DxfEntityHeader.ExtrusionDirection, sizeof(double)*3);
		EntityHeader.LineWeight = DxfEntityHeader.LineWeight;

		// 그룹코드 60 = 1 (Invisible) 엔티티도 생성해서 보관한다 (DXF 재저장 시 원본 보존).
		// EntityHeader.Visible -> Add_DXF() -> CDraw::SetEntityHeader() 로 전달되며
		// 표시/범위/선택 등은 CDraw::IsVisible() 로 제외한다.

		// Looking for layer name
		if(_tcslen(DxfEntityHeader.LayerName)>0)
		{
			_tcscpy(Layer.Name, DxfEntityHeader.LayerName);
			if(pDrawing->FindTableType(TAB_LAYER, FIND_BYNAME, &Layer)>0)
				EntityHeader.LayerObjhandle = Layer.Objhandle;
			else
			{
				// Layer is unavailable
				// Set to layer "0"
			}
		}
		else
		{
			// Set to default layer "0"
		}

		// Looking for line type name
		if(_tcslen(DxfEntityHeader.LTypeName)>0)
		{
			_tcscpy(LType.Name, DxfEntityHeader.LTypeName);
			if(pDrawing->FindTableType(TAB_LTYPE, FIND_BYNAME, &LType)>0)
				EntityHeader.LTypeObjhandle = LType.Objhandle;
			else
			{
				// LType is unavailable
				// Set to default ltype
			}
		}
		else
		{
			// Set to default ltype
		}
#ifdef _DEBUG
//	 TRACE(_T(" dxfReadEntitiesDataFromFile entype = %d/cnt = %d\n"),DxfEntityHeader.EntityType,cnt);  
//		cnt++;
//	 if(cnt == 268589)
//	 {
//	 TRACE(_T(" dxfReadEntitiesDataFromFile entype = %d/cnt = %d\n"),DxfEntityHeader.EntityType,cnt);  
//	 }
#endif
		switch(DxfEntityHeader.EntityType)
		{
			case ENT_LINE:
				Line.Point0 = ((PDXFENTLINE)&DxfEntityData)->Point0;
				Line.Point1 = ((PDXFENTLINE)&DxfEntityData)->Point1;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Line);
				break;

			case ENT_POINT:
				Point.Point0 = ((PDXFENTPOINT)&DxfEntityData)->Point0;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Point);
				break;

			case ENT_CIRCLE:
				Circle.Point0 = ((PDXFENTCIRCLE)&DxfEntityData)->Point0;
				Circle.Radius = ((PDXFENTCIRCLE)&DxfEntityData)->Radius;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Circle);
				break;

			case ENT_ELLIPSE:
				Ellipse.CenterPoint = ((PDXFENTELLIPSE)&DxfEntityData)->CenterPoint;
				Ellipse.MajorAxisEndPoint = ((PDXFENTELLIPSE)&DxfEntityData)->MajorAxisEndPoint;
				Ellipse.MinorToMajorRatio = ((PDXFENTELLIPSE)&DxfEntityData)->MinorToMajorRatio;
				Ellipse.StartParam = ((PDXFENTELLIPSE)&DxfEntityData)->StartParam;
				Ellipse.EndParam = ((PDXFENTELLIPSE)&DxfEntityData)->EndParam;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Ellipse);
				break;

			case ENT_TEXT:
				ZeroMemory(&Text, sizeof(ENTTEXT));
				Text.Point0 = ((PDXFENTTEXT)&DxfEntityData)->Point0;
				_tcscpy(Text.strText, ((PDXFENTTEXT)&DxfEntityData)->strText);
				Text.TextData.Height = ((PDXFENTTEXT)&DxfEntityData)->TextData.Height;
				Text.TextData.RotationAngle = ((PDXFENTTEXT)&DxfEntityData)->TextData.RotationAngle;
				Text.TextData.WidthFactor = ((PDXFENTTEXT)&DxfEntityData)->TextData.WidthFactor;
				Text.TextData.Oblique = ((PDXFENTTEXT)&DxfEntityData)->TextData.Oblique;
				Text.TextData.GenerationFlag = ((PDXFENTTEXT)&DxfEntityData)->TextData.GenerationFlag;
				Text.TextData.Justification = ((PDXFENTTEXT)&DxfEntityData)->TextData.Justification;
				Text.TextData.SecondAlignmentPoint = ((PDXFENTTEXT)&DxfEntityData)->TextData.SecondAlignmentPoint;
				// Looking for text style name
				if(_tcslen(((PDXFENTTEXT)&DxfEntityData)->TextData.TextStyleName)>0)
				{
					_tcscpy(Style.Name, ((PDXFENTTEXT)&DxfEntityData)->TextData.TextStyleName);
					if(pDrawing->FindTableType(TAB_STYLE, FIND_BYNAME, &Style)>0)
						Text.TextData.TextStyleObjhandle = Style.Objhandle;
					else
					{
						// Style is unavailable
						// Set to default style
					}
				}
				else
				{
					// Set to default style
				}

				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Text);
				break;

			case ENT_MTEXT:
				ZeroMemory(&MText, sizeof(ENTMTEXT));
				MText.Point0 = ((PDXFENTMTEXT)&DxfEntityData)->Point0;
				_tcscpy(MText.strText, ((PDXFENTMTEXT)&DxfEntityData)->strText);
				MText.TextData.Height = ((PDXFENTMTEXT)&DxfEntityData)->TextData.Height;
				MText.TextData.RotationAngle = ((PDXFENTMTEXT)&DxfEntityData)->TextData.RotationAngle;
				MText.TextData.WidthFactor = ((PDXFENTMTEXT)&DxfEntityData)->TextData.WidthFactor;
				MText.TextData.Oblique = ((PDXFENTMTEXT)&DxfEntityData)->TextData.Oblique;
				MText.TextData.GenerationFlag = ((PDXFENTMTEXT)&DxfEntityData)->TextData.GenerationFlag;
				MText.TextData.Justification = ((PDXFENTMTEXT)&DxfEntityData)->TextData.Justification;
				MText.TextData.SecondAlignmentPoint = ((PDXFENTMTEXT)&DxfEntityData)->TextData.SecondAlignmentPoint;
				MText.PtDirFont = ((PDXFENTMTEXT)&DxfEntityData)->PtDirFont;
				// Looking for text style name
				if(_tcslen(((PDXFENTMTEXT)&DxfEntityData)->TextData.TextStyleName)>0)
				{
					_tcscpy(Style.Name, ((PDXFENTMTEXT)&DxfEntityData)->TextData.TextStyleName);
					if(pDrawing->FindTableType(TAB_STYLE, FIND_BYNAME, &Style)>0)
						MText.TextData.TextStyleObjhandle = Style.Objhandle;
					else
					{
						// Style is unavailable
						// Set to default style
					}
				}
				else
				{
					// Set to default style
				}

				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &MText);
				break;


			case ENT_ARC:
				Arc.Point0 = ((PDXFENTARC)&DxfEntityData)->Point0;
				Arc.Radius = ((PDXFENTARC)&DxfEntityData)->Radius;
				Arc.StartAngle = ((PDXFENTARC)&DxfEntityData)->StartAngle;
				Arc.EndAngle = ((PDXFENTARC)&DxfEntityData)->EndAngle;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Arc);
				break;

			case ENT_SOLID:
				Solid.Point0 = ((PDXFENTSOLID)&DxfEntityData)->Point0;
				Solid.Point1 = ((PDXFENTSOLID)&DxfEntityData)->Point1;
				Solid.Point2 = ((PDXFENTSOLID)&DxfEntityData)->Point2;
				Solid.Point3 = ((PDXFENTSOLID)&DxfEntityData)->Point3;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Solid);
				break;

			case ENT_INSERT:
				BLOCKHEADER	BlockHeader;
				Insert.Point0 = ((PDXFENTINSERT)&DxfEntityData)->Point0;
				Insert.XScale = ((PDXFENTINSERT)&DxfEntityData)->XScale;
				Insert.YScale = ((PDXFENTINSERT)&DxfEntityData)->YScale;
				Insert.ZScale = ((PDXFENTINSERT)&DxfEntityData)->ZScale;
				Insert.RotationAngle = ((PDXFENTINSERT)&DxfEntityData)->RotationAngle;
				
				_tcscpy(BlockHeader.Name, ((PDXFENTINSERT)&DxfEntityData)->BlockHeaderName);
				if((Insert.BlockHeaderObjhandle = drwFindBlock_Direct(pDrawing, FIND_BYNAME, &BlockHeader))>0)
					drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Insert);
				else
				{
					// Block name not found
					_tcscpy(Insert.BlockName,BlockHeader.Name);
					m_bNotFindBlock = true;
					drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Insert);
				}
				break;

			case ENT_LEADER:
				ZeroMemory(&Leader, sizeof(ENTLEADER));
				Leader.nNode = ((PENTLEADER)&DxfEntityData)->nNode;
				Leader.pNode = ((PENTLEADER)&DxfEntityData)->pNode;
				_tcscpy(Leader.strDimStyleName, ((PENTLEADER)&DxfEntityData)->strDimStyleName);
				Leader.FlagArrow = ((PENTLEADER)&DxfEntityData)->FlagArrow;
				Leader.FlagLineStyle = ((PENTLEADER)&DxfEntityData)->FlagLineStyle;
				Leader.FlagCreateStyle = ((PENTLEADER)&DxfEntityData)->FlagCreateStyle;
				Leader.FlagHookDir = ((PENTLEADER)&DxfEntityData)->FlagHookDir;
				Leader.FlagHook = ((PENTLEADER)&DxfEntityData)->FlagHook;
				Leader.textHeight = ((PENTLEADER)&DxfEntityData)->textHeight;
				Leader.textWidth = ((PENTLEADER)&DxfEntityData)->textWidth;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Leader);
//				delete ((PENTLEADER)&DxfEntityData)->pNode;
				break;
			case ENT_LWPOLYLINE:
				ZeroMemory(&lwPolyline, sizeof(ENTLWPOLYLINE));
				lwPolyline.nVertex = ((PENTLWPOLYLINE)&DxfEntityData)->nVertex;
				lwPolyline.pVertex = ((PENTLWPOLYLINE)&DxfEntityData)->pVertex;
				lwPolyline.Flag = ((PENTLWPOLYLINE)&DxfEntityData)->Flag;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &lwPolyline);
//				((PENTLWPOLYLINE)&DxfEntityData)->pVertex = NULL;
				delete [] ((PENTLWPOLYLINE)&DxfEntityData)->pVertex;
				break;

				case ENT_POLYLINE:
				ZeroMemory(&Polyline, sizeof(ENTPOLYLINE));
				Polyline.nVertex = ((PENTPOLYLINE)&DxfEntityData)->nVertex;
				Polyline.pVertex = ((PENTPOLYLINE)&DxfEntityData)->pVertex;
				Polyline.Flag = ((PENTPOLYLINE)&DxfEntityData)->Flag;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Polyline);
				delete [] ((PENTPOLYLINE)&DxfEntityData)->pVertex;
				break;

			case ENT_SPLINE:
				ZeroMemory(&Spline, sizeof(ENTSPLINE));
				Spline.Flag = ((PENTSPLINE)&DxfEntityData)->Flag;
				Spline.nKnot = ((PENTSPLINE)&DxfEntityData)->nKnot;
				Spline.nControlPt = ((PENTSPLINE)&DxfEntityData)->nControlPt;
				Spline.Degree = ((PENTSPLINE)&DxfEntityData)->Degree;
				Spline.nFitPt = ((PENTSPLINE)&DxfEntityData)->nFitPt;
				Spline.pCtrPt = ((PENTSPLINE)&DxfEntityData)->pCtrPt;
				Spline.pFitPt = ((PENTSPLINE)&DxfEntityData)->pFitPt;
				Spline.pKnotValue = ((PENTSPLINE)&DxfEntityData)->pKnotValue;
				Spline.pWeight = ((PENTSPLINE)&DxfEntityData)->pWeight;
				Spline.nWeight = ((PENTSPLINE)&DxfEntityData)->nWeight;
				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Spline);
				delete [] ((PENTSPLINE)&DxfEntityData)->pCtrPt;
				delete [] ((PENTSPLINE)&DxfEntityData)->pFitPt;
				delete [] ((PENTSPLINE)&DxfEntityData)->pKnotValue;
				delete [] ((PENTSPLINE)&DxfEntityData)->pWeight;
				break;

			case ENT_DIMENSION:
				{
				BLOCKHEADER	DimBlockHeader;
				ZeroMemory(&Dimension, sizeof(ENTDIMENSION));
				Dimension.DefPoint3 = ((PDXFENTDIMENSION)&DxfEntityData)->DefPoint3;
				Dimension.DefPoint4 = ((PDXFENTDIMENSION)&DxfEntityData)->DefPoint4;
				Dimension.DimRotationAngle = ((PDXFENTDIMENSION)&DxfEntityData)->DimRotationAngle;
				Dimension.DimLineDefPoint = ((PDXFENTDIMENSION)&DxfEntityData)->DimLineDefPoint;
				Dimension.DimInsertDefPoint = ((PDXFENTDIMENSION)&DxfEntityData)->DimInsertDefPoint;
				_tcscpy(Dimension.DimText, ((PDXFENTDIMENSION)&DxfEntityData)->DimText);
				Dimension.DimType70 = ((PDXFENTDIMENSION)&DxfEntityData)->DimType70;
				Dimension.DimAttach71 = ((PDXFENTDIMENSION)&DxfEntityData)->DimAttach71;

				_tcscpy(DimBlockHeader.Name, ((PDXFENTDIMENSION)&DxfEntityData)->BlockName);
				Dimension.BlockheaderObjhandle = drwFindBlock_Direct(pDrawing, FIND_BYNAME, &DimBlockHeader);
				unsigned long n = _tstol(_tcscpy(buf,&((PDXFENTDIMENSION)&DxfEntityData)->BlockName[2]));
//				if(n>pDrawing->LastDimBlkNum)
//					pDrawing->LastDimBlkNum = n;

				// Looking for dim style name
				if(_tcslen(((PDXFENTDIMENSION)&DxfEntityData)->DimStyleName)>0)
				{
					_tcscpy(DimStyle.Name, ((PDXFENTDIMENSION)&DxfEntityData)->DimStyleName);
					if(pDrawing->FindTableType(TAB_DIMSTYLE, FIND_BYNAME, &DimStyle)>0)
						Dimension.DimStyleObjhandle= DimStyle.Objhandle;
					else
					{
						// DimStyle is unavailable
						// Set to default dim style
					}
				}
				else
				{
					// Set to default dim style
				}

				drwAddEntity_Direct(pDrawing, BlockObjhandle, &EntityHeader, &Dimension);
				}break;
			default:
					AfxMessageBox(_T("CCAD_IO::dxfReadEntitiesDataFromFile type =  %d"),DxfEntityHeader.EntityType);
				break;
		}

		NotifyLoadProgress(pDxf);
	}
	return;
}
void CCAD_IO::NotifyLoadProgress( PDXF pDxf )
{
	m_NewProgPercent = long((double)pDxf->Read.StoredStreamPos*100/pDxf->Read.FileSize);
	if(m_NewProgPercent > m_ProgPercent)
	{
		m_ProgPercent = m_NewProgPercent;
		SendMessage(m_hProgWnd, WM_PROGRESS, m_ProgPercent, 0);
	}
}

BOOL CCAD_IO::ReadParamFromDxfFile( PDXF pDxf, int& GroupCode, LPTSTR valuestr )
{
/*	if(fscanf(pDxf->pStream, "%d", &GroupCode)<=0)
	{
		// file read error
		return FALSE;
	}*/

	TCHAR strGroupCode[2048];
	ReadLine(pDxf, strGroupCode);
	GroupCode = _tstoi(strGroupCode);
	ReadLineUniCode(pDxf, valuestr);

	return TRUE;
}

void SetEntityHeaderDefaultValues( PDXFENTITYHEADER pEntityHeader )
{
	ZeroMemory(pEntityHeader, sizeof(DXFENTITYHEADER));
	pEntityHeader->Color = 256;					// Color (Default=BYLAYER)
	pEntityHeader->Thickness = 0;				// Thickness (default=0)
	pEntityHeader->LineTypeScale = 1.0;			// Linetype scale (default=1.0)
	pEntityHeader->ExtrusionDirection[0] = 0;	// Extrusion direction. (default = 0, 0, 1)
	pEntityHeader->ExtrusionDirection[1] = 0;
	pEntityHeader->ExtrusionDirection[2] = 1;
}


BOOL CCAD_IO::dxfReadEntityData_Direct( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, LPVOID pEntityData )
{
	BOOL	result;

	// Check if current section is ENTITIES or BLOCKS
//	pEntityData = NULL;
	if(pDxf->Read.CurrentSection!=SEC_ENTITIES)
	{
		if((pDxf->Read.CurrentSection!=SEC_BLOCKS) || (!pDxf->Read.isBlockOpen))
		{
			// Can not read entity data
			return FALSE;
		}
	}

	dxfStorePos(pDxf);
	ReadParamFromDxfFile(pDxf, GCode, strValue);
	if(GCode!=0)
	{
		// Can not read entity data
		dxfRestorePos(pDxf);
		return FALSE;
	}

	SetEntityHeaderDefaultValues(pEntityHeader);	// Set Entities Header to Default Values
	result = FALSE;

	do {
		if(_tcscmp(strValue, _T("LINE"))==0)
		{
			ReadLineData(pDxf, pEntityHeader, (PDXFENTLINE)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("POINT"))==0)
		{
			ReadPointData(pDxf, pEntityHeader, (PDXFENTPOINT)pEntityData);
			result = TRUE;
			break;
		}
#ifdef _DEBUG
		else if(_tcscmp(strValue, _T("LEADER"))==0)
		{//		ReadLeaderData
			ReadLeaderData(pDxf, pEntityHeader, (PDXFENTLEADER)pEntityData);
			result = TRUE;
			break;
		}
#endif
		else if(_tcscmp(strValue, _T("CIRCLE"))==0)
		{
			ReadCircleData(pDxf, pEntityHeader, (PDXFENTCIRCLE)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("ELLIPSE"))==0)
		{
			ReadEllipseData(pDxf, pEntityHeader, (PDXFENTELLIPSE)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("TEXT"))==0)
		{
			ReadTextData(pDxf, pEntityHeader, (PDXFENTTEXT)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("MTEXT"))==0)
		{
			ReadMTextData(pDxf, pEntityHeader, (PDXFENTMTEXT)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("SPLINE"))==0)
		{
			ReadSplineData(pDxf, pEntityHeader, (PDXFENTSPLINE)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("ARC"))==0)
		{
			ReadArcData(pDxf, pEntityHeader, (PDXFENTARC)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("SOLID"))==0)
		{
			ReadSolidData(pDxf, pEntityHeader, (PDXFENTSOLID)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("INSERT"))==0)
		{
			ReadInsertData(pDxf, pEntityHeader, (PDXFENTINSERT)pEntityData);
			result = TRUE;
			break;
		}
		//This code is implemented by tran duy dung
		//*******************************************************************
		else if(_tcscmp(strValue, _T("POLYLINE"))==0){
			ReadPolyLineData(pDxf, pEntityHeader, (PDXFENTPOLYLINE)pEntityData);
			result = TRUE;
			break;
		}
		//*******************************************************************
		else if(_tcscmp(strValue, _T("LWPOLYLINE"))==0){
			ReadLWPolyLineData(pDxf, pEntityHeader, (PDXFENTLWPOLYLINE)pEntityData);
			result = TRUE;
			break;
		}
		else if(_tcscmp(strValue, _T("DIMENSION"))==0)
		{
			ReadDimensionData(pDxf, pEntityHeader, (PDXFENTDIMENSION)pEntityData);
			result = TRUE;
			break;
		}
		else
		{
			// Unknown entity
			// Looking for next entity
			do {
				ReadParamFromDxfFile(pDxf, GCode, strValue);
			} while(GCode!=0);
		}
	} while((_tcscmp(strValue, _T("ENDBLK"))!=0) && (_tcscmp(strValue, _T("ENDSEC"))!=0) && (pDxf->Read.CurrentPos<pDxf->Read.FileSize));

	if((pDxf->Read.CurrentSection==SEC_BLOCKS) && (pDxf->Read.isBlockOpen))
	{
		if((GCode==0) && (_tcscmp(strValue, _T("ENDBLK"))==0))
		{
			pDxf->Read.isBlockOpen = FALSE;

			do{
				dxfStorePos(pDxf);
				ReadParamFromDxfFile(pDxf, GCode, strValue);
			} while(GCode!=0);

			if(_tcscmp(strValue, _T("ENDSEC"))==0)
				pDxf->Read.CurrentSection = SEC_NOTSET; // Blocks section has been finished
			else // Reached to the next block
				dxfRestorePos(pDxf);
		}
		else
			dxfRestorePos(pDxf);
	}
	else
	{
		if((GCode==0) && (_tcscmp(strValue, _T("ENDSEC"))==0))
			pDxf->Read.CurrentSection = SEC_NOTSET; // Entities section has been finished
		else
			dxfRestorePos(pDxf);
	}

	return result;
}


OBJHANDLE CCAD_IO::drwAddEntity_Direct( CDrawLinkArray* pDrawing, OBJHANDLE BlockObjhandle, PENTITYHEADER pEntityHeader, LPVOID pEntityData )
{
	PENTITIES		pEntities = NULL;
//	ENTITYHEADER	EntityHeader;
	OBJHANDLE		NewEntityObjhandle;

	if(BlockObjhandle!=NULL)
	{ // Search for block name
		CDrawLinkProperty * pBlock = NULL;
		pBlock  = pDrawing->FindBlockHandle(BlockObjhandle );
		ASSERT(pBlock);
		pDrawing->Add_DXF(pBlock,pEntityHeader, pEntityData,false);
	}
	else
	{
		CDrawLinkProperty * pEntity = NULL;
		NewEntityObjhandle = pDrawing->LastObjhandle + 1;
		pEntityHeader->Objhandle = NewEntityObjhandle;
		pEntityHeader->ColorOrigin = FALSE;

//		int layer;
		if(pEntityHeader->LayerObjhandle == 0)
			pEntityHeader->LayerObjhandle++;
		pEntity = pDrawing->GetAtHandle(pEntityHeader->LayerObjhandle);
		ASSERT(pEntity);
		pDrawing->Add_DXF(pEntity,pEntityHeader, pEntityData,true);

		pDrawing->LastObjhandle++;
	}
	NewEntityObjhandle = pDrawing->LastObjhandle + 1;
	return NewEntityObjhandle;
}

BOOL CCAD_IO::AddEntity( CDrawLinkArray* pDrawing, PENTITIES pEntities, PENTITYHEADER pEntityHeader, LPVOID pEntityData )
{
	BOOL result;
//	OBJHANDLE		BlockObjhandle1;

	switch( pEntityHeader->EntityType )
	{
	case ENT_LINE:
		result = 0;//AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTLINE));
		break;
/*
	case ENT_POINT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTPOINT));
		break;

	case ENT_CIRCLE:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTCIRCLE));
		break;

	case ENT_ELLIPSE:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTELLIPSE));
		break;

	case ENT_TEXT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTTEXT));
		break;

	case ENT_MTEXT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTMTEXT));
		break;

	case ENT_ARC:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTARC));
		break;

	case ENT_SOLID:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTSOLID));
		break;

	case ENT_INSERT:
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTINSERT));
		break;

	case ENT_LEADER:
		PENTLEADERDATA pNode;
		pNode = new ENTLEADERDATA[((PENTPOLYLINE)pEntityData)->nVertex];
		memcpy(pNode, ((PENTLEADER)pEntityData)->pNode, sizeof(ENTLEADERDATA)*((PENTLEADER)pEntityData)->nNode);
		((PENTLEADER)pEntityData)->pNode = pNode;
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(PENTLEADER));
		break;

	case ENT_LWPOLYLINE:
	case ENT_POLYLINE:
		PENTVERTEX pVertex;
		pVertex = new ENTVERTEX[((PENTPOLYLINE)pEntityData)->nVertex];
		memcpy(pVertex, ((PENTPOLYLINE)pEntityData)->pVertex, sizeof(ENTVERTEX)*((PENTPOLYLINE)pEntityData)->nVertex);
		((PENTPOLYLINE)pEntityData)->pVertex = pVertex;
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTPOLYLINE));
		break;

	case ENT_SPLINE:
		PREALPOINT pCtr;
		PREALPOINT pFit;
		double * pdbl;
		pCtr = new REALPOINT[((PENTSPLINE)pEntityData)->nControlPt];
		memcpy(pCtr, ((PENTSPLINE)pEntityData)->pCtrPt, sizeof(REALPOINT)*((PENTSPLINE)pEntityData)->nControlPt);
		((PENTSPLINE)pEntityData)->pCtrPt = pCtr;

		pFit = new REALPOINT[((PENTSPLINE)pEntityData)->nFitPt];
		memcpy(pFit, ((PENTSPLINE)pEntityData)->pFitPt, sizeof(REALPOINT)*((PENTSPLINE)pEntityData)->nFitPt);
		((PENTSPLINE)pEntityData)->pFitPt = pFit;

		pdbl = new double[((PENTSPLINE)pEntityData)->nKnot];
		memcpy(pdbl, ((PENTSPLINE)pEntityData)->pKnotValue, sizeof(double)*((PENTSPLINE)pEntityData)->nKnot);
		((PENTSPLINE)pEntityData)->pKnotValue = pdbl;

		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTSPLINE));
		break;

	case ENT_DIMENSION:
		BlockObjhandle1 = ((PENTDIMENSION)pEntityData)->BlockheaderObjhandle;

		if(BlockObjhandle1==NULL)
		{
			DIMSTYLE		DimStyle;
			BLOCKHEADER		BlockHeader;
			OBJHANDLE		BlockObjhandle;
			char			buf[32];
			// Looking for dim style
			DimStyle.Objhandle = PENTDIMENSION(pEntityData)->DimStyleObjhandle;
			if(drwFindTableType_Direct(pDrawing, TAB_DIMSTYLE, FIND_BYHANDLE, &DimStyle)>0)
			{
				// Create a new Dimension Block
				ZeroMemory(&BlockHeader, sizeof(BLOCKHEADER));
				strcpy_s(BlockHeader.Name, "*D");
				strcat(BlockHeader.Name, ltoa(++pDrawing->LastDimBlkNum, buf, 10));
				BlockHeader.Flags = 1;
				BlockHeader.BasePoint.x = 0;
				BlockHeader.BasePoint.y = 0;
				BlockHeader.BasePoint.z = 0;
				BlockHeader.LayerObjhandle = pEntityHeader->LayerObjhandle;
				BlockObjhandle = drwAddBlock_Direct(pDrawing, &BlockHeader);

				if(BlockObjhandle!=NULL)
				{
					DimLinear( pDrawing, BlockObjhandle, pEntityHeader, PENTDIMENSION(pEntityData), &DimStyle );
					PENTDIMENSION(pEntityData)->BlockheaderObjhandle = BlockObjhandle;
				}
			}

		}
		result = AddToEntitiesList(pEntities, pEntityHeader, pEntityData, sizeof(ENTDIMENSION));
		break;
*/
	default: // Entity is not accepted
		result = FALSE;
	}

	if(!result)
		return FALSE;
	else
		pEntities->EntitiesNumber++;

	return TRUE;
}


DWORD CCAD_IO::dxfReadTableTypeName( HDXF hDxf )
{
	PDXF	pDxf;
	int		GCode;
	TCHAR	strValue[2048];
	DWORD	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Read.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	dxfStorePos(pDxf);

	// Read TableType Name
	dxfReadParam(hDxf, GCode, strValue);
	if((GCode==0) && (_tcscmp(strValue, _T("TABLE"))==0))
		ReadTableTypeName(pDxf);
	else
		dxfRestorePos(pDxf); // Restore Old Position

	result = pDxf->Read.CurrentTableType;

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return result;
}

DWORD CCAD_IO::dxfReadTableType( HDXF hDxf, LPVOID pTableType )
{
	PDXF	pDxf;
	int		GCode;
	TCHAR strValue[2048];
	DWORD	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Read.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return TAB_NOTSET;
	}

	// Looking for next table type if CurrentTableType==TAB_NOTSET
	if(pDxf->Read.CurrentTableType==TAB_NOTSET)
	{
		if(dxfFindNextTableType(hDxf)==TAB_NOTSET)
		{
			pDxf->Read.CurrentSection = SEC_NOTSET;
			GlobalUnlock(hDxf);
			return TAB_NOTSET;
		}
	}

	// Read current table type data
	result = TAB_NOTSET;
	switch(pDxf->Read.CurrentTableType)
	{
	case TAB_DIMSTYLE:
		if(!FindParamFromDxfFile(pDxf, 0, _T("DIMSTYLE")))
			break;
		else
		{
			if(ReadDimStyleData(pDxf, (PDXFDIMSTYLE)pTableType))
				result = TAB_DIMSTYLE;
		}
		break;

	case TAB_LAYER:
		if(!FindParamFromDxfFile(pDxf, 0, _T("LAYER")))
			break;
		else
		{
			if(ReadLayerData(pDxf, (PDXFLAYER)pTableType))
				result = TAB_LAYER;
		}
		break;

	case TAB_LTYPE:
		if(!FindParamFromDxfFile(pDxf, 0, _T("LTYPE")))
			break;
		else
		{
			if(ReadLTypeData(pDxf, (PDXFLTYPE)pTableType))
				result = TAB_LTYPE;
		}
		break;

	case TAB_STYLE:
		if(!dxfFindParam( hDxf, 0, _T("STYLE" )))
			break;
		else
		{
			if(ReadStyleData(pDxf, (PDXFSTYLE)pTableType))
				result = TAB_STYLE;
		}
		break;
	}

	dxfStorePos(pDxf);
	dxfReadParam(hDxf, GCode, strValue);

	if((GCode==0) && (_tcscmp(strValue, _T("ENDTAB"))==0))
	{
		pDxf->Read.CurrentTableType = TAB_NOTSET;

//		while(dxfReadTableTypeName(hDxf)==TAB_NOTSET)
//		{
			dxfStorePos(pDxf);
			dxfReadParam(hDxf, GCode, strValue);
			if((GCode==0) && (_tcscmp(strValue, _T("ENDSEC"))==0))
			{
				pDxf->Read.CurrentSection = SEC_NOTSET; // Tables section has been finished
//				break;
			}
			else
				dxfRestorePos(pDxf);
//		}
	}
	else
		dxfRestorePos(pDxf);

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return result;
}

DWORD CCAD_IO::dxfFindNextTableType( HDXF hDxf )
{
	PDXF	pDxf;
	DWORD	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Read.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	// Find TableType Name
	if(FindParamFromDxfFile(pDxf, 0, _T("TABLE")))
	{
		// Read TableType Name
		ReadTableTypeName(pDxf);
		result = pDxf->Read.CurrentTableType;
	}
	else
		result = TAB_NOTSET;

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return result;
}


OBJHANDLE CCAD_IO::drwFindBlock_Direct( CDrawLinkArray * pDrawing, DWORD dwFindType, PBLOCKHEADER pBlockHeader )
{
	OBJHANDLE		result;
	CDrawLinkProperty * pBlock;

	if(pDrawing->GetSizeBlock() <=0)
	{
		// There is no block to find
		return 0;
	}

	pBlock = NULL;
	switch(dwFindType)
	{
		case FIND_BYHANDLE:
		{
			pBlock = pDrawing->FindBlockHandle(pBlockHeader->Objhandle);
		}break;
		case FIND_BYNAME:
		{
			pBlock = pDrawing->FindBlockName(pBlockHeader->Name);
		}break;
	}

	if(pBlock)
	{
		CopyMemory(pBlockHeader, pBlock->GetBlockHeader(), sizeof(BLOCKHEADER));
		result = pBlock->GetBlockHandle();
		pBlock->SetRect();
	}
	else
		result = 0;

	return result;
}


/*-------------------------------------------------------------------*
 |  drwFindTableType                                                 |
 |  Inputs:                                                          |
 |      HDRAWING hDrawing = handle to the current DRAWING structure  |
 |      DWORD dwTableType = table type to get data                   |
 |                        ( TAB_NOTSET = search in all table types ) |
 |      DWORD dwFindType = find type                                 |
 |      LPVOID pTableType = pointer to table type structure          |
 |  Output: Handle of found table type (0=Error or Not found)        |
 *-------------------------------------------------------------------*/
OBJHANDLE CCAD_IO::drwFindTableType( CDrawLinkArray* pDrawing, DWORD dwTableType, DWORD dwFindType, LPVOID pTableType )
{
	OBJHANDLE	result;

	result = pDrawing->FindTableType(dwTableType, dwFindType, pTableType);

	return result;
}

/*-------------------------------------------------------------------*
 |  drwAddTableType                                                  |
 |  Inputs:                                                          |
 |      HDRAWING hDrawing = handle to the current DRAWING structure  |
 |      DWORD dwTableType = table type to be added                   |
 |      LPVOID pTableType = pointer to table type structure to add   |
 |  Output: Handle of new table type (0=Error)                       |
 *-------------------------------------------------------------------*/
OBJHANDLE CCAD_IO::drwAddTableType( CDrawLinkArray* pDrawing, DWORD dwTableType, LPVOID pTableType )
{
	OBJHANDLE	NewTableTypeObjhandle;


	NewTableTypeObjhandle = pDrawing->LastObjhandle + 1;

	switch( dwTableType )
	{
	case TAB_DIMSTYLE:
		STYLE		Style;
		DIMSTYLE dimStyle;
		Style.Objhandle = ((PDIMSTYLE)pTableType)->dimtxstyObjhandle;
		CopyMemory(&dimStyle, pTableType, sizeof(DIMSTYLE));
		dimStyle.Objhandle = NewTableTypeObjhandle;
		pDrawing->AddDimStyle(dimStyle);
		break;

	case TAB_LAYER:
		LTYPE	LType;
		LType.Objhandle = ((PLAYER)pTableType)->LineTypeObjhandle;
		LAYER layer;
		CopyMemory(&layer, pTableType, sizeof(LAYER));
		layer.Objhandle = NewTableTypeObjhandle;
		pDrawing->AddLayer(layer);

		CDrawLinkProperty * pGrp;
		pGrp = new CDrawLinkProperty();
		int bb;
		bb = layer.StandardFlags & 1;
		bb ^= 1;
		pGrp->SetDraw(bb);
		pDrawing->Add(pGrp);

		LAYER * player;
		LTYPE	* pLType;
		player = pDrawing->GetLayerHandle(layer.Objhandle);
		pLType = pDrawing->GetLineTypeHandle(layer.LineTypeObjhandle);
		pGrp->SetPropertyLayer(player);
		pGrp->SetPropertyLType(pLType);

		break;

	case TAB_LTYPE:
		LTYPE ltype;
		CopyMemory(&ltype, pTableType, sizeof(LTYPE));
		ltype.Objhandle = NewTableTypeObjhandle;
		pDrawing->AddLineType(&ltype);
		break;

	case TAB_STYLE:
		STYLE style;
		CopyMemory(&style, pTableType, sizeof(STYLE));
		style.Objhandle = NewTableTypeObjhandle;
		pDrawing->AddStyle(style);
		break;

	}

	pDrawing->LastObjhandle++;

	return NewTableTypeObjhandle;
}

DWORD CCAD_IO::dxfGetCurrentTableType( HDXF hDxf )
{
	PDXF	pDxf;
	DWORD	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is TABLES
	if(pDxf->Read.CurrentSection!=SEC_TABLES)
	{
		// Current section is not TABLES
		GlobalUnlock(hDxf);
		return FALSE;
	}

	result = pDxf->Read.CurrentTableType;

	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return result;
}

DWORD CCAD_IO::dxfGetCurrentSection( HDXF hDxf )
{
	PDXF	pDxf;
	DWORD	result;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	result = pDxf->Read.CurrentSection;
	
	// UnInitilize hDxf -----------------
	UnInitilizePDXF(hDxf);

	return result;
}

DWORD CCAD_IO::ReadTableTypeName( PDXF pDxf )
{
	int		GCode;
	TCHAR	strValue[32];

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	if(_tcscmp(strValue, _T("LAYER"))==0)
		pDxf->Read.CurrentTableType = TAB_LAYER;
	else if (_tcscmp(strValue, _T("LTYPE"))==0)
		pDxf->Read.CurrentTableType = TAB_LTYPE;
	else if (_tcscmp(strValue, _T("STYLE"))==0)
		pDxf->Read.CurrentTableType = TAB_STYLE;
	else if (_tcscmp(strValue, _T("DIMSTYLE"))==0)
		pDxf->Read.CurrentTableType = TAB_DIMSTYLE;
	else
		pDxf->Read.CurrentTableType = TAB_UNKNOWN;

	return pDxf->Read.CurrentTableType;
}

BOOL CCAD_IO::FindParamFromDxfFile( PDXF pDxf, int GroupCode, LPCTSTR valuestr )
{
	int		groupcode;
	TCHAR	value[2048];
	BOOL	found;

	found = FALSE;
	dxfStorePos(pDxf);
	while(/*!feof(pDxf->pStream)*/pDxf->Read.CurrentPos<pDxf->Read.FileSize)
	{
/*		if(fscanf(pDxf->pStream, "%d", &groupcode)<=0)
		{
			// file read error
			break;
		}

		ReadLine(pDxf, value);*/

		TCHAR strGroupCode[32];
		ReadLine(pDxf, strGroupCode);
		groupcode = _tstoi(strGroupCode);
		ReadLine(pDxf, value);

		if((groupcode==GroupCode) && (_tcscmp(valuestr, value)==0))
		{
			found = TRUE;
			break;
		}
	}

	if(!found)
		dxfRestorePos(pDxf);

	return found;
}

BOOL CCAD_IO::dxfFindBlockHeader( HDXF hDxf, PDXFBLOCKHEADER pBlockHeader )
{
	PDXF	pDxf;

	// Initialize pDxf ------------------
	if((pDxf = InitilizePDXF(hDxf))==NULL)
		return FALSE;

	// Check if current section is BLOCKS
	if(pDxf->Read.CurrentSection!=SEC_BLOCKS)
	{
		// Current section is not BLOCKS
		GlobalUnlock(hDxf);
		return FALSE;
	}

	dxfStorePos(pDxf);
	if(FindParamFromDxfFile(pDxf, 0, _T("BLOCK")))
		ReadBlockHeader(pDxf, pBlockHeader);
	else
	{
		// Can not read block header
		dxfRestorePos(pDxf);
		GlobalUnlock(hDxf);
		return FALSE;
	}
	
	// UnInitilize hDxf -----------------
	return UnInitilizePDXF(hDxf);
}
//////////////////////////////////////////////////////////
/////  Modified  2016/5/15
/////////////////////////////////////////////////////////
void CCAD_IO::ReadBlockHeader( PDXF pDxf, PDXFBLOCKHEADER pBlockHeader )
{
	int		GCode;
	TCHAR	strValue[2048];

	dxfStorePos(pDxf);
	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy_s(pBlockHeader->LayerName, strValue);
			break;
		case 2:		// Block Name
			_tcscpy(pBlockHeader->Name, strValue);
			break;
		case 70:	// Block-type flags
			pBlockHeader->Flags = char(_tstoi(strValue));
		case 10:	// Base point X
			pBlockHeader->BasePoint.x = _tstoi(strValue);
			break;
		case 20:	// Base point Y
			pBlockHeader->BasePoint.y = _tstoi(strValue);
			break;
		case 30:	// Base point Z
			pBlockHeader->BasePoint.z = _tstoi(strValue);
			break;
		case 3:		// Block Name
			_tcscpy(pBlockHeader->Name, strValue);
			break;
		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}

	if((GCode==0) && (_tcscmp(strValue, _T("ENDBLK"))==0))
	{
		pDxf->Read.isBlockOpen = FALSE;

		do{
			dxfStorePos(pDxf);
			ReadParamFromDxfFile(pDxf, GCode, strValue);
		} while(GCode!=0);

		if(_tcscmp(strValue, _T("ENDSEC"))==0)
			pDxf->Read.CurrentSection = SEC_NOTSET; // Blocks section has been finished
		else // Reached to next block
			dxfRestorePos(pDxf);
	}
	else
	{
		dxfRestorePos(pDxf);
		pDxf->Read.isBlockOpen = TRUE;
	}
}

/*-------------------------------------------------------------------*
 |  ReadLineData                                                     |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTLINE pLine = pointer to Line structure                |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadLineData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTLINE pLine )
{
	ZeroMemory(pLine, sizeof(DXFENTLINE));

	pEntityHeader->EntityType = ENT_LINE;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	//  (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// Start point X
			pLine->Point0.x = _tstof(strValue);
			break;
		case 20:	// Start point Y
			pLine->Point0.y = _tstof(strValue);
			break;
		case 30:	// Start point Z
			pLine->Point0.z = _tstof(strValue);
			break;
		case 11:	// End point X
			pLine->Point1.x = _tstof(strValue);
			break;
		case 21:	// End point Y
			pLine->Point1.y = _tstof(strValue);
			break;
		case 31:	// End point Z
			pLine->Point1.z = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}

	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadPointData                                                    |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTPOINT pPoint = pointer to Point structure             |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadPointData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTPOINT pPoint )
{
	ZeroMemory(pPoint, sizeof(DXFENTPOINT));

	pEntityHeader->EntityType = ENT_POINT;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// Point location X
			pPoint->Point0.x = _tstof(strValue);
			break;
		case 20:	// Point location Y
			pPoint->Point0.y = _tstof(strValue);
			break;
		case 30:	// Point location Z
			pPoint->Point0.z = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadCircleData                                                   |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTCIRCLE pPoint = pointer to Circle structure           |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadCircleData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTCIRCLE pCircle )
{
	ZeroMemory(pCircle, sizeof(DXFENTCIRCLE));

	pEntityHeader->EntityType = ENT_CIRCLE;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// Center point X
			pCircle->Point0.x = _tstof(strValue);
			break;
		case 20:	// Center point Y
			pCircle->Point0.y = _tstof(strValue);
			break;
		case 30:	// Center point Z
			pCircle->Point0.z = _tstof(strValue);
			break;
		case 40:	// Radius
			pCircle->Radius = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}
	
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadEllipseData                                                  |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTCIRCLE pPoint = pointer to Circle structure           |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadEllipseData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTELLIPSE pEllipse )
{
	ZeroMemory(pEllipse, sizeof(DXFENTELLIPSE));

	pEntityHeader->EntityType = ENT_ELLIPSE;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// Center point X
			pEllipse->CenterPoint.x = _tstof(strValue);
			break;
		case 20:	// Center point Y
			pEllipse->CenterPoint.y = _tstof(strValue);
			break;
		case 30:	// Center point Z
			pEllipse->CenterPoint.z = _tstof(strValue);
			break;
		case 11:	// Endpoint of major axis X
			pEllipse->MajorAxisEndPoint.x = _tstof(strValue);
			break;
		case 21:	// Endpoint of major axis Y
			pEllipse->MajorAxisEndPoint.y = _tstof(strValue);
			break;
		case 31:	// Endpoint of major axis Z
			pEllipse->MajorAxisEndPoint.z = _tstof(strValue);
			break;
		case 40:	// Ratio of minor axis to major axis
			pEllipse->MinorToMajorRatio = _tstof(strValue);
			break;
		case 41:	// Start parameter (this value is 0.0 for a full ellipse)
			pEllipse->StartParam = _tstof(strValue);
			break;
		case 42:	// End parameter (this value is 2pi for a full ellipse)
			pEllipse->EndParam = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}
	
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}
/*-------------------------------------------------------------------*
 |  ReadTextData                                                     |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTTEXT pText = pointer to Text structure                |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadTextData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTTEXT pText )
{
	ZeroMemory(pText, sizeof(DXFENTTEXT));

	pEntityHeader->EntityType = ENT_TEXT;
	pText->TextData.Justification = 0;
	pText->TextData.WidthFactor = 1.;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 7:		// Text Style Name
			_tcscpy(pText->TextData.TextStyleName, strValue);
			break;
		case 10:	// First alignment point (in OCS) X
			pText->Point0.x = _tstof(strValue);
			break;
		case 20:	// First alignment point (in OCS) Y
			pText->Point0.y = _tstof(strValue);
			break;
		case 30:	// First alignment point (in OCS) Z
			pText->Point0.z = _tstof(strValue);
			break;
		case 72:	// Horizontal text justification type (default = 0)
/*
Horizontal text justification type (optional, default = 0) integer codes (not bit-coded)
0 = Left; 1= Center; 2 = Right
3 = Aligned (if vertical alignment = 0)
4 = Middle (if vertical alignment = 0)
5 = Fit (if vertical alignment = 0)
See the Group 72 and 73 integer codes table for clarification.
*/
			pText->TextData.Justification = (pText->TextData.Justification & 0xff00) | _tstoi(strValue);
			break;
		case 73:	// Vertical text justification type (default = 0)
/*
Vertical text justification type (optional, default = 0): integer codes (not bit- coded):
0 = Baseline; 1 = Bottom; 2 = Middle; 3 = Top
See the Group 72 and 73 integer codes table for clarification.
*/
			pText->TextData.Justification = (pText->TextData.Justification & 0x00ff) | _tstoi(strValue) << 8;
			break;
		case 11:	// Second alignment point (in OCS) X
			pText->TextData.SecondAlignmentPoint.x = _tstof(strValue);
			break;
		case 21:	// Second alignment point (in OCS) Y
			pText->TextData.SecondAlignmentPoint.y = _tstof(strValue);
			break;
		case 31:	// Second alignment point (in OCS) Z
			pText->TextData.SecondAlignmentPoint.z = _tstof(strValue);
			break;
		case 40:	// Text Height
			pText->TextData.Height = _tstof(strValue);
			break;
		case 41:	// Width Factor
			pText->TextData.WidthFactor = _tstof(strValue);
			break;
		case 50:	// Text Rotation Angle
			pText->TextData.RotationAngle = _tstof(strValue);
			break;
		case 1:		// Default value (the string itself)
			_tcscpy(pText->strText, (LPCTSTR)strValue);
//			_tcscpy_s(pText->strText,_countof(strValue),strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}
/*===========================================================================
  CCAD_IO::ReadMTextData  -  fixes needed before the outline can be built

  (1) Group 3 is ignored at the moment.
      AutoCAD splits the MTEXT contents into 250 character chunks: every
      chunk except the last one is written as group 3, the last one as
      group 1. Reading only group 1 therefore loses everything but the
      tail of a long MTEXT.

  (2) Group 41 is NOT a width factor.
      For MTEXT, 41 is the reference rectangle width. Storing it in
      TextData.WidthFactor stretches the glyphs by that value (a 100 mm
      wide box turns into a width factor of 100). MTEXT has no width
      factor of its own - it comes from the style or from the inline
      \W code.

  (3) Group 73 does not exist for MTEXT.
      For MTEXT the attachment point is group 71 alone; the "| 73 << 8"
      line corrupts the MTJ_ value that was just decoded.

  (4) Group 71 default is 1 (top-left), not 0.
===========================================================================*/

BOOL CCAD_IO::ReadMTextData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTMTEXT pText )
{
	ZeroMemory(pText, sizeof(DXFENTMTEXT));

	pEntityHeader->EntityType = ENT_MTEXT;
	pText->TextData.Justification = MTJ_TOPLEFT;   // (4) DXF default = 1
	pText->PtDirFont.x = 0;                        // 0,0 = "no direction vector"
	pText->PtDirFont.y = 0;
	pText->PtDirFont.z = 0;
	pText->TextData.WidthFactor = 1.0;             // (2) MTEXT has no width factor

	CString strAll;                                // (1) group 3 + group 1
	strAll.Empty();

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 7:		// Text Style Name
			_tcscpy(pText->TextData.TextStyleName, strValue);
			break;
		case 10:	// Insertion point (in OCS) X
			pText->Point0.x = _tstof(strValue);
			break;
		case 20:
			pText->Point0.y = _tstof(strValue);
			break;
		case 30:
			pText->Point0.z = _tstof(strValue);
			break;
		case 11:	// X axis direction vector (in WCS)
			pText->PtDirFont.x = _tstof(strValue);
			break;
		case 21:
			pText->PtDirFont.y = _tstof(strValue);
			break;
		case 31:
			pText->PtDirFont.z = _tstof(strValue);
			break;
		case 71:	// Attachment point
			switch(_tstoi(strValue))
			{
				case 1: pText->TextData.Justification = MTJ_TOPLEFT; break;
				case 2: pText->TextData.Justification = MTJ_TOPCENTER; break;
				case 3: pText->TextData.Justification = MTJ_TOPRIGHT; break;
				case 4: pText->TextData.Justification = MTJ_MIDDLELEFT; break;
				case 5: pText->TextData.Justification = MTJ_MIDDLECENTER; break;
				case 6: pText->TextData.Justification = MTJ_MIDDLERIGHT; break;
				case 7: pText->TextData.Justification = MTJ_BOTTOMLEFT; break;
				case 8: pText->TextData.Justification = MTJ_BOTTOMCENTER; break;
				case 9: pText->TextData.Justification = MTJ_BOTTOMRIGHT; break;
			}
			break;
		case 72:	// Drawing direction (1=left to right, 3=top to bottom, 5=by style)
			break;
		// case 73:	// (3) REMOVED - not an MTEXT group code
		case 40:	// Nominal text height
			pText->TextData.Height = _tstof(strValue);
			break;
		case 41:	// (2) Reference rectangle width - NOT a width factor.
			//     DXFENTMTEXT has no field of its own and adding one would
			//     change sizeof(ENTMTEXT) (CMyMText::Serialize writes it with
			//     ar.Write(...,sizeof)). MTEXT has no per-entity width factor,
			//     so the value is carried in the WidthFactor field and picked
			//     up by CMyMText::SetMTextData(), which then forces it to 1.0.
			pText->TextData.WidthFactor = _tstof(strValue);
			break;
		case 44:	// Line spacing factor (0.25 - 4.0, default 1.0)
			//     pText->LineSpaceFactor = _tstof(strValue);
			//     NOTE: adding a field to DXFENTMTEXT changes sizeof(ENTMTEXT),
			//     which CMyMText::Serialize writes with ar.Write(...,sizeof).
			//     Bump the IMPLEMENT_SERIAL schema before doing that.
			break;
		case 50:	// Rotation angle.
			//     The DXF reference says radians, but AutoCAD writes degrees.
			//     Groups 11/21/31 are authoritative when present, so this is
			//     only a fallback.
			pText->TextData.RotationAngle = _tstof(strValue);
			break;
		case 3:		// (1) contents chunk (250 characters, repeats)
			strAll += strValue;
			break;
		case 1:		// (1) last contents chunk
			strAll += strValue;
			break;
		case 210:
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
		case 101:
			{
			// Embedded Object section: stop reading MTEXT data here.
			dxfStorePos(pDxf);
			ReadParamFromDxfFile(pDxf, GCode, strValue);
			while(GCode != 0)
			{
					dxfStorePos(pDxf);
					ReadParamFromDxfFile(pDxf, GCode, strValue);
			}
			goto mtext_read_done;
			}break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
mtext_read_done:

	// (1) copy the assembled contents, truncating to the struct buffer size
	{
		int nMax = (int)(sizeof(pText->strText) / sizeof(TCHAR)) - 1;
		_tcsncpy(pText->strText, (LPCTSTR)strAll, nMax);
		pText->strText[nMax] = 0;
	}

	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadArcData                                                      |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTARC pArc = pointer to Arc structure                   |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadArcData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTARC pArc )
{
	ZeroMemory(pArc, sizeof(DXFENTARC));

	pEntityHeader->EntityType = ENT_ARC;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// Center point X
			pArc->Point0.x = _tstof(strValue);
			break;
		case 20:	// Center point Y
			pArc->Point0.y = _tstof(strValue);
			break;
		case 30:	// Center point Z
			pArc->Point0.z = _tstof(strValue);
			break;
		case 40:	// Radius
			pArc->Radius = _tstof(strValue);
			break;
		case 50:	// Start angle
			pArc->StartAngle = _tstof(strValue);
			break;
		case 51:	// End angle
			pArc->EndAngle = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadSolidData                                                    |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTSOLID pSolid = pointer to Solid structure             |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadSolidData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTSOLID pSolid )
{
	ZeroMemory(pSolid, sizeof(DXFENTSOLID));

	pEntityHeader->EntityType = ENT_SOLID;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// First corner X
			pSolid->Point0.x = _tstof(strValue);
			break;
		case 20:	// First corner Y
			pSolid->Point0.y = _tstof(strValue);
			break;
		case 30:	// First corner Z
			pSolid->Point0.z = _tstof(strValue);
			break;
		case 11:	// Second corner X
			pSolid->Point1.x = _tstof(strValue);
			break;
		case 21:	// Second corner Y
			pSolid->Point1.y = _tstof(strValue);
			break;
		case 31:	// Second corner Z
			pSolid->Point1.z = _tstof(strValue);
			break;
		case 12:	// Third corner X
			pSolid->Point2.x = _tstof(strValue);
			pSolid->Point3.x = _tstof(strValue);
			break;
		case 22:	// Third corner Y
			pSolid->Point2.y = _tstof(strValue);
			pSolid->Point3.y = _tstof(strValue);
			break;
		case 32:	// Third corner Z
			pSolid->Point2.z = _tstof(strValue);
			pSolid->Point3.z = _tstof(strValue);
			break;
		case 13:	// Fourth corner X
			pSolid->Point3.x = _tstof(strValue);
			break;
		case 23:	// Fourth corner Y
			pSolid->Point3.y = _tstof(strValue);
			break;
		case 33:	// Fourth corner Z
			pSolid->Point3.z = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadInsertData                                                   |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTINSERT pInsert = pointer to Insert structure          |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadInsertData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTINSERT pInsert )
{
	ZeroMemory(pInsert, sizeof(DXFENTINSERT));

	pEntityHeader->EntityType = ENT_INSERT;
	pInsert->XScale = 1;
	pInsert->YScale = 1;
	pInsert->ZScale = 1;
	pInsert->RotationAngle = 0;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 2:		// Block Name
			_tcscpy(pInsert->BlockHeaderName, strValue);
			break;
		case 10:	// Insertion point X
			pInsert->Point0.x = _tstof(strValue);
			break;
		case 20:	// Insertion point Y
			pInsert->Point0.y = _tstof(strValue);
			break;
		case 30:	// Insertion point Z
			pInsert->Point0.z = _tstof(strValue);
			break;
		case 41:	// X scale factor (optional; default = 1)
			pInsert->XScale = _tstof(strValue);
			break;
		case 42:	// Y scale factor (optional; default = 1)
			pInsert->YScale = _tstof(strValue);
			break;
		case 43:	// Z scale factor (optional; default = 1)
			pInsert->ZScale = _tstof(strValue);
			break;
		case 50:	// Rotation angle (optional; default = 0)
			pInsert->RotationAngle = _tstof(strValue);
			break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}

BOOL CCAD_IO::ReadSplineData(PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTSPLINE pSpline)
{
    ZeroMemory(pSpline, sizeof(DXFENTSPLINE));
    pEntityHeader->EntityType = ENT_SPLINE;
 
    pSpline->TolKnot    = 1.0e-7;
    pSpline->TolContolPt = 1.0e-7;
    pSpline->TolFitPt   = 1.0e-10;
    pSpline->Degree     = 0;
    pSpline->nKnot      = 0;
    pSpline->nControlPt = 0;
    pSpline->nFitPt     = 0;
 
    // 동적 크기를 모르므로 벡터에 먼저 담음
    std::vector<double>    knots;
    std::vector<double>    weights;   // ★ 코드 41 (rational 스플라인용)
    std::vector<REALPOINT> ctrPts;
    std::vector<REALPOINT> fitPts;
 
    ReadParamFromDxfFile(pDxf, GCode, strValue);
 
    // ------------------------------------------------------------------
    // 헤더 + 모든 데이터를 한 루프에서 처리
    // (코드 10/11이 나와도 루프를 끊지 않고 switch 안에서 처리)
    // ------------------------------------------------------------------
    while (GCode != 0)
    {
        switch (GCode)
        {
        // ---- 엔티티 헤더 ----
        case 8:   _tcscpy(pEntityHeader->LayerName, strValue);          break;
        case 62:  pEntityHeader->Color          = _tstoi(strValue);     break;
        case 60:  pEntityHeader->Visible        = _tstoi(strValue);     break;
        case 6:   _tcscpy(pEntityHeader->LTypeName, strValue);          break;
        case 39:  pEntityHeader->Thickness      = _tstof(strValue);     break;
        case 48:  pEntityHeader->LineTypeScale  = _tstof(strValue);     break;
        case 210: pEntityHeader->ExtrusionDirection[0] = _tstof(strValue); break;
        case 220: pEntityHeader->ExtrusionDirection[1] = _tstof(strValue); break;
        case 230: pEntityHeader->ExtrusionDirection[2] = _tstof(strValue); break;
 
        // ---- spline 플래그 / 차수 / 개수 ----
        case 70: pSpline->Flag       = (unsigned short)_tstoi(strValue); break;
        case 71: pSpline->Degree     = _tstoi(strValue);                 break;
        case 72: /* nKnot — 실제 개수는 벡터 크기로 결정 */             break;
        case 73: /* nControlPt */                                        break;
        case 74: /* nFitPt    */                                         break;
 
        // ---- 공차 ----
        case 42: pSpline->TolKnot     = _tstof(strValue); break;
        case 43: pSpline->TolContolPt = _tstof(strValue); break;
        case 44: pSpline->TolFitPt    = _tstof(strValue); break;
 
        // ---- 노트값 (반복) ----
        case 40: knots.push_back(_tstof(strValue));   break;
 
        // ★ 가중치 (반복, rational 스플라인) ----
        case 41: 
					weights.push_back(_tstof(strValue)); 
					break;
 
        // ---- 제어점 X (10), Y (20), Z (30) ----
        case 10:
        {
            REALPOINT pt = {0.0, 0.0, 0.0};
            pt.x = _tstof(strValue);
            ctrPts.push_back(pt);
            break;
        }
        case 20:
            if (!ctrPts.empty()) ctrPts.back().y = _tstof(strValue);
            break;
        case 30:
            if (!ctrPts.empty()) ctrPts.back().z = _tstof(strValue);
            break;
 
        // ---- fit point X (11), Y (21), Z (31) ----
        case 11:
        {
            REALPOINT pt = {0.0, 0.0, 0.0};
            pt.x = _tstof(strValue);
            fitPts.push_back(pt);
            break;
        }
        case 21:
            if (!fitPts.empty()) fitPts.back().y = _tstof(strValue);
            break;
        case 31:
            if (!fitPts.empty()) fitPts.back().z = _tstof(strValue);
            break;
 
        // ---- 시작/끝 탄젠트 ----
        case 12: pSpline->StartTanget.x = _tstof(strValue); break;
        case 22: pSpline->StartTanget.y = _tstof(strValue); break;
        case 32: pSpline->StartTanget.z = _tstof(strValue); break;
        case 13: pSpline->EndTanget.x   = _tstof(strValue); break;
        case 23: pSpline->EndTanget.y   = _tstof(strValue); break;
        case 33: pSpline->EndTanget.z   = _tstof(strValue); break;
        }
 
        dxfStorePos(pDxf);
        ReadParamFromDxfFile(pDxf, GCode, strValue);
    }
 
    // ------------------------------------------------------------------
    // 벡터 -> new[] 배열로 옮김
    // ------------------------------------------------------------------
    if (!knots.empty())
    {
        pSpline->nKnot      = (int)knots.size();
        pSpline->pKnotValue = new double[pSpline->nKnot];
        for (int i = 0; i < pSpline->nKnot; i++)
            pSpline->pKnotValue[i] = knots[i];
    }
 
    if (!ctrPts.empty())
    {
        pSpline->nControlPt = (int)ctrPts.size();
        pSpline->pCtrPt     = new REALPOINT[pSpline->nControlPt];
        for (int i = 0; i < pSpline->nControlPt; i++)
            pSpline->pCtrPt[i] = ctrPts[i];
    }
 
    if (!fitPts.empty())
    {
        pSpline->nFitPt = (int)fitPts.size();
        pSpline->pFitPt = new REALPOINT[pSpline->nFitPt];
        for (int i = 0; i < pSpline->nFitPt; i++)
            pSpline->pFitPt[i] = fitPts[i];
    }
 
		if (!weights.empty())
		{
				pSpline->nWeight = (int)weights.size();
				pSpline->pWeight = new double[pSpline->nWeight];
				for (int i = 0; i < pSpline->nWeight; i++)
						pSpline->pWeight[i] = weights[i];
		}
    // ------------------------------------------------------------------
    // weight 배열을 SetContorlPoint / DxfSplineToPolyline 에 전달하려면
    // pSpline 에 임시 보관하거나 호출부에서 별도 처리해야 함
    // (구조체에 pWeight 멤버가 없으므로 아래 방법 중 선택)
    //
    // 방법 A: 호출부에서 weight 벡터를 직접 받아 DxfSplineToPolyline 에 넘김
    // 방법 B: ENT_SPLINE case 에서 CSpline_NURBS::SetContorlPoint 를 수정해
    //         weight 도 함께 세팅
    //
    // 현재 구조에서는 방법 A 가 가장 간단 (아래 SetContorlPoint 수정 참고)
    // ------------------------------------------------------------------
 
    return TRUE;
}
 

//*************************************************************************
// This code is implemented by Tran duy Dung 2003/10/21
/*-------------------------------------------------------------------*
 |  ReadPolyLineData                                                 |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTLINE pPolyLine = pointer to PolyLine structure        |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadLeaderData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTLEADER pLeader )
{
	ZeroMemory(pLeader, sizeof(DXFENTLEADER));

	pEntityHeader->EntityType = ENT_LEADER;
	pLeader->FlagCreateStyle = 3;
	pLeader->FlagLineStyle = 0;
	pLeader->FlagHookDir = 1;

	ReadParamFromDxfFile(pDxf, GCode, strValue);	
	while(GCode!=10)
	{
		switch(GCode)
		{
		case 3:		// Line Type
			_tcscpy(pLeader->strDimStyleName, strValue);
			break;
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 40:	// height
			pLeader->textHeight = _tstof(strValue);
			break;	
		case 41:	// Thickness
			pLeader->textWidth = _tstof(strValue);
			break;
		case 71:	// 71 화살촉 플래그 0=작동불능 1=작동가능
			pLeader->FlagArrow = _tstoi(strValue);
			break;	
		case 72:	// 71 화살촉 플래그 0=작동불능 1=작동가능
			pLeader->FlagLineStyle = _tstoi(strValue);
			break;	
		case 73:	// 71 화살촉 플래그 0=작동불능 1=작동가능
			pLeader->FlagCreateStyle = _tstoi(strValue);
			break;	
		case 74:	// 71 화살촉 플래그 0=작동불능 1=작동가능
			pLeader->FlagHookDir = _tstoi(strValue);
			break;	
		case 75:	// 71 화살촉 플래그 0=작동불능 1=작동가능
			pLeader->FlagHook = _tstoi(strValue);
			break;	
 		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}

	// Reading Vertex Data
	SimpleList<DXFENTLEADERDATA> vertices;
	DXFENTLEADERDATA Vertex;
	do
	{
		do
		{
			switch(GCode)
			{
				case 0:
					goto NEXT;
					break;
				case 10:	// Start point X
					Vertex.Point.x = _tstof(strValue);
					break;		
				case 20:	// Start point X
					Vertex.Point.y = _tstof(strValue);
					break;		
				case 30:	// Start point X
					Vertex.Point.z = _tstof(strValue);
					break;		
				case 210:	// End angle
					pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
					break;
				case 220:	// End angle
					pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
					break;
				case 230:	// End angle
					pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
					break;
 			}
			dxfStorePos(pDxf);
			ReadParamFromDxfFile(pDxf, GCode, strValue);
		}while(GCode!=10);
NEXT:
		vertices.add(Vertex);		
	}while(GCode!=0);

	int i=0;
	i = pLeader->nNode = vertices.getSize();
	pLeader->pNode = new DXFENTLEADERDATA[pLeader->nNode];
	i = 0;
	vertices.start();
	while (vertices.next()) {
		pLeader->pNode[i] = vertices.get();		
		i++;
	}
	
	return TRUE;
}

//*************************************************************************
// This code is implemented by Tran duy Dung 2003/10/21
/*-------------------------------------------------------------------*
 |  ReadPolyLineData                                                 |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTLINE pPolyLine = pointer to PolyLine structure        |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadPolyLineData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTPOLYLINE pPolyLine )
{
	ZeroMemory(pPolyLine, sizeof(DXFENTPOLYLINE));

	pEntityHeader->EntityType = ENT_POLYLINE;
	pPolyLine->Flag = 0;

	ReadParamFromDxfFile(pDxf, GCode, strValue);	
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	//  (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;	
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 70:	// Polyline flag (bit-coded); default is 0
			pPolyLine->Flag = _tstoi(strValue);
			break;	
 		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}

	// Reading Vertex Data
	SimpleList<DXFENTVERTEX> vertices;
	DXFENTVERTEX Vertex;
	while((GCode==0) && (_tcscmp(strValue,_T("VERTEX"))==0))
	{
		Vertex.Bulge = 0.;
		Vertex.StartWidth = 0.;
		Vertex.EndWidth = 0.;
		Vertex.TangentDir = 0.;
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);	
		while(GCode!=0){
			switch(GCode)
			{
				case 10:	// Start point X
					Vertex.Point.x = _tstof(strValue);
					break;		
				case 20:	// Start point X
					Vertex.Point.y = _tstof(strValue);
					break;		
				case 30:	// Start point X
					Vertex.Point.z = _tstof(strValue);
					break;		
				case 40:	// Bulge (optional; default is 0)
					Vertex.StartWidth = _tstof(strValue);
					break;		
				case 41:	// Bulge (optional; default is 0)
					Vertex.EndWidth = _tstof(strValue);
					break;		
				case 42:	// Bulge (optional; default is 0)
					Vertex.Bulge = _tstof(strValue);
					break;		
				case 210:	// End angle
					pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
					break;
				case 220:	// End angle
					pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
					break;
				case 230:	// End angle
					pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
					break;
 			}
			dxfStorePos(pDxf);
			ReadParamFromDxfFile(pDxf, GCode, strValue);
		}
		vertices.add(Vertex);		
	}

	pPolyLine->nVertex = vertices.getSize();
	pPolyLine->pVertex = new DXFENTVERTEX[pPolyLine->nVertex];
	int i=0;
	vertices.start();
	while (vertices.next()) {
		pPolyLine->pVertex[i] = vertices.get();		
		i++;
	}
	
	return TRUE;
}

BOOL CCAD_IO::ReadLWPolyLineData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTLWPOLYLINE pPolyLine )
{
	ZeroMemory(pPolyLine, sizeof(DXFENTLWPOLYLINE));

	pEntityHeader->EntityType = ENT_LWPOLYLINE;
	pPolyLine->Flag = 0;
	pPolyLine->Elevation = 0.;

	ReadParamFromDxfFile(pDxf, GCode, strValue);	
	while(GCode!=0)
	{
		if(GCode == 10)
		{
			break;
		}
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 38:	// Thickness
			pPolyLine->Elevation = _tstof(strValue);
			break;	
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;	
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 70:	// Polyline flag (bit-coded); default is 0 1=closed 128= plinegen
			pPolyLine->Flag = _tstoi(strValue);
			break;	
		case 90:	// Polyline flag (bit-coded); default is 0
			pPolyLine->nVertex = _tstoi(strValue);
			break;	
 		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}

	// Reading Vertex Data
	SimpleList<DXFENT_LW_VERTEX> vertices;
	do
	{
		DXFENT_LW_VERTEX Vertex;
		memset(&Vertex,0,sizeof(DXFENT_LW_VERTEX));
		Vertex.Bulge = 0.;
//		Vertex.StartWidth = 0.;
//		Vertex.EndWidth = 0.;
		do
		{
			switch(GCode)
			{
				case 10:	// Start point X
					Vertex.Point.x = _tstof(strValue);
					break;		
				case 20:	// Start point y
					Vertex.Point.y = _tstof(strValue);
					break;		
				case 30:	// Start point X
//					Vertex.Point.z = _tstof(strValue);
					break;		
				case 40:	// Bulge (optional; default is 0)
//					Vertex.StartWidth = _tstof(strValue);
					break;		
				case 41:	// Bulge (optional; default is 0)
//					Vertex.EndWidth = _tstof(strValue);
					break;		
				case 42:	// Bulge (optional; default is 0)
					Vertex.Bulge = _tstof(strValue);
					break;		
				case 210:	// End angle
					pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
					break;
				case 220:	// End angle
					pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
					break;
				case 230:	// End angle
					pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
					break;
 			}
			dxfStorePos(pDxf);
			ReadParamFromDxfFile(pDxf, GCode, strValue);
		}while((GCode!=10) && (GCode!=0));
		vertices.add(Vertex);		
	}while(GCode!=0);

	pPolyLine->nVertex = vertices.getSize();
	pPolyLine->pVertex = new DXFENT_LW_VERTEX[pPolyLine->nVertex];
	int i=pPolyLine->nVertex-1;
	vertices.start();
	while (vertices.next()) {
		pPolyLine->pVertex[i] = vertices.get();		
		i--;
	}
	
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadDimensionData                                                |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |      PDXFENTDIMENSION pDimension = pointer to Dimension structure |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadDimensionData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTDIMENSION pDimension )
{
	ZeroMemory(pDimension, sizeof(DXFENTDIMENSION));

	pEntityHeader->EntityType = ENT_DIMENSION;

	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 8:		// Layer Name
			_tcscpy(pEntityHeader->LayerName, strValue);
			break;
		case 62:	// Color
			pEntityHeader->Color = _tstoi(strValue);
			break;
		case 60:	// Visibility (0=visible, 1=Invisible)
			pEntityHeader->Visible = _tstoi(strValue);
			break;
		case 6:		// Line Type
			_tcscpy(pEntityHeader->LTypeName, strValue);
			break;
		case 39:	// Thickness
			pEntityHeader->Thickness = _tstof(strValue);
			break;	
		case 48:	// Linetype scale
			pEntityHeader->LineTypeScale = _tstof(strValue);
			break;
		case 10:	// Definition point (in WCS) X
			pDimension->DimLineDefPoint.x = _tstof(strValue);
//			pDimension->DefPoint4.x = _tstof(strValue);
//			pDimension->DefPoint3.x = _tstof(strValue);
			break;
		case 20:	// Definition point (in WCS) Y
			pDimension->DimLineDefPoint.y = _tstof(strValue);
//			pDimension->DefPoint4.y = _tstof(strValue);
//			pDimension->DefPoint3.y = _tstof(strValue);
			break;
		case 30:	// Definition point (in WCS) Z
			pDimension->DimLineDefPoint.z = _tstof(strValue);
//			pDimension->DefPoint4.z = _tstof(strValue);
//			pDimension->DefPoint3.z = _tstof(strValue);
			break;
		case 11:	//Middle point of dimension text (in OCS) X
			pDimension->DimTextDefPoint.x = _tstof(strValue);
			break;
		case 21:	// Middle point of dimension text (in OCS) Y
			pDimension->DimTextDefPoint.y = _tstof(strValue);
			break;
		case 31:	// Middle point of dimension text (in OCS) Z
			pDimension->DimTextDefPoint.z = _tstof(strValue);
			break;
		case 12:	// Definition point for linear and angular dimensions (in WCS) X
			pDimension->DimInsertDefPoint.x = _tstof(strValue);
			break;
		case 22:	// Definition point for linear and angular dimensions (in WCS) Y
			pDimension->DimInsertDefPoint.y = _tstof(strValue);
			break;
		case 32:	// Definition point for linear and angular dimensions (in WCS) Z
			pDimension->DimInsertDefPoint.z = _tstof(strValue);
			break;
		case 13:	// Definition point for linear and angular dimensions (in WCS) X
			pDimension->DefPoint3.x = _tstof(strValue);
			break;
		case 23:	// Definition point for linear and angular dimensions (in WCS) Y
			pDimension->DefPoint3.y = _tstof(strValue);
			break;
		case 33:	// Definition point for linear and angular dimensions (in WCS) Z
			pDimension->DefPoint3.z = _tstof(strValue);
			break;
		case 14:	// Definition point for linear and angular dimensions (in WCS) X
			pDimension->DefPoint4.x = _tstof(strValue);
			break;
		case 24:	// Definition point for linear and angular dimensions (in WCS) Y
			pDimension->DefPoint4.y = _tstof(strValue);
			break;
		case 34:	// Definition point for linear and angular dimensions (in WCS) Z
			pDimension->DefPoint4.z = _tstof(strValue);
			break;
		case 15:	// Definition point for linear and angular dimensions (in WCS) X
			pDimension->DimArcDefPoint.x = _tstof(strValue);
			break;
		case 25:	// Definition point for linear and angular dimensions (in WCS) Y
			pDimension->DimArcDefPoint.y = _tstof(strValue);
			break;
		case 35:	// Definition point for linear and angular dimensions (in WCS) Z
			pDimension->DimArcDefPoint.z = _tstof(strValue);
			break;
		case 16:	// Definition point for linear and angular dimensions (in WCS) X
			pDimension->DimAngleDefPoint.x = _tstof(strValue);
			break;
		case 26:	// Definition point for linear and angular dimensions (in WCS) Y
			pDimension->DimAngleDefPoint.y = _tstof(strValue);
			break;
		case 36:	// Definition point for linear and angular dimensions (in WCS) Z
			pDimension->DimAngleDefPoint.z = _tstof(strValue);
			break;
		case 53:	// The rotation angle of the dimension text away from its default orientation (the direction of the dimension line)
			pDimension->DimRotationAngle = _tstof(strValue);
			break;
		case 3:		// Dimension style name
			_tcscpy(pDimension->DimStyleName, strValue);
			break;
		case 42:		
			pDimension->DimRealLength = _tstof(strValue);
			break;
		case 1:		// Dimension text explicitly entered by the user. Optional; default is the measurement. 
			//If null or "<>", the dimension measurement is drawn as the text, 
			//if " " (one blank space), the text is suppressed.
			_tcscpy(pDimension->DimText, strValue);
			break;
		case 2:		// Name of the block that contains the entities that make up the dimension picture
			_tcscpy(pDimension->BlockName, strValue);
			break;
		case 70:	// Dimension type
			pDimension->DimType70 = _tstoi(strValue);
/*
0 = Rotated, horizontal, or vertical; 1 = Aligned;
2 = Angular; 3 = Diameter; 4 = Radius; 
5 = Angular 3 point; 6 = Ordinate;
32 = Indicates that the block reference (group code 2) is referenced by this dimension only.
64 = Ordinate type. This is a bit value (bit 7) used only with integer value 6. 
If set, ordinate is X-type; if not set, ordinate is Y-type. 
128 = This is a bit value (bit 8) added to the other group 70 values 
if the dimension text has been positioned at a user-defined location 
rather than at the default location.
*/
			break;
		case 71:	// Attachment point:
			{
/*
1 = Top left; 2 = Top center; 3 = Top right; 
4 = Middle left; 5 = Middle center; 6 = Middle right;
7 = Bottom left; 8 = Bottom center; 9 = Bottom right
*/
				pDimension->DimAttach71 = _tstoi(strValue);
			}break;
		case 210:	// End angle
			pEntityHeader->ExtrusionDirection[0] = _tstof(strValue);
			break;
		case 220:	// End angle
			pEntityHeader->ExtrusionDirection[1] = _tstof(strValue);
			break;
		case 230:	// End angle
			pEntityHeader->ExtrusionDirection[2] = _tstof(strValue);
			break;
 		}

		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  SetEntityHeaderDefaultValues                                     |
 |  Inputs:                                                          |
 |      PDXFENTITYHEADER pEntityHeader =                             |
 |                  pointer to entity data header                    |
 |  Output: Nothing!                                                 |
 *-------------------------------------------------------------------*/
void CCAD_IO::SetEntityHeaderDefaultValues( PDXFENTITYHEADER pEntityHeader )
{
	ZeroMemory(pEntityHeader, sizeof(DXFENTITYHEADER));
	pEntityHeader->Color = 256;					// Color (Default=BYLAYER)
	pEntityHeader->Thickness = 0;				// Thickness (default=0)
	pEntityHeader->LineTypeScale = 1.0;			// Linetype scale (default=1.0)
	pEntityHeader->ExtrusionDirection[0] = 0;	// Extrusion direction. (default = 0, 0, 1)
	pEntityHeader->ExtrusionDirection[1] = 0;
	pEntityHeader->ExtrusionDirection[2] = 1;
}

BOOL CCAD_IO::ReadDimStyleData( PDXF pDxf, PDXFDIMSTYLE pDimStyle )
{

	ZeroMemory(pDimStyle, sizeof(DXFDIMSTYLE));
	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 2:		// DimStyle Name
			_tcscpy(pDimStyle->Name, strValue);
			break;
		case 70:	// Standard flag values
			pDimStyle->StandardFlags = char(_tstoi(strValue));
			break;
		case 176:	// Dimension line & Arrow heads color
			pDimStyle->DIMCLRD = _tstoi(strValue);
			break;
		case 46:	// Dimension line size after Extensionline
			pDimStyle->DIMDLE = _tstof(strValue);
			break;
		case 177:	// Extension line color
			pDimStyle->DIMCLRE = _tstoi(strValue);
			break;
		case 44:	// Extension line size after Dimline
			pDimStyle->DIMEXE = _tstof(strValue);
			break;
		case 42:	// Offset from origin
			pDimStyle->DIMEXO = _tstof(strValue);
			break;
		case 6:		// 1st Arrow head
			_tcscpy(pDimStyle->DIMBLK1, strValue);
			break;
		case 7:		// 2nd Arrow head
			_tcscpy(pDimStyle->DIMBLK2, strValue);
			break;
		case 41:	// Arrow size
			pDimStyle->DIMASZ = _tstof(strValue);
			break;
		case 340:	// Text style handle
			pDimStyle->DIMTXSTYObjhandle = _tstoi(strValue);
			break;
		case 178:	// Text color
			pDimStyle->DIMCLRT = _tstoi(strValue);
			break;
		case 140:	// Text height
			pDimStyle->DIMTXT = _tstof(strValue);
			break;
		case 77:	// Vertical Text Placement
			pDimStyle->DIMTAD = _tstoi(strValue);
			break;
		case 147:	// Offset from dimension line
			pDimStyle->DIMGAP = _tstof(strValue);
			break;
		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	dxfRestorePos(pDxf);
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadLayerData                                                    |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFLAYER pLayer = pointer to Layer structure                |
 |  Output: TRUE if everything is ok                                 |

 |  No 70 Standard flags (bit-coded values):
 |  1 = Layer is frozen; otherwise layer is thawed. 
 |  2 = Layer is frozen by default in new viewports.
 |  4 = Layer is locked.
 |  16 = If set, table entry is externally dependent on an xref.
 |  32 = If this bit and bit 16 are both set, the externally dependent
 |  xref has been successfully resolved.
 |  64 = If set, the table entry was referenced by at least one entity 
 |  in the drawing the last time the drawing was edited. 
 |  (This flag is for the benefit of AutoCAD commands. 
 |  It can be ignored by most programs that read DXF files 
 |  and need not be set by programs that write DXF files.)
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadLayerData( PDXF pDxf, PDXFLAYER pLayer )
{

	ZeroMemory(pLayer, sizeof(DXFLAYER));
	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 2:		// Layer Name
			_tcscpy(pLayer->Name, strValue);
			break;
		case 70:	// Standard flags
			pLayer->StandardFlags = char(_tstoi(strValue));
			break;
		case 62:	// Layer Color
			pLayer->Color = _tstoi(strValue);
			break;
		case 6:		// Linetype
			_tcscpy(pLayer->LineType, strValue);
			break;
 		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	dxfRestorePos(pDxf);
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadLTypeData                                                    |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFLTYPE pLType = pointer to LType structure                |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadLTypeData( PDXF pDxf, PDXFLTYPE pLType )
{
	int		i;

	i = 0;
	ZeroMemory(pLType, sizeof(DXFLTYPE));
	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 2:		// Linetype Name
			_tcscpy(pLType->Name, strValue);
			break;
		case 70:	// Standard flags
			pLType->StandardFlags = char(_tstoi(strValue));
			break;
		case 3:		// Descriptive text for linetype
			_tcscpy(pLType->DescriptiveText, strValue);
			break;
		case 73:	// Number of linetype elements
			pLType->ElementsNumber = _tstoi(strValue);
			break;
		case 40:	// Total pattern length
			pLType->TotalPatternLength = _tstof(strValue);
			break;
		case 49:	// Dash, dot or space length
			pLType->Elements[i] = _tstof(strValue);
			i++;
			break;
		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}
	
	dxfRestorePos(pDxf);
	return TRUE;
}

/*-------------------------------------------------------------------*
 |  ReadStyleData                                                    |
 |  Inputs:                                                          |
 |      PDXF pDxf = pointer to the openning DXF file structure       |
 |      PDXFSTYLE pStyle = pointer to Style structure                |
 |  Output: TRUE if everything is ok                                 |
 *-------------------------------------------------------------------*/
BOOL CCAD_IO::ReadStyleData( PDXF pDxf, PDXFSTYLE pStyle )
{

	ZeroMemory(pStyle, sizeof(DXFSTYLE));
	ReadParamFromDxfFile(pDxf, GCode, strValue);
	while(GCode!=0)
	{
		switch(GCode)
		{
		case 2:		// Style Name
			_tcscpy(pStyle->Name, strValue);
			break;
		case 3:		// Primary Font Filename
			_tcscpy(pStyle->PrimaryFontFilename, strValue);
			break;
		case 70:	// Standard flags
			pStyle->StandardFlags = char(_tstoi(strValue));
			break;
		case 71:	// Text generation flags -> 2=Text is backward  4=Text is upside down
			pStyle->TextGenerationFlags = _tstoi(strValue);
			break;
		case 40:	// Fixed text height
			pStyle->FixedTextHeight = _tstof(strValue);
			break;
		case 41:	// Width Factor
			pStyle->WidthFactor = _tstof(strValue);
			break;
		case 42:	// Height
			pStyle->Height = _tstof(strValue);
			break;
		case 50:	// Oblique angle
			pStyle->ObliqueAngle = _tstof(strValue);
			break;
		}
		dxfStorePos(pDxf);
		ReadParamFromDxfFile(pDxf, GCode, strValue);
	}

	dxfRestorePos(pDxf);
	return TRUE;
}