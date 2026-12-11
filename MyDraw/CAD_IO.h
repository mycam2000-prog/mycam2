#pragma once

#include "drawlinkarray.h"
#include "polyline.h"

class DRAW_EXPORT CCAD_IO
{
public:
	CCAD_IO(void);
	virtual ~CCAD_IO(void);

protected:
	PDXF	m_pDxf;
	long	m_CurrentEntityNum;
	long	m_TotalEntitiesNum;
	int		m_ProgPercent;
	int		m_NewProgPercent;
	HWND	m_hProgWnd;
	bool m_bUTF_8,m_bNotFindBlock;
	int m_ver;
	int m_dxfHandle;
	int m_dxfCurrentTableHandle;
	double m_lx,m_ly,m_rx,m_ry;
	public:
	BOOL LoadDXF(LPCTSTR stFilename,CDrawLinkArray * pDrawArr);
	BOOL SaveDXF(LPCTSTR stFilename,CDrawLinkArray * pDrawArr);
	BOOL SaveDXFAC1014(LPCTSTR stFilename,CDrawLinkArray * pDrawArr);
	BOOL SaveDXFList(LPCTSTR stFilename,CPtrList * pDrawList,CDrawLinkArray * pDrawArr,CDPoint ptBase);
	BOOL SaveDXFList_CL(LPCTSTR stFilename,CPtrList * pDrawList,CDrawLinkArray * pDrawArr,CDPoint ptBase,BOOL bptOnly = TRUE);

//write
	BOOL dxfBlockBegin(	HDXF hDxf, LPCTSTR BlockName, LPCTSTR LayerName, double bx, double by, char flags );
	BOOL dxfBlockEnd( HDXF hDxf );
	BOOL dxfAddLayer( HDXF hDxf, TCHAR* Name, int Color, TCHAR* Linetype );
	BOOL dxfAddAppid( HDXF hDxf, TCHAR* Name, int Color, TCHAR* Linetype );
	BOOL dxfAddTextStyle( HDXF hDxf, PDXFSTYLE pTextStyle );
	HDXF dxfCreateFile( LPCTSTR FileName);
	BOOL dxfWriteParamDouble( HDXF hDxf, int GroupCode, double value );
	BOOL dxfWriteParamInteger( HDXF hDxf, int GroupCode, int value );
	BOOL dxfWriteParamString( HDXF hDxf, int GroupCode, LPCTSTR value );
	BOOL dxfWriteUniCode( HDXF hDxf);
	BOOL dxfSectionBegin( HDXF hDxf, DWORD dwSection );
	BOOL dxfSectionEnd( HDXF hDxf );
	BOOL dxfTableTypeBegin( HDXF hDxf, DWORD dwTableType );
	BOOL dxfTableTypeEnd( HDXF hDxf );
	BOOL dxfAddLinetype( HDXF hDxf, PDXFLTYPE pLineType );
	BOOL dxfAddZoomSize( HDXF hDxf, CDPoint lb,CDPoint ru);
	BOOL dxfAddViewCenter( HDXF hDxf, double cx,double cy);


	PDXF InitilizePDXF(HDXF hDxf);
	BOOL UnInitilizePDXF(HDXF hDxf);
	HDXF dxfOpenFile( LPCTSTR FileName );
	BOOL dxfStorePos( PDXF pDxf );
	BOOL dxfRestorePos( PDXF pDxf );
	BOOL dxfDecision( HDXF hDxf );
	DWORD dxfFindNextSection( HDXF hDxf );
	BOOL dxfReadParam( HDXF hDxf, int& GroupCode, LPTSTR valuestr );
	BOOL dxfFindParam( HDXF hDxf, int GroupCode, LPCTSTR  valuestr );
	DWORD dxf_FindNextTableType( HDXF hDxf );
	BOOL dxfCloseFile( HDXF hDxf );
	void NotifyLoadProgress( PDXF pDxf );
	void dxfReadEntitiesDataFromFile( CDrawLinkArray * pDrawing, PDXF pDxf, OBJHANDLE BlockObjhandle );
	OBJHANDLE drwAddEntity_Direct( CDrawLinkArray* pDrawing, OBJHANDLE BlockObjhandle, PENTITYHEADER pEntityHeader, LPVOID pEntityData );
	BOOL AddEntity( CDrawLinkArray* pDrawing, PENTITIES pEntities, PENTITYHEADER pEntityHeader, LPVOID pEntityData );
	OBJHANDLE drwFindBlock_Direct( CDrawLinkArray * pDrawing, DWORD dwFindType, PBLOCKHEADER pBlockHeader );
	DWORD dxfReadTableTypeName( HDXF hDxf );
	DWORD dxfReadTableType( HDXF hDxf, LPVOID pTableType );
	BOOL dxfReadHeader(HDXF hDxf);


	BOOL ReadLine( PDXF pDxf, LPTSTR valuestr);
	void ReadLineUniCode( PDXF pDxf,  LPTSTR valuestr);

	BOOL ReadStyleData( PDXF pDxf, PDXFSTYLE pStyle );
	BOOL ReadLTypeData( PDXF pDxf, PDXFLTYPE pLType );
	BOOL ReadLayerData( PDXF pDxf, PDXFLAYER pLayer );
	BOOL ReadLeaderData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTLEADER pLeader );
	BOOL ReadDimStyleData( PDXF pDxf, PDXFDIMSTYLE pDimStyle );
	BOOL dxfReadEntityData_Direct( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, LPVOID pEntityData );
	BOOL ReadParamFromDxfFile( PDXF pDxf, int& GroupCode, LPTSTR valuestr );
	BOOL ReadLineData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTLINE pLine );
	BOOL ReadPointData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTPOINT pPoint );
	BOOL ReadCircleData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTCIRCLE pCircle );
	BOOL ReadEllipseData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTELLIPSE pEllipse );
	BOOL ReadTextData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTTEXT pText );
	BOOL ReadArcData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTARC pArc );
	BOOL ReadSolidData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTSOLID pSolid );
	BOOL ReadInsertData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTINSERT pInsert );
	BOOL ReadPolyLineData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTPOLYLINE pPolyLine );
	BOOL ReadDimensionData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTDIMENSION pDimension );
	BOOL ReadMTextData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTMTEXT pText );
	BOOL ReadSplineData(PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTSPLINE pSpline );
	BOOL ReadLWPolyLineData( PDXF pDxf, PDXFENTITYHEADER pEntityHeader, PDXFENTLWPOLYLINE pPolyLine );
	void SetEntityHeaderDefaultValues( PDXFENTITYHEADER pEntityHeader );

	DWORD dxfFindNextTableType( HDXF hDxf );
	OBJHANDLE drwAddTableType( CDrawLinkArray* pDrawing, DWORD dwTableType, LPVOID pTableType );
	OBJHANDLE drwFindTableType( CDrawLinkArray* pDrawing, DWORD dwTableType, DWORD dwFindType, LPVOID pTableType );
	DWORD dxfGetCurrentTableType( HDXF hDxf );
	DWORD dxfGetCurrentSection( HDXF hDxf );
	DWORD ReadTableTypeName( PDXF pDxf );
	BOOL FindParamFromDxfFile( PDXF pDxf, int GroupCode, LPCTSTR valuestr );
	BOOL dxfFindBlockHeader( HDXF hDxf, PDXFBLOCKHEADER pBlockHeader );
	void ReadBlockHeader( PDXF pDxf, PDXFBLOCKHEADER pBlockHeader );

};

