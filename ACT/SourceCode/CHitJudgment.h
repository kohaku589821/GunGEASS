#pragma once
#include <algorithm>
#define NOMINMAX
#include "MyMath.h"


/************************************
*
* ヒット判定クラス.
*
* ***********************************/

class CHitJudgment
{
public:
	//struct Hitjudgment {
	//	float x;	//x座標.
	//	float y;	//y座標.
	//	int w;	//幅.
	//	int h;	//高さ.
	//};


	CHitJudgment();
	~CHitJudgment();
	bool SquareSquare(
		Hitjudgment A,		//矩形Aのx,y座標と幅高さ.
		Hitjudgment B);		//矩形Bのx,y座標と幅高さ.
	bool DownSquare(
		Hitjudgment A,
		Hitjudgment B);
	bool TOPSquare(
		Hitjudgment A,
		Hitjudgment B);
	bool LeftSquare(
		Hitjudgment A,
		Hitjudgment B);
	bool RightSquare(
		Hitjudgment A,
		Hitjudgment B);
	//bool circlesquare(
	//	Hitjudgment A,
	//	Hitjudgment B);

private:


};

