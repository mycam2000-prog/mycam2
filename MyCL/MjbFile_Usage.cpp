// MjbFile_Usage.cpp  -  usage examples
// VS2010 MFC (Unicode build)

#include "stdafx.h"
#include "MjbFile.h"

// ============================================================
// Example 1: Read MJB
// ============================================================
void Example_Read()
{
    CMjbFile mjb;
    if (!mjb.Read("C:\\job\\26149_22A01_INST_NIG.mjb"))
    {
        // AfxMessageBox requires CString or _T() in Unicode MFC
        CString sErr(mjb.GetLastError());
        AfxMessageBox(sErr);
        return;
    }

    MjbHeader& hdr = mjb.Header();
    TRACE("JobName: %s\n", hdr.sJobName.c_str());

    // Iterate shapes
    std::vector<MjbShape>& shapes = mjb.Shapes();
    for (size_t i = 0; i < shapes.size(); ++i)
    {
        MjbShape& s = shapes[i];
        TRACE("Shape[%d]: %s\n", (int)i, s.sShapeName.c_str());
        if (!s.geometries.empty())
            TRACE("  ISOData length: %d bytes\n", (int)s.geometries[0].sISOData.size());
    }

    // Iterate cuts
    std::vector<MjbCut>& cuts = mjb.Cuts();
    for (size_t i = 0; i < cuts.size(); ++i)
    {
        MjbCut& c = cuts[i];
        TRACE("Cut[%d]: %s, Wire=%s, Height=%.1fmm, NbCuts=%d\n",
            (int)i,
            c.sCutName.c_str(),
            c.sWire.c_str(),
            c.dHeight * 1000.0,
            c.nNbCuts);

        // Find linked Shape
        MjbShape* pShape = mjb.FindShape(c.sShapeId.c_str());
        if (pShape)
            TRACE("  -> Shape: %s\n", pShape->sShapeName.c_str());

        // Find linked Point
        MjbPoint* pPoint = mjb.FindPoint(c.sPointId.c_str());
        if (pPoint)
            TRACE("  -> Start: X=%.4fmm Y=%.4fmm\n",
                pPoint->dPointX * 1000.0,
                pPoint->dPointY * 1000.0);
    }

    // Programs
    std::vector<MjbProgram>& progs = mjb.Programs();
    TRACE("Programs: %d\n", (int)progs.size());
    for (size_t i = 0; i < progs.size(); ++i)
        TRACE("  [%d] %s (%s)\n", (int)i,
            progs[i].sName.c_str(), progs[i].sSyntaxe.c_str());
}

// ============================================================
// Example 2: Write MJB
// ============================================================
void Example_Write()
{
    CMjbFile mjb;

    // Header
    MjbHeader& hdr = mjb.Header();
    hdr.sJobName        = "MY_PART_001";
    hdr.sPointNames     = "MY_PART_001";
    hdr.sIsoInitialBloc = "M80 M29 M24 G10P36 B-1";
    hdr.nPalet          = 1;
    hdr.nOSP            = 1;

    // Shape
    MjbShape shape;
    shape.sObjectId  = "10000011";
    shape.sShapeName = "ISO_0011";
    shape.nType      = 0;
    shape.nForm      = 0;

    MjbGeometry geo;
    geo.sObjectId     = "20000011";
    geo.sGeometryName = "GEO_0011";
    geo.dOffsetMax    = 1.0;
    geo.sISOData =
        "%\r\n"
        "G92 X0. Y0. I35. J0.\r\n"
        "G01 X0. Y-2.\r\n"
        "G41\r\n"
        "G01 X5. Y-2.\r\n"
        "G01 X5. Y5.\r\n"
        "G01 X-5. Y5.\r\n"
        "G01 X-5. Y-2.\r\n"
        "G01 X0. Y-2.\r\n"
        "G40\r\n"
        "G00 X0. Y0.\r\n"
        "M02\r\n";

    shape.geometries.push_back(geo);
    mjb.Shapes().push_back(shape);

    // Cut
    MjbCut cut;
    cut.sObjectId   = "30000011";
    cut.sCutName    = "Cut-out30000011";
    cut.sShapeId    = "10000011";
    cut.sPointId    = "40000011";
    cut.sEDMSeqName = "AH_T35_D3";
    cut.dHeight     = 0.035;
    cut.sMaterial   = "A";
    cut.sWire       = "LS25";
    cut.nNbCuts     = 3;
    mjb.Cuts().push_back(cut);

    // Point
    MjbPoint pt;
    pt.sObjectId     = "40000011";
    pt.nNumber       = 1001;
    pt.sName         = "PC0011";
    pt.nCoordSysType = 1;
    pt.dPointX       = 0.0;
    pt.dPointY       = 0.0;
    pt.sRefPointNum  = "undefined";
    pt.sPointU = pt.sPointV = pt.sPointZ = pt.sPointA = pt.sPointB = "undefined";
    mjb.Points().push_back(pt);

    // Main program
    MjbProgram mainProg;
    mainProg.sObjectId   = "50000000";
    mainProg.sName       = "Main";
    mainProg.sSyntaxe    = "CMD";
    mainProg.sOperations =
        "\r\nWPH,35\r\n"
        "SAX,P,X0.,Y0.\r\n"
        "SAX,C,X0.,Y0.\r\n"
        "WCT\r\n"
        "MOV,C,X0.,Y0.\r\n"
        "CCF,PROG_0011\r\n"
        "WCT\r\n      ";
    mjb.Programs().push_back(mainProg);

    // Sub program
    MjbProgram subProg;
    subProg.sObjectId   = "50000011";
    subProg.sName       = "PROG_0011";
    subProg.sSyntaxe    = "X050";
    subProg.sOperations =
        "\r\nMSG,NO 1-1\r\n"
        "MOV,C,X0.,Y0.\r\n"
        "CLE,-0.02\r\n"
        "THD\r\n"
        "DRS,ISO_0011\r\n"
        "CUT,ISO_0011,AH_T35_D3,E1,H35\r\n"
        "MSG,End of NO 1-1\r\n      ";
    mjb.Programs().push_back(subProg);

    if (!mjb.Write("C:\\job\\output.mjb"))
    {
        CString sErr(mjb.GetLastError());
        AfxMessageBox(sErr);
    }
    else
        AfxMessageBox(_T("MJB saved OK"));
}

// ============================================================
// Example 3: Modify existing MJB
// ============================================================
void Example_Modify()
{
    CMjbFile mjb;
    if (!mjb.Read("C:\\job\\input.mjb"))
        return;

    // Change all wire to LS30
    std::vector<MjbCut>& cuts = mjb.Cuts();
    for (size_t i = 0; i < cuts.size(); ++i)
        cuts[i].sWire = "LS30";

    // Change height to 40mm
    for (size_t i = 0; i < cuts.size(); ++i)
        cuts[i].dHeight = 0.040;

    mjb.Write("C:\\job\\modified.mjb");
}
