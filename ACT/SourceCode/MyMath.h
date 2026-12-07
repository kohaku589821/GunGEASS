#pragma once
constexpr float PI = 3.14159265358979323846f;
//ベクトル構造体.
struct VECTOR2
{

	float x;
	float y;

	VECTOR2( float xSrc, float ySrc)
		: x(xSrc)
		, y(ySrc)
	{}
	VECTOR2()
		: VECTOR2(0, 0)
	{}
};
struct Hitjudgment {
	float x;	//x座標.
	float y;	//y座標.
	float w;	//幅.
	float h;	//高さ.
};