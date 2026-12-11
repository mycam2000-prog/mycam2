// MjbFile.cpp  -  Agie Charmilles Wire EDM .mjb read/write
// VS2010 C++03, TinyXML2
//
// FIX: use tinyxml2:: prefix explicitly to avoid conflict with msxml.h XMLDocument

#include "stdafx.h"
#include "MjbFile.h"
#include "tinyxml2.h"

#include <cstdio>
#include <cstdlib>

// Use tinyxml2:: prefix everywhere to avoid msxml.h conflict
// Do NOT write:  using namespace tinyxml2;

#define TX2_ELEM(p)  reinterpret_cast<tinyxml2::XMLElement*>(p)
#define TX2_DOC(p)   reinterpret_cast<tinyxml2::XMLDocument*>(p)

// ============================================================
CMjbFile::CMjbFile()  {}
CMjbFile::~CMjbFile() {}

// ============================================================
// Read
// ============================================================
bool CMjbFile::Read(const char* pszPath)
{
    m_shapes.clear();
    m_cuts.clear();
    m_points.clear();
    m_programs.clear();
    m_sLastError.clear();

    tinyxml2::XMLDocument doc;
    tinyxml2::XMLError err = doc.LoadFile(pszPath);
    if (err != tinyxml2::XML_SUCCESS)
    {
        m_sLastError = doc.ErrorStr() ? doc.ErrorStr() : "XML load failed";
        return false;
    }

    tinyxml2::XMLElement* pRoot = doc.FirstChildElement("JobFil");
    if (!pRoot)
    {
        m_sLastError = "Root element <JobFil> not found";
        return false;
    }

    tinyxml2::XMLElement* pHeader = pRoot->FirstChildElement("Header");
    if (pHeader) ParseHeader(pHeader);

    tinyxml2::XMLElement* pShapes = pRoot->FirstChildElement("Shapes");
    if (pShapes) ParseShapes(pShapes);

    tinyxml2::XMLElement* pCuts = pRoot->FirstChildElement("Cuts");
    if (pCuts) ParseCuts(pCuts);

    tinyxml2::XMLElement* pPL = pRoot->FirstChildElement("PointsList");
    if (pPL) ParsePointsList(pPL);

    tinyxml2::XMLElement* pProgs = pRoot->FirstChildElement("Programs");
    if (pProgs) ParsePrograms(pProgs);

    return true;
}

// ============================================================
// Write
// ============================================================
bool CMjbFile::Write(const char* pszPath)
{
    m_sLastError.clear();

    tinyxml2::XMLDocument doc;
    doc.InsertFirstChild(
        doc.NewDeclaration("xml version=\"1.0\" encoding=\"utf-8\" standalone=\"yes\" "));

    tinyxml2::XMLElement* pRoot = doc.NewElement("JobFil");
    doc.InsertEndChild(pRoot);

    WriteHeader(&doc, pRoot);
    WriteShapes(&doc, pRoot);

    tinyxml2::XMLElement* pUS = doc.NewElement("UserSequences");
    pRoot->InsertEndChild(pUS);

    WriteCuts(&doc, pRoot);

    tinyxml2::XMLElement* pPts = doc.NewElement("Points");
    pRoot->InsertEndChild(pPts);

    tinyxml2::XMLElement* pVL = doc.NewElement("VariablesList");
    pRoot->InsertEndChild(pVL);

    WritePointsList(&doc, pRoot);
    WritePrograms(&doc, pRoot);

    tinyxml2::XMLError err = doc.SaveFile(pszPath);
    if (err != tinyxml2::XML_SUCCESS)
    {
        m_sLastError = doc.ErrorStr() ? doc.ErrorStr() : "XML save failed";
        return false;
    }
    return true;
}

// ============================================================
// Find helpers
// ============================================================
MjbShape* CMjbFile::FindShape(const char* pszObjectId)
{
    for (size_t i = 0; i < m_shapes.size(); ++i)
        if (m_shapes[i].sObjectId == pszObjectId)
            return &m_shapes[i];
    return NULL;
}

MjbShape* CMjbFile::FindShapeByName(const char* pszName)
{
    for (size_t i = 0; i < m_shapes.size(); ++i)
        if (m_shapes[i].sShapeName == pszName)
            return &m_shapes[i];
    return NULL;
}

MjbPoint* CMjbFile::FindPoint(const char* pszObjectId)
{
    for (size_t i = 0; i < m_points.size(); ++i)
        if (m_points[i].sObjectId == pszObjectId)
            return &m_points[i];
    return NULL;
}

// ============================================================
// Parse implementations
// ============================================================
void CMjbFile::ParseHeader(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    m_header.sObjectId          = GetChildText(e, "ObjectId",          "10000000");
    m_header.sJobName           = GetChildText(e, "JobName");
    m_header.nJobType           = GetChildInt (e, "JobType",           1);
    m_header.sVersionNb         = GetChildText(e, "VersionNb",         "2.2");
    m_header.sDescription       = GetChildText(e, "Description");
    m_header.nJobStrategyFlags  = GetChildInt (e, "JobStrategyFlags",  0);
    m_header.nOPAuto            = GetChildInt (e, "OPAuto",            1);
    m_header.sOPLanguage        = GetChildText(e, "OPLanguage",        "CMD");
    m_header.nModePiece         = GetChildInt (e, "ModePiece",         0);
    m_header.sIsoInitialBloc    = GetChildText(e, "IsoInitialBloc");
    m_header.nGenStrategy       = GetChildInt (e, "GenStrategy",       1);
    m_header.nPCH               = GetChildInt (e, "PCH",               0);
    m_header.nPalet             = GetChildInt (e, "Palet",             1);
    m_header.nChuck             = GetChildInt (e, "Chuck",             1);
    m_header.nOSP               = GetChildInt (e, "OSP",               1);
    m_header.nRoughingBLD       = GetChildInt (e, "RoughingBLD",       0);
    m_header.nFinishingBLD      = GetChildInt (e, "FinishingBLD",      0);
    m_header.nWCTOption         = GetChildInt (e, "WCTOption",         0);
    m_header.nGOP               = GetChildInt (e, "GOP",               1);
    m_header.nClusterPass       = GetChildInt (e, "ClusterPass",       -1);
    m_header.sProgNames         = GetChildText(e, "ProgNames",         "PROG_");
    m_header.nConfirmChanges    = GetChildInt (e, "ConfirmChanges",    0);
    m_header.nKeepPoints        = GetChildInt (e, "KeepPoints",        0);
    m_header.nKeepPointsSince   = GetChildInt (e, "KeepPointsSince",   1);
    m_header.sPointNames        = GetChildText(e, "PointNames");
    m_header.nTempWait          = GetChildInt (e, "TempWait",          0);
    m_header.nDeioWait          = GetChildInt (e, "DeioWait",          0);
    m_header.nComments          = GetChildInt (e, "Comments",          1);
}

void CMjbFile::ParseShapes(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    for (tinyxml2::XMLElement* pS = e->FirstChildElement("Shape");
         pS; pS = pS->NextSiblingElement("Shape"))
        ParseShape(pS);
}

void CMjbFile::ParseShape(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    MjbShape shape;
    shape.sObjectId  = GetChildText(e, "ObjectId");
    shape.sShapeName = GetChildText(e, "ShapeName");
    shape.nType      = GetChildInt (e, "Type", 0);
    shape.nForm      = GetChildInt (e, "Form", 0);

    tinyxml2::XMLElement* pGeos = e->FirstChildElement("Geometries");
    if (pGeos)
    {
        for (tinyxml2::XMLElement* pG = pGeos->FirstChildElement("Geometry");
             pG; pG = pG->NextSiblingElement("Geometry"))
            ParseGeometry(pG, shape);
    }
    m_shapes.push_back(shape);
}

void CMjbFile::ParseGeometry(void* pElem, MjbShape& shape)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    MjbGeometry geo;
    geo.sObjectId        = GetChildText  (e, "ObjectId");
    geo.sGeometryName    = GetChildText  (e, "GeometryName");
    geo.nType            = GetChildInt   (e, "Type",             0);
    geo.nReverse         = GetChildInt   (e, "Reverse",          0);
    geo.dOffset          = GetChildDouble(e, "Offset",           0.0);
    geo.dOffsetMin       = GetChildDouble(e, "OffsetMin",        0.0);
    geo.dOffsetMax       = GetChildDouble(e, "OffsetMax",        1.0);
    geo.dTaperMax        = GetChildDouble(e, "TaperMax",         0.0);
    geo.dRadiusMinIntern = GetChildDouble(e, "RadiusMinIntern",  0.0);
    geo.dRadiusMinExtern = GetChildDouble(e, "RadiusMinExtern",  0.0);
    geo.nUnit            = GetChildInt   (e, "Unit",             0);
    geo.dContourLength   = GetChildDouble(e, "ContourLength",    0.0);

    tinyxml2::XMLElement* pISO = e->FirstChildElement("ISOData");
    if (pISO && pISO->GetText())
        geo.sISOData = pISO->GetText();

    shape.geometries.push_back(geo);
}

void CMjbFile::ParseCuts(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    for (tinyxml2::XMLElement* pC = e->FirstChildElement("Cut");
         pC; pC = pC->NextSiblingElement("Cut"))
        ParseCut(pC);
}

void CMjbFile::ParseCut(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    MjbCut cut;
    cut.sObjectId     = GetChildText  (e, "ObjectId");
    cut.sCutName      = GetChildText  (e, "CutName");
    cut.sShapeId      = GetChildText  (e, "ShapeId");
    cut.sPointId      = GetChildText  (e, "PointId");
    cut.sEDMSeqName   = GetChildText  (e, "EDMSeqName");
    cut.nCreatedFlags = GetChildInt   (e, "CreatedFlags",  6);
    cut.nStrategy     = GetChildInt   (e, "Strategy",      0);
    cut.dHeight       = GetChildDouble(e, "Height",        0.035);
    cut.nUseDecoupe   = GetChildInt   (e, "UseDecoupe",    1);
    cut.sRa           = GetChildText  (e, "Ra",            "undefined");
    cut.sAccuracy     = GetChildText  (e, "Accuracy",      "undefined");
    cut.dRotation     = GetChildDouble(e, "Rotation",      0.0);
    cut.dScaleFactor  = GetChildDouble(e, "ScaleFactor",   1.0);
    cut.nMIRX         = GetChildInt   (e, "MIRX",          0);
    cut.nMIRY         = GetChildInt   (e, "MIRY",          0);
    cut.nTRE          = GetChildInt   (e, "TRE",           1);
    cut.nTFE          = GetChildInt   (e, "TFE",           1);
    cut.nBLD          = GetChildInt   (e, "BLD",           0);
    cut.nOSP          = GetChildInt   (e, "OSP",           1);
    cut.nMLT          = GetChildInt   (e, "MLT",           0);
    cut.sMaterial     = GetChildText  (e, "Material",      "A");
    cut.sWire         = GetChildText  (e, "Wire",          "LS25");
    cut.dJeu          = GetChildDouble(e, "Jeu",           0.0);
    cut.nNbCuts       = GetChildInt   (e, "NbCuts",        3);
    m_cuts.push_back(cut);
}

void CMjbFile::ParsePointsList(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    for (tinyxml2::XMLElement* pP = e->FirstChildElement("Point");
         pP; pP = pP->NextSiblingElement("Point"))
        ParsePoint(pP);
}

void CMjbFile::ParsePoint(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    MjbPoint pt;
    pt.sObjectId     = GetChildText  (e, "ObjectId");
    pt.nType         = GetChildInt   (e, "Type",          1);
    pt.nNumber       = GetChildInt   (e, "Number",        0);
    pt.sName         = GetChildText  (e, "Name");
    pt.sRefPointName = GetChildText  (e, "RefPointName");
    pt.nCoordSysType = GetChildInt   (e, "CoordSysType",  1);
    pt.sRefPointNum  = GetChildText  (e, "RefPointNum",   "undefined");
    pt.dPointX       = GetChildDouble(e, "PointX",        0.0);
    pt.dPointY       = GetChildDouble(e, "PointY",        0.0);
    pt.sPointU       = GetChildText  (e, "PointU",        "undefined");
    pt.sPointV       = GetChildText  (e, "PointV",        "undefined");
    pt.sPointZ       = GetChildText  (e, "PointZ",        "undefined");
    pt.nPointZStatus = GetChildInt   (e, "PointZStatus",  0);
    pt.sPointA       = GetChildText  (e, "PointA",        "undefined");
    pt.sPointB       = GetChildText  (e, "PointB",        "undefined");
    pt.dRotation     = GetChildDouble(e, "Rotation",      0.0);
    m_points.push_back(pt);
}

void CMjbFile::ParsePrograms(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    for (tinyxml2::XMLElement* pP = e->FirstChildElement("Program");
         pP; pP = pP->NextSiblingElement("Program"))
        ParseProgram(pP);
}

void CMjbFile::ParseProgram(void* pElem)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    MjbProgram prog;
    prog.sObjectId = GetChildText(e, "ObjectId");
    prog.sName     = GetChildText(e, "Name");
    prog.sSyntaxe  = GetChildText(e, "Syntaxe", "CMD");

    tinyxml2::XMLElement* pOps = e->FirstChildElement("Operations");
    if (pOps && pOps->GetText())
        prog.sOperations = pOps->GetText();

    m_programs.push_back(prog);
}

// ============================================================
// Write implementations
// ============================================================
void CMjbFile::WriteHeader(void* pDoc, void* pRoot)
{
    tinyxml2::XMLDocument* doc  = TX2_DOC(pDoc);
    tinyxml2::XMLElement*  root = TX2_ELEM(pRoot);

    tinyxml2::XMLElement* e = doc->NewElement("Header");
    root->InsertEndChild(e);

    SetText      (doc, e, "ObjectId",         m_header.sObjectId.c_str());
    SetText      (doc, e, "JobName",          m_header.sJobName.c_str());
    SetTextInt   (doc, e, "JobType",          m_header.nJobType);
    SetText      (doc, e, "VersionNb",        m_header.sVersionNb.c_str());
    SetText      (doc, e, "Description",      m_header.sDescription.c_str());
    SetTextInt   (doc, e, "JobStrategyFlags", m_header.nJobStrategyFlags);
    SetTextInt   (doc, e, "OPAuto",           m_header.nOPAuto);
    SetText      (doc, e, "OPLanguage",       m_header.sOPLanguage.c_str());
    SetTextInt   (doc, e, "ModePiece",        m_header.nModePiece);
    SetText      (doc, e, "IsoInitialBloc",   m_header.sIsoInitialBloc.c_str());
    SetTextInt   (doc, e, "GenStrategy",      m_header.nGenStrategy);
    SetTextInt   (doc, e, "PCH",              m_header.nPCH);
    SetTextInt   (doc, e, "Palet",            m_header.nPalet);
    SetTextInt   (doc, e, "Chuck",            m_header.nChuck);
    SetTextInt   (doc, e, "OSP",              m_header.nOSP);
    SetTextInt   (doc, e, "RoughingBLD",      m_header.nRoughingBLD);
    SetTextInt   (doc, e, "FinishingBLD",     m_header.nFinishingBLD);
    SetTextInt   (doc, e, "WCTOption",        m_header.nWCTOption);
    SetTextInt   (doc, e, "GOP",              m_header.nGOP);
    SetTextInt   (doc, e, "ClusterPass",      m_header.nClusterPass);
    SetText      (doc, e, "ProgNames",        m_header.sProgNames.c_str());
    SetTextInt   (doc, e, "ConfirmChanges",   m_header.nConfirmChanges);
    SetTextInt   (doc, e, "KeepPoints",       m_header.nKeepPoints);
    SetTextInt   (doc, e, "KeepPointsSince",  m_header.nKeepPointsSince);
    SetText      (doc, e, "PointNames",       m_header.sPointNames.c_str());
    SetTextInt   (doc, e, "TempWait",         m_header.nTempWait);
    SetTextInt   (doc, e, "DeioWait",         m_header.nDeioWait);
    SetTextInt   (doc, e, "Comments",         m_header.nComments);
}

void CMjbFile::WriteShapes(void* pDoc, void* pRoot)
{
    tinyxml2::XMLDocument* doc  = TX2_DOC(pDoc);
    tinyxml2::XMLElement*  root = TX2_ELEM(pRoot);

    tinyxml2::XMLElement* pShapes = doc->NewElement("Shapes");
    root->InsertEndChild(pShapes);

    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        const MjbShape& shape = m_shapes[i];
        tinyxml2::XMLElement* pS = doc->NewElement("Shape");
        pShapes->InsertEndChild(pS);

        SetText   (doc, pS, "ObjectId",  shape.sObjectId.c_str());
        SetText   (doc, pS, "ShapeName", shape.sShapeName.c_str());
        SetTextInt(doc, pS, "Type",      shape.nType);
        SetTextInt(doc, pS, "Form",      shape.nForm);

        tinyxml2::XMLElement* pGeos = doc->NewElement("Geometries");
        pS->InsertEndChild(pGeos);

        for (size_t j = 0; j < shape.geometries.size(); ++j)
        {
            const MjbGeometry& geo = shape.geometries[j];
            tinyxml2::XMLElement* pG = doc->NewElement("Geometry");
            pGeos->InsertEndChild(pG);

            SetText      (doc, pG, "ObjectId",        geo.sObjectId.c_str());
            SetText      (doc, pG, "GeometryName",    geo.sGeometryName.c_str());
            SetTextInt   (doc, pG, "Type",            geo.nType);
            SetTextInt   (doc, pG, "Reverse",         geo.nReverse);
            SetTextDouble(doc, pG, "Offset",          geo.dOffset,          0);
            SetTextDouble(doc, pG, "OffsetMin",       geo.dOffsetMin,       0);
            SetTextDouble(doc, pG, "OffsetMax",       geo.dOffsetMax,       0);
            SetTextDouble(doc, pG, "TaperMax",        geo.dTaperMax,        0);
            SetTextDouble(doc, pG, "RadiusMinIntern", geo.dRadiusMinIntern, 0);
            SetTextDouble(doc, pG, "RadiusMinExtern", geo.dRadiusMinExtern, 0);
            SetTextInt   (doc, pG, "Unit",            geo.nUnit);
            SetTextDouble(doc, pG, "ContourLength",   geo.dContourLength,   0);

            tinyxml2::XMLElement* pISO = doc->NewElement("ISOData");
            pG->InsertEndChild(pISO);
            pISO->InsertEndChild(doc->NewText(geo.sISOData.c_str()));
        }
    }
}

void CMjbFile::WriteCuts(void* pDoc, void* pRoot)
{
    tinyxml2::XMLDocument* doc  = TX2_DOC(pDoc);
    tinyxml2::XMLElement*  root = TX2_ELEM(pRoot);

    tinyxml2::XMLElement* pCuts = doc->NewElement("Cuts");
    root->InsertEndChild(pCuts);

    for (size_t i = 0; i < m_cuts.size(); ++i)
    {
        const MjbCut& cut = m_cuts[i];
        tinyxml2::XMLElement* pC = doc->NewElement("Cut");
        pCuts->InsertEndChild(pC);

        SetText      (doc, pC, "ObjectId",     cut.sObjectId.c_str());
        SetText      (doc, pC, "CutName",      cut.sCutName.c_str());
        SetText      (doc, pC, "ShapeId",      cut.sShapeId.c_str());
        SetText      (doc, pC, "PointId",      cut.sPointId.c_str());
        SetText      (doc, pC, "EDMSeqName",   cut.sEDMSeqName.c_str());
        SetTextInt   (doc, pC, "CreatedFlags", cut.nCreatedFlags);
        SetTextInt   (doc, pC, "Strategy",     cut.nStrategy);
        SetTextDouble(doc, pC, "Height",       cut.dHeight, 3);
        SetTextInt   (doc, pC, "UseDecoupe",   cut.nUseDecoupe);
        SetText      (doc, pC, "Ra",           cut.sRa.c_str());
        SetText      (doc, pC, "Accuracy",     cut.sAccuracy.c_str());
        SetTextDouble(doc, pC, "Rotation",     cut.dRotation, 0);
        SetTextDouble(doc, pC, "ScaleFactor",  cut.dScaleFactor, 0);
        SetTextInt   (doc, pC, "MIRX",         cut.nMIRX);
        SetTextInt   (doc, pC, "MIRY",         cut.nMIRY);
        SetTextInt   (doc, pC, "TRE",          cut.nTRE);
        SetTextInt   (doc, pC, "TFE",          cut.nTFE);
        SetTextInt   (doc, pC, "BLD",          cut.nBLD);
        SetTextInt   (doc, pC, "OSP",          cut.nOSP);
        SetTextInt   (doc, pC, "MLT",          cut.nMLT);
        SetText      (doc, pC, "Material",     cut.sMaterial.c_str());
        SetText      (doc, pC, "Wire",         cut.sWire.c_str());
        SetTextDouble(doc, pC, "Jeu",          cut.dJeu, 0);
        SetTextInt   (doc, pC, "NbCuts",       cut.nNbCuts);
    }
}

void CMjbFile::WritePointsList(void* pDoc, void* pRoot)
{
    tinyxml2::XMLDocument* doc  = TX2_DOC(pDoc);
    tinyxml2::XMLElement*  root = TX2_ELEM(pRoot);

    tinyxml2::XMLElement* pPL = doc->NewElement("PointsList");
    root->InsertEndChild(pPL);

    for (size_t i = 0; i < m_points.size(); ++i)
    {
        const MjbPoint& pt = m_points[i];
        tinyxml2::XMLElement* pP = doc->NewElement("Point");
        pPL->InsertEndChild(pP);

        SetText      (doc, pP, "ObjectId",     pt.sObjectId.c_str());
        SetTextInt   (doc, pP, "Type",         pt.nType);
        SetTextInt   (doc, pP, "Number",       pt.nNumber);
        SetText      (doc, pP, "Name",         pt.sName.c_str());
        SetText      (doc, pP, "RefPointName", pt.sRefPointName.c_str());
        SetTextInt   (doc, pP, "CoordSysType", pt.nCoordSysType);
        SetText      (doc, pP, "RefPointNum",  pt.sRefPointNum.c_str());
        SetTextDouble(doc, pP, "PointX",       pt.dPointX, 6);
        SetTextDouble(doc, pP, "PointY",       pt.dPointY, 6);
        SetText      (doc, pP, "PointU",       pt.sPointU.c_str());
        SetText      (doc, pP, "PointV",       pt.sPointV.c_str());
        SetText      (doc, pP, "PointZ",       pt.sPointZ.c_str());
        SetTextInt   (doc, pP, "PointZStatus", pt.nPointZStatus);
        SetText      (doc, pP, "PointA",       pt.sPointA.c_str());
        SetText      (doc, pP, "PointB",       pt.sPointB.c_str());
        SetTextDouble(doc, pP, "Rotation",     pt.dRotation, 0);
    }
}

void CMjbFile::WritePrograms(void* pDoc, void* pRoot)
{
    tinyxml2::XMLDocument* doc  = TX2_DOC(pDoc);
    tinyxml2::XMLElement*  root = TX2_ELEM(pRoot);

    tinyxml2::XMLElement* pProgs = doc->NewElement("Programs");
    root->InsertEndChild(pProgs);

    for (size_t i = 0; i < m_programs.size(); ++i)
    {
        const MjbProgram& prog = m_programs[i];
        tinyxml2::XMLElement* pP = doc->NewElement("Program");
        pProgs->InsertEndChild(pP);

        SetText(doc, pP, "ObjectId", prog.sObjectId.c_str());
        SetText(doc, pP, "Name",     prog.sName.c_str());
        SetText(doc, pP, "Syntaxe",  prog.sSyntaxe.c_str());

        tinyxml2::XMLElement* pOps = doc->NewElement("Operations");
        pP->InsertEndChild(pOps);
        pOps->InsertEndChild(doc->NewText(prog.sOperations.c_str()));
    }
}

// ============================================================
// XML utilities
// ============================================================
MjbStr CMjbFile::GetChildText(void* pElem, const char* pszChild, const char* pszDefault)
{
    tinyxml2::XMLElement* e = TX2_ELEM(pElem);
    tinyxml2::XMLElement* c = e->FirstChildElement(pszChild);
    if (!c) return pszDefault ? pszDefault : "";
    const char* txt = c->GetText();
    return txt ? txt : (pszDefault ? pszDefault : "");
}

int CMjbFile::GetChildInt(void* pElem, const char* pszChild, int nDefault)
{
    MjbStr s = GetChildText(pElem, pszChild, "");
    if (s.empty()) return nDefault;
    return atoi(s.c_str());
}

double CMjbFile::GetChildDouble(void* pElem, const char* pszChild, double dDefault)
{
    MjbStr s = GetChildText(pElem, pszChild, "");
    if (s.empty()) return dDefault;
    return atof(s.c_str());
}

void CMjbFile::SetText(void* pDoc, void* pParent, const char* pszTag, const char* pszVal)
{
    tinyxml2::XMLDocument* doc    = TX2_DOC(pDoc);
    tinyxml2::XMLElement*  parent = TX2_ELEM(pParent);
    tinyxml2::XMLElement*  e      = doc->NewElement(pszTag);
    if (pszVal && pszVal[0] != '\0')
        e->InsertEndChild(doc->NewText(pszVal));
    parent->InsertEndChild(e);
}

void CMjbFile::SetTextInt(void* pDoc, void* pParent, const char* pszTag, int nVal)
{
    char buf[32];
    sprintf(buf, "%d", nVal);
    SetText(pDoc, pParent, pszTag, buf);
}

void CMjbFile::SetTextDouble(void* pDoc, void* pParent,
                              const char* pszTag, double dVal, int nPrecision)
{
    char fmt[16];
    char buf[64];
    if (nPrecision <= 0)
        sprintf(fmt, "%%g");
    else
        sprintf(fmt, "%%.%df", nPrecision);
    sprintf(buf, fmt, dVal);
    SetText(pDoc, pParent, pszTag, buf);
}
