#include "StdAfx.h"
#include "MyFont.h"

//#include <font.h>
 

#include <GL/glut.h>
#include <FTGL/ftgl.h>


#if !defined FONT_FILE
#   ifdef WIN32
#       define FONT_FILE "C:\\WINdows\\Fonts\\arial.ttf"
#   else
        // Put your font file here if configure did not find it.
#       define FONT_FILE 0
#   endif
#endif

#define EDITING 1
#define INTERACTIVE 2

#define FTGL_BITMAP 0
#define FTGL_PIXMAP 1
#define FTGL_OUTLINE 2
#define FTGL_POLYGON 3
#define FTGL_EXTRUDE 4
#define FTGL_TEXTURE 5
#define FTGL_BUFFER 6


CMyFont::CMyFont(void)
{
}

CMyFont::CMyFont(double size,int type, const char * fontfile)
{
    m_font = NULL;
    switch(type)
    {
    case FONT_OUTLINE :
        m_font = new FTGLOutlineFont(fontfile);
        break;
    case FONT_POLYGON :
        m_font = new FTGLPolygonFont(fontfile);
        break;
    case FONT_TEXTURE :
        m_font = new FTGLTextureFont(fontfile);
        break;
    case FONT_PIXEL   :
        m_font = new FTGLPixmapFont(fontfile);
        break;
    case FONT_BITMAP  :
        m_font = new FTGLBitmapFont(fontfile);
        break;
    case FONT_EXTRD   :
        m_font = new FTGLExtrdFont(fontfile);
        break;
 
    }
 
    m_type= type;
    if(m_font->Error())
    {
        MessageBox(NULL,_T("지정된 폰트가 없습니다."),_T("ERROR"),MB_OK);
    }
 
    if( !m_font->FaceSize( size))
    {
        MessageBox(NULL,_T("폰트 사이즈를 변경할수 없습니다."),_T("ERROR"),MB_OK);
    }
     
    m_font->Depth(0.);
    m_font->Outset(0,0);
     
    m_font->CharMap(ft_encoding_unicode);
    m_font->FaceSize(size);
}
 
CMyFont::~CMyFont(void)
{
    if(m_font != NULL)
    {
        delete m_font;
        m_font = NULL;
    }
}
 
void CMyFont::Print (CString str,double ht)
{
#ifdef _DEBUG
    FTBBox bbox;
    float x1, y1, z1, x2, y2, z2;
    if(m_font == NULL)return;
   
		bbox = m_font->BBox(str.GetBuffer());
    x1 = bbox.Lower().Xf(); y1 = bbox.Lower().Yf(); z1 = bbox.Lower().Zf();
    x2 = bbox.Upper().Xf(); y2 = bbox.Upper().Yf(); z2 = bbox.Upper().Zf();
//    glColor3f(0.0, 1.0, 0.0);
    // Draw the front face
    glBegin(GL_LINE_LOOP);
        glVertex3f(x1, y1, z1);
        glVertex3f(x1, y2, z1);
        glVertex3f(x2, y2, z1);
        glVertex3f(x2, y1, z1);
    glEnd();
#endif
	m_font->Render(str.GetBuffer());
}
