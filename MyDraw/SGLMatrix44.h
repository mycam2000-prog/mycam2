#ifndef SGLMATRIX44_H
#define SGLMATRIX44_H

#include "../mypoint/pointdef.h"
//4X4 행렬
class SGLMatrix44
{
public:
	union
	{
		//여러가지 표현방식을 사용함.
		struct // 각기 하나의변수로
		{
			double m11, m12, m13, m14; //1행4열
			double m21, m22, m23, m24; //2행4열
			double m31, m32, m33, m34; //3행4열
			double m41, m42, m43, m44; //4행4열
		};
		struct
		{
			double r1[4]; //회전 형태로
			double r2[4];
			double r3[4];
			double r4[4];
		};
		struct
		{
			double m[4][4];//2차원 배열 형태로
		};
	};
public:
	SGLMatrix44(void);//빈 생성자
	SGLMatrix44(const SGLMatrix44& matrix); //행렬값을 가지고 생성
	~SGLMatrix44(void);//소멸자

	void identity(void);//단위 행렬로 만든다
	void transpose(void);//전치 행렬로 변환
	void rotateX(double angle); //X축 회전
	void rotateY(double angle); //Y축 회전
	void rotateZ(double angle); //Z축 회전
	void rotateXYZ(double x, double y, double z, double angle); //오일러 각도를 가지고 X,Y,Z축으로 회전
	void translate(double x, double y, double z); //X,Y,Z축으로 이동
	void scale(double x, double y, double z); //X,Y,Z축으로 크기 변화
	void mirror_X(); 
	void mirror_Y(); 
	
	CDPoint Apply(CDPoint * pt);
	REALPOINT Apply(REALPOINT * pt);
	//accum
	void accumMirror_X(); 
	void accumMirror_Y(); 
	void accumRotateX(double angle); //X축 회전 값과 현재 값 곱하기 
	void accumRotateY(double angle); //Y축 회전 값과 현재 값 곱하기
	void accumRotateZ(double angle); //Z축 회전값과 현재 값 곱하기
	void accumRotateXYZ(double x, double y, double z, double angle); //X,Y,Z축 회전 값과 현재 값 곱하기
	void accumTranslate(double x, double y, double z); //이동 회전 값과 현재 값 곱하기
	void accumScale(double x, double y, double z);// x,y,z축 크기값과 현재 값 곱하기

	//MATRIX44 = MATRIX44 + MATRIX44
	SGLMatrix44 operator+(const SGLMatrix44& matrix) const; //4X4 행렬 더하기 연산자
	//const SGLMatrix44& operator+(const SGLMatrix44& matrix);
	void operator+=(const SGLMatrix44& matrix); //

	//MATRIX44 = MATRIX44 - MATRIX44
	SGLMatrix44 operator-(const SGLMatrix44& matrix) const;//4X4 행렬 빼기 연산자
	//const SGLMatrix44& operator-(const SGLMatrix44& matrix);
	void operator-=(const SGLMatrix44& matrix);

	//MATRIX44 = MATRIX44 * MATRIX44
	SGLMatrix44 operator*(const SGLMatrix44& matrix) const;//4X4 행렬 곱하기 연산자 
	//const SGLMatrix44& operator*(const SGLMatrix44& matrix);
	void operator*=(const SGLMatrix44& matrix);

	//POINT3D = MATRIX44 * POINT3D
	CDPoint operator*(const CDPoint & pt) const;//3차원 정점 곱하기 연산자
	REALPOINT operator*(const REALPOINT & pt) const;//3차원 정점 곱하기 연산자
	
};


#endif