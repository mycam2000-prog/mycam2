// GLTrihedron.cpp: implementation of the CGLTrihedron class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "GLTrihedron.h"
#include "MMath.h"

#include <cstring>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CGLTrihedron::CGLTrihedron()
{
    glObjType = GLTRIHEDRON;
    coneObj = gluNewQuadric();
    gluQuadricOrientation(coneObj, GLU_OUTSIDE);
    gluQuadricDrawStyle(coneObj,GLU_SILHOUETTE);
    firstTime = true;
    triList = 0;
    InitDisplayLists();
}

CGLTrihedron::CGLTrihedron(GLfloat size)
{
    glObjType = GLTRIHEDRON;
    coneObj = gluNewQuadric();
    gluQuadricOrientation(coneObj, GLU_OUTSIDE);
    gluQuadricDrawStyle(coneObj,GLU_SILHOUETTE);
    csSize = size;
//    ComputeBoundLimits();
//    glObjID = (int)glObjType + CGLObject::GetCount();
    firstTime = true;
    triList = 0;
    InitDisplayLists();
}

CGLTrihedron::~CGLTrihedron()
{
    glDeleteLists(base, 96);
    glDeleteLists(triList, 1);
}


void CGLTrihedron::DefineDisplay()
{
    glCallList(triList);
}

void CGLTrihedron::InitDisplayLists()
{
/*
		if(firstTime)
    {
		//	Font = FontCreate(wglGetCurrentDC(), "Monospace", 15, 0, 0);
			if(triList)
					glDeleteLists(triList, 1);
			triList = glGenLists(1);
			BeginList(triList, GL_COMPILE);
			firstTime = false;
    }
    glDisable(GL_LIGHTING);
    glDisable(GL_COLOR_MATERIAL);
    //glDisable(GL_DEPTH_TEST);
*/
    //Axes' label
/*    glColor3f(1.0f, 1.0f, 0.0f);
    glRasterPos3d(0.5*csSize, 0, 0);
    DrawText("X");
    glRasterPos3d(0, 0.5*csSize, 0);
    DrawText("Y");
    glRasterPos3d(0, 0, 0.5*csSize);
    DrawText("Z");
*/
		glDisable(GL_LINE_STIPPLE);
	const int size_org = 60;
    glColor3f(1.0f, 0, 0);
    //X Axis
    glBegin(GL_LINES);
    glVertex3f((GLfloat)m_orgx, (GLfloat)m_orgy, 0.0f);
    glVertex3f((GLfloat)(m_orgx + size_org*(1/m_scale)),  (GLfloat)m_orgy, 0.0f);
    glEnd();
		glPushMatrix();	
    glTranslated((GLfloat)(m_orgx + size_org*(1/m_scale)),  (GLfloat)m_orgy, 0.0f);
    glRotatef(90.0f,0.0f,1.0f,0.0f);
    glScaled((1/m_scale),(1/m_scale),(1/m_scale));
    gluCylinder(coneObj,0.027*csSize,0,0.09*csSize,10,10);
    glPopMatrix();

    glColor3f(0,1.0f,  0);
    //Y Axis
    glBegin(GL_LINES);
    glVertex3f((GLfloat)m_orgx, (GLfloat)m_orgy, 0.0f);
    glVertex3f((GLfloat)m_orgx,  (GLfloat)(m_orgy + size_org*(1/m_scale)), 0.0f);
    glEnd();
		glPushMatrix();	
    glTranslated((GLfloat)m_orgx,  (GLfloat)(m_orgy + size_org*(1/m_scale)), 0.0f);
    glRotatef(-90.0f,1.0f,0.0f,0.0f);
    glScaled((1/m_scale),(1/m_scale),(1/m_scale));
    gluCylinder(coneObj,0.027*csSize,0,0.09*csSize,10,10);
    glPopMatrix();
    //Z Axis
    glColor3f(0,0,1.0f);
    glBegin(GL_LINES);
    glVertex3f((GLfloat)m_orgx, (GLfloat)m_orgy, 0.0f);
    glVertex3f((GLfloat)m_orgx, (GLfloat)m_orgy,(GLfloat)( size_org*(1/m_scale)));
    glEnd();
		glPushMatrix();	
    glTranslated((GLfloat)m_orgx, (GLfloat)m_orgy, (GLfloat)(size_org*(1/m_scale)));
//    glRotatef(-90.0f,1.0f,0.0f,0.0f);
    glScaled((1/m_scale),(1/m_scale),(1/m_scale));
    gluCylinder(coneObj,0.027*csSize,0,0.09*csSize,10,10);
    glPopMatrix();
/*
    glColor3f(1.0f, 0, 0);
    //X Axis
    glBegin(GL_LINES);
    glVertex3f((GLfloat)m_orgx, (GLfloat)m_orgy, 0.0f);
    glVertex3f((GLfloat)m_orgx + (0.8f*csSize*0.5f),  (GLfloat)m_orgy, 0.0f);
    glEnd();
		glPushMatrix();	
    glTranslated(m_orgx + 0.8f*csSize*0.5f, m_orgy, 0.0f);
    glRotatef(90.0f,0.0f,1.0f,0.0f);
    gluCylinder(coneObj,0.027*csSize,0,0.09*csSize,10,10);
    glPopMatrix();
    glColor3f(0, 1.0f, 0);
    //Y Axis
    glBegin(GL_LINES);
    glVertex3d(m_orgx, m_orgy, 0.0f);
    glVertex3d(m_orgx, m_orgy+ (0.8f*csSize*0.5f), 0.0f);
    glEnd();
		glPushMatrix();	
    glTranslated(m_orgx, m_orgy+0.8f*csSize*0.5f, 0.0f);
    glRotated(-90.0f,1.0f,0.0f,0.0f);
    gluCylinder(coneObj,0.027*csSize,0,0.09*csSize,10,10);
    glPopMatrix();
    glColor3f(0, 0, 1.0f);
    //Z Axis
    glBegin(GL_LINES);
    glVertex3f(m_orgx, m_orgy, 0.0f);
    glVertex3f(m_orgx, m_orgy, 0.8f*csSize*0.5f);
    glEnd();
		glPushMatrix();	
    glTranslatef(m_orgx, m_orgy, 0.8f*csSize*0.5f);
    gluCylinder(coneObj,0.027*csSize,0,0.09*csSize,10,10);
    glPopMatrix();
		EndList();
*/
}

void CGLTrihedron::OrgDisplay(double ox,double oy,double scale)
{
	m_orgx = ox;
	m_orgy = oy;
	m_scale = scale;
  DefineDisplay();
}

void CGLTrihedron::Display(const GLDisplayMode& /*dMode*/)
{
    DefineDisplay();
}

void CGLTrihedron::Hilight(const GLDisplayMode& /*dMode*/)
{
}

void CGLTrihedron::SetSize(GLfloat size,double ox,double oy,double scale)
{
  csSize = size;
	m_orgx = ox;
	m_orgy = oy;
	m_scale = scale;
  firstTime = true;
  InitDisplayLists();
}

void CGLTrihedron::DrawText(char* text)
{
    FontPrintf(Font, 1, text);
}

/*
void CGLTrihedron::ComputeBoundLimits()
{
    itsBox.SetLimits(-csSize, csSize, -csSize, csSize, -csSize, csSize);
}
*/