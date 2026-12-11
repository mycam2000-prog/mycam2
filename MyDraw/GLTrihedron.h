//############################################################################

//  Author:	Sharjith Nair
//  Email:	sharjith_ssn@hotmail.com

// Program:	OpenGL, MFC C++ 

//							Important Notice:

//	This Idea and the Application is Copyright(c) Sharjith Nair 2002, 2003.
//	You can freely use it as long as you credit me for it.

//	No guarantee/warranty is given on this app and I will not be responsible 
//	for any damage to you, your property or any other person from using it.
//	USE IT ON YOUR OWN RISK.

//	Thankyou
//	Sharjith Nair.

//#############################################################################

// GLTrihedron.h: interface for the CGLTrihedron class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_GLTRIHEDRON_H__F1DE074D_EC62_4F52_9890_7612816C931B__INCLUDED_)
#define _GLTRIHEDRON_H__F1DE074D_EC62_4F52_9890_7612816C931B__INCLUDED_

#include "stdafx.h"
#include <GL/gl.h>
#include <GL/glu.h>
#include "GLTypeEnums.h"

#include "Draw.h"
#include "font.h"

class DRAW_EXPORT CGLTrihedron : public CDraw  
{
public:
	CGLTrihedron();
	CGLTrihedron(GLfloat size);
	virtual ~CGLTrihedron();
/*	virtual CGLObject* Copy() const;
*/
	virtual void Hilight(const GLDisplayMode&);
	virtual void Display(const GLDisplayMode& = GLWIREFRAME);
	virtual void DefineDisplay();
	void OrgDisplay(double ox,double oy,double scale);
	void SetSize(GLfloat size,double ox,double oy,double scale); 
private:
	GLfloat csSize;
	static GLuint list;
	GLUquadricObj* coneObj;
	GLuint base;            // base display list for the font set.
	GLuint triList;
	bool firstTime;
	_GLFONT *Font;
	GLObjectType glObjType;
	double m_orgx,m_orgy,m_scale;

private:
	GLvoid BuildFont(GLvoid);
	void DrawText(char* string);
//	void ComputeBoundLimits();
	void InitDisplayLists();

};

#endif // !defined(_GLTRIHEDRON_H__F1DE074D_EC62_4F52_9890_7612816C931B__INCLUDED_)
