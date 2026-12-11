#pragma once
// MjbFile.h  -  Agie Charmilles Wire EDM .mjb read/write
// VS2010 C++03, TinyXML2

#include <string>
#include <vector>

typedef std::string          MjbStr;
typedef std::vector<MjbStr>  MjbStrVec;

// ============================================================
// MjbGeometry
// ============================================================
struct MjbGeometry
{
    MjbStr  sObjectId;
    MjbStr  sGeometryName;
    int     nType;
    int     nReverse;
    double  dOffset;
    double  dOffsetMin;
    double  dOffsetMax;
    double  dTaperMax;
    double  dRadiusMinIntern;
    double  dRadiusMinExtern;
    int     nUnit;
    double  dContourLength;
    MjbStr  sISOData;

    MjbGeometry()
        : nType(0), nReverse(0)
        , dOffset(0.0), dOffsetMin(0.0), dOffsetMax(1.0)
        , dTaperMax(0.0), dRadiusMinIntern(0.0), dRadiusMinExtern(0.0)
        , nUnit(0), dContourLength(0.0)
    {}
};

// ============================================================
// MjbShape
// ============================================================
struct MjbShape
{
    MjbStr                      sObjectId;
    MjbStr                      sShapeName;
    int                         nType;
    int                         nForm;
    std::vector<MjbGeometry>    geometries;

    MjbShape() : nType(0), nForm(0) {}
};

// ============================================================
// MjbCut
// ============================================================
struct MjbCut
{
    MjbStr  sObjectId;
    MjbStr  sCutName;
    MjbStr  sShapeId;
    MjbStr  sPointId;
    MjbStr  sEDMSeqName;
    int     nCreatedFlags;
    int     nStrategy;
    double  dHeight;
    int     nUseDecoupe;
    MjbStr  sRa;
    MjbStr  sAccuracy;
    double  dRotation;
    double  dScaleFactor;
    int     nMIRX;
    int     nMIRY;
    int     nTRE;
    int     nTFE;
    int     nBLD;
    int     nOSP;
    int     nMLT;
    MjbStr  sMaterial;
    MjbStr  sWire;
    double  dJeu;
    int     nNbCuts;

    MjbCut()
        : nCreatedFlags(6), nStrategy(0), dHeight(0.035)
        , nUseDecoupe(1), dRotation(0.0), dScaleFactor(1.0)
        , nMIRX(0), nMIRY(0), nTRE(1), nTFE(1)
        , nBLD(0), nOSP(1), nMLT(0), dJeu(0.0), nNbCuts(3)
    {}
};

// ============================================================
// MjbPoint
// ============================================================
struct MjbPoint
{
    MjbStr  sObjectId;
    int     nType;
    int     nNumber;
    MjbStr  sName;
    MjbStr  sRefPointName;
    int     nCoordSysType;
    MjbStr  sRefPointNum;
    double  dPointX;
    double  dPointY;
    MjbStr  sPointU;
    MjbStr  sPointV;
    MjbStr  sPointZ;
    int     nPointZStatus;
    MjbStr  sPointA;
    MjbStr  sPointB;
    double  dRotation;

    MjbPoint()
        : nType(1), nNumber(0), nCoordSysType(1)
        , dPointX(0.0), dPointY(0.0)
        , nPointZStatus(0), dRotation(0.0)
    {}
};

// ============================================================
// MjbProgram
// ============================================================
struct MjbProgram
{
    MjbStr  sObjectId;
    MjbStr  sName;
    MjbStr  sSyntaxe;
    MjbStr  sOperations;
};

// ============================================================
// MjbHeader
// ============================================================
struct MjbHeader
{
    MjbStr  sObjectId;
    MjbStr  sJobName;
    int     nJobType;
    MjbStr  sVersionNb;
    MjbStr  sDescription;
    int     nJobStrategyFlags;
    int     nOPAuto;
    MjbStr  sOPLanguage;
    int     nModePiece;
    MjbStr  sIsoInitialBloc;
    int     nGenStrategy;
    int     nPCH;
    int     nPalet;
    int     nChuck;
    int     nOSP;
    int     nRoughingBLD;
    int     nFinishingBLD;
    int     nWCTOption;
    int     nGOP;
    int     nClusterPass;
    MjbStr  sProgNames;
    int     nConfirmChanges;
    int     nKeepPoints;
    int     nKeepPointsSince;
    MjbStr  sPointNames;
    int     nTempWait;
    int     nDeioWait;
    int     nComments;

    MjbHeader()
        : nJobType(1), nJobStrategyFlags(0), nOPAuto(1)
        , nModePiece(0), nGenStrategy(1), nPCH(0)
        , nPalet(1), nChuck(1), nOSP(1)
        , nRoughingBLD(0), nFinishingBLD(0), nWCTOption(0)
        , nGOP(1), nClusterPass(-1), nConfirmChanges(0)
        , nKeepPoints(0), nKeepPointsSince(1)
        , nTempWait(0), nDeioWait(0), nComments(1)
    {
        sVersionNb  = "2.2";
        sOPLanguage = "CMD";
        sProgNames  = "PROG_";
        sObjectId   = "10000000";
    }
};

// ============================================================
// CMjbFile
// ============================================================
class CMjbFile
{
public:
    CMjbFile();
    ~CMjbFile();

    bool    Read(const char* pszPath);
    bool    Write(const char* pszPath);

    const char* GetLastError() const { return m_sLastError.c_str(); }

    MjbHeader&                  Header()    { return m_header; }
    std::vector<MjbShape>&      Shapes()    { return m_shapes; }
    std::vector<MjbCut>&        Cuts()      { return m_cuts; }
    std::vector<MjbPoint>&      Points()    { return m_points; }
    std::vector<MjbProgram>&    Programs()  { return m_programs; }

    MjbShape*   FindShape(const char* pszObjectId);
    MjbPoint*   FindPoint(const char* pszObjectId);
    MjbShape*   FindShapeByName(const char* pszName);

private:
    MjbHeader               m_header;
    std::vector<MjbShape>   m_shapes;
    std::vector<MjbCut>     m_cuts;
    std::vector<MjbPoint>   m_points;
    std::vector<MjbProgram> m_programs;
    MjbStr                  m_sLastError;

    void    ParseHeader(void* pElem);
    void    ParseShapes(void* pElem);
    void    ParseShape(void* pElem);
    void    ParseGeometry(void* pElem, MjbShape& shape);
    void    ParseCuts(void* pElem);
    void    ParseCut(void* pElem);
    void    ParsePointsList(void* pElem);
    void    ParsePoint(void* pElem);
    void    ParsePrograms(void* pElem);
    void    ParseProgram(void* pElem);

    void    WriteHeader(void* pDoc, void* pRoot);
    void    WriteShapes(void* pDoc, void* pRoot);
    void    WriteCuts(void* pDoc, void* pRoot);
    void    WritePointsList(void* pDoc, void* pRoot);
    void    WritePrograms(void* pDoc, void* pRoot);

    static MjbStr   GetChildText(void* pElem, const char* pszChild,
                                 const char* pszDefault = "");
    static int      GetChildInt(void* pElem, const char* pszChild,
                                int nDefault = 0);
    static double   GetChildDouble(void* pElem, const char* pszChild,
                                   double dDefault = 0.0);
    static void     SetText(void* pDoc, void* pParent,
                            const char* pszTag, const char* pszVal);
    static void     SetTextInt(void* pDoc, void* pParent,
                               const char* pszTag, int nVal);
    static void     SetTextDouble(void* pDoc, void* pParent,
                                  const char* pszTag, double dVal,
                                  int nPrecision = 6);
};
