#include "stdafx.h"
#include "Matrix44.h"
//생성자로서 0으로 초기화 한다.
CMatrix44::CMatrix44(void)
{
	memset(this, 0, sizeof(CMatrix44));
}
//행열값을 가지고 초기화 한다.
CMatrix44::CMatrix44(const CMatrix44& matrix)
{
	for(int i=0; i<4; i++)
		for(int j=0; j<4; j++)
			m[i][j] = matrix.m[i][j];

}
//소멸자
CMatrix44::~CMatrix44(void)
{
}
//단위 행렬로 만든다.
void CMatrix44::identity(void)
{
	memset(this, 0, sizeof(CMatrix44));
	m11 = m22 = m33 = m44 = 1.0f;
}
void CMatrix44::transpose(void)
{
	CMatrix44 t;

	t.m11 = r1[0];
	t.m12 = r1[1];
	t.m13 = r1[2];
	t.m14 = r1[3];

	t.m21 = r2[0];
	t.m22 = r2[1];
	t.m23 = r2[2];
	t.m24 = r2[3];

	t.m31 = r3[0];
	t.m32 = r3[1];
	t.m33 = r3[2];
	t.m34 = r3[3];

	t.m41 = r4[0];
	t.m42 = r4[1];
	t.m43 = r4[2];
	t.m44 = r4[3];

	*this = t;
}

void CMatrix44::mirror_X()
{
	identity();
	m11 = -1;
}
void CMatrix44::mirror_Y() 
{
	identity();
	m22 = -1;
}


void CMatrix44::rotateX(double angle)
{
	identity();
	double COS = cos(angle);
	double SIN = sin(angle);

	m22 = COS;
	m23 = -SIN;
	m32 = SIN;
	m33 = COS;
}
void CMatrix44::rotateY(double angle)
{
	identity();
	double COS = cos(angle);
	double SIN = sin(angle);

	m11 = COS;
	m13 = SIN;
	m31 = -SIN;
	m33 = COS;
}

void CMatrix44::rotateZ(double angle)
{
	identity();
	double COS = cos(angle);
	double SIN = sin(angle);

	m11 = COS;
	m12 = -SIN;
	m21 = SIN;
	m22 = COS;
}
void CMatrix44::rotateXYZ(double x, double y, double z, double angle)
{
	identity();

	double C = cos(angle);
	double S = sin(angle);

	m11 = x*x*(1-C)+C;
	m12 = x*y*(1-C)-z*S;
	m13 = z*x*(1-C)+y*S;
	m14 = 0.0f;

	m21 = x*y*(1-C)+z*S;
	m22 = y*y*(1-C)+C;
	m23 = y*z*(1-C)-x*S;
	m24 = 0.0f;

	m31 = z*x*(1-C)-y*S;
	m32 = y*z*(1-C)+x*S;
	m33 = z*z*(1-C)+C;
	m34 = 0.0f;

	m41 = 0.0f;
	m42 = 0.0f;
	m43 = 0.0f;
	m44 = 1.0f;
}
void CMatrix44::translate(double x, double y, double z)
{
	identity();
	m14 = x;
	m24 = y;
	m34 = z;
}
void CMatrix44::scale(double x, double y, double z)
{
	identity();
	m11 = x;
	m22 = y;
	m33 = z;
}

//accum
void CMatrix44::accumMirror_X()
{
	CMatrix44 tm;
	tm.mirror_X();
	*this *= tm;
}
void CMatrix44::accumMirror_Y() 
{
	CMatrix44 tm;
	tm.mirror_Y();
	*this *= tm;
}

void CMatrix44::accumRotateX(double angle)
{
	CMatrix44 tm;
	tm.rotateX(angle);
	*this *= tm;
}
void CMatrix44::accumRotateY(double angle)
{
	CMatrix44 tm;
	tm.rotateY(angle);
	*this *= tm;
}
void CMatrix44::accumRotateZ(double angle)
{
	CMatrix44 tm;
	tm.rotateZ(angle);
	*this *= tm;
}
void CMatrix44::accumRotateXYZ(double x, double y, double z, double angle)
{
	CMatrix44 tm;
	tm.rotateXYZ(x, y, z, angle);
	*this *= tm;
}
void CMatrix44::accumTranslate(double x, double y, double z)
{
	CMatrix44 tm;
	tm.translate(x, y, z);
	*this *= tm;
}
void CMatrix44::accumScale(double x, double y, double z)
{
	CMatrix44 tm;
	tm.scale(x, y, z);
	*this *= tm;
}

//MATRIX44 = MATRIX44 + MATRIX44
CMatrix44 CMatrix44::operator+(const CMatrix44& matrix) const
{
	CMatrix44 t;
	int i, j=0;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			t.m[i][j] = m[i][j] + matrix.m[i][j];
		}
	}
	return t;
}
/*const CMatrix44& CMatrix44::operator+(const CMatrix44& matrix)
{
	int i, j=0;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			m[i][j] += matrix.m[i][j];
		}
	}
	return *this;
}*/
void CMatrix44::operator+=(const CMatrix44& matrix)
{
	int i, j=0;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			m[i][j] += matrix.m[i][j];
		}
	}
}

//MATRIX44 = MATRIX44 - MATRIX44
CMatrix44 CMatrix44::operator-(const CMatrix44& matrix) const
{
	CMatrix44 t;
	int i, j=0;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			t.m[i][j] = m[i][j] - matrix.m[i][j];
		}
	}
	return t;
}
/*const CMatrix44& CMatrix44::operator-(const CMatrix44& matrix)
{
	int i, j=0;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			m[i][j] -= matrix.m[i][j];
		}
	}
	return *this;
}*/
void CMatrix44::operator-=(const CMatrix44& matrix)
{
	int i, j=0;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			m[i][j] -= matrix.m[i][j];
		}
	}
}

//MATRIX44 = MATRIX44 * MATRIX44
CMatrix44 CMatrix44::operator*(const CMatrix44& matrix) const
{
	CMatrix44 t;
	int i, j, k;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			t.m[i][j] = 0;
			for(k=0; k<4; k++)
			{
				t.m[i][j] += m[i][k] * matrix.m[k][j];
			}
		}
	}
	return t;
}
/*const CMatrix44& CMatrix44::operator*(const CMatrix44& matrix)
{
	CMatrix44 t;
	int i, j, k;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			t.m[i][j] = 0;
			for(k=0; k<4; k++)
			{
				t.m[i][j] += m[i][k] * matrix.m[k][j];
			}
		}
	}
	*this = t;
	return *this;
}*/
void CMatrix44::operator*=(const CMatrix44& matrix)
{
	CMatrix44 t;
	int i, j, k;
	for(i=0; i<4; i++)
	{
		for(j=0; j<4; j++)
		{
			t.m[i][j] = 0;
			for(k=0; k<4; k++)
			{
				t.m[i][j] += m[i][k] * matrix.m[k][j];
			}
		}
	}
	*this = t;
}

CDPoint CMatrix44::Apply(CDPoint * pt)
{
	CDPoint pt1;
	pt1.m_color = pt->m_color;
	pt1.m_drawstyle = pt->m_drawstyle;
	pt1.m_rad = pt->m_rad;
	pt1.x = m11*pt->x + m12*pt->y + m13*pt->z + m14;
	pt1.y = m21*pt->x + m22*pt->y + m23*pt->z + m24;
	pt1.z = m31*pt->x + m32*pt->y + m33*pt->z + m34;
	return pt1;
}


//POINT3D = MATRIX44 * POINT3D
CDPoint CMatrix44::operator*(const CDPoint& pt) const
{
	CDPoint out_p;
	out_p.m_color = pt.m_color;
	out_p.m_drawstyle = pt.m_drawstyle;
	out_p.m_rad = pt.m_rad;
	out_p.x = m11*pt.x + m12*pt.y + m13*pt.z + m14;
	out_p.y = m21*pt.x + m22*pt.y + m23*pt.z + m24;
	out_p.z = m31*pt.x + m32*pt.y + m33*pt.z + m34;
	return out_p;
}