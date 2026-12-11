// dibpal.h : header file
//
// CDIBPal class
//

#ifndef __DIBPAL__
#define __DIBPAL__

#include "dib.h"
#if 1 // BUGFIX for VC 2.0
#include "windows.h"
#include "mmsystem.h"
#endif

class CDIBPal : public CPalette
{
public:
    CDIBPal();
    ~CDIBPal();
    BOOL Create(CDIB* pDIB);            // Create from a DIB.
    int GetNumColors();                 // Get the number of colors
                                        // in the palette.
    void Draw(CDC* pDC, CRect* pRect, BOOL bBkgnd = FALSE); 
    BOOL SetSysPalColors();
    BOOL Load(char* pszFileName = NULL);
    BOOL Load(CFile* fp);  
    BOOL Load(HANDLE hFile);
    BOOL Load(HMMIO hmmio);
    BOOL Save(CFile* fp);  
    BOOL Save(HANDLE hFile);
    BOOL Save(HMMIO hmmio);
};

#endif // __DIBPAL__

