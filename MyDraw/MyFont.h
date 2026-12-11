#pragma once

#ifdef WIN32
  #define FONT_FILE "C:\\WINdows\\Fonts\\gulim.ttc"
#endif

#ifndef FONT_H
#define FONT_H
#define FONT_SCREEN   5
#define FONT_VIEWPORT 6
 
 
#define FONT_OUTLINE 0
#define FONT_POLYGON 1
#define FONT_TEXTURE 2
#define FONT_PIXEL   3
#define FONT_BITMAP  4
#define FONT_EXTRD   5
 
 #include <FTGL/ftgl.h>

 
#define DEFAULT_SIZE 20
 
 
#include <FTGL/FTGLExtrdFont.h>
#include <FTGL/FTGLOutlineFont.h>
#include <FTGL/FTGLPolygonFont.h>
#include <FTGL/FTGLTextureFont.h>
#include <FTGL/FTGLPixmapFont.h>
#include <FTGL/FTGLBitmapFont.h>
 
 

class CMyFont
{
public:
	CMyFont(void);
	~CMyFont(void);

	FTFont* m_font;
	double     m_Size;
	int     m_type;
 
    CMyFont(double size = 20,int type = FONT_POLYGON, const char * fontfile = FONT_FILE);
    void Print(CString str,double ht);

};
#endif
