#include "CHitJudgment.h"


CHitJudgment::CHitJudgment()
{

}

CHitJudgment::~CHitJudgment()
{

}

bool CHitJudgment::SquareSquare(Hitjudgment A, Hitjudgment B)
{
	//自機の当たり判定.
	if ((A.x <= B.x + B.w) && (B.x <= A.x + A.w) &&
		(A.y <= B.y + B.h) && (B.y <= A.y + A.h))
	{
		//命中した時.
		return true;
	}
	return false;
}
bool CHitJudgment::DownSquare(Hitjudgment A, Hitjudgment B)
{
	//自機の当たり判定
	if ((A.y + A.h >= B.y) && (A.y + A.h <= B.y + B.h) && // Y軸方向の重なり
		(A.x <= B.x + B.w) && (A.x + A.w >= B.x))   // X軸方向の重なり（横の重なり）
	{
		return true;
	}
	return false;
}

bool CHitJudgment::TOPSquare(Hitjudgment A, Hitjudgment B)
{
	//自機の当たり判定
	if ((A.y <= B.y + B.h) && (A.y >= B.y) && // Y軸方向の重なり（Aの上端がBの領域内にある）
		(A.x <= B.x + B.w) && (A.x + A.w >= B.x))  // X軸方向の重なり（横の重なり）
	{
		return true;
	}
	return false;
}
bool CHitJudgment::LeftSquare(Hitjudgment A, Hitjudgment B)
{
	// Aの左端がBの右端よりも左にあり、かつBの左端を越えていないか
	bool overlap_x = (A.x <= B.x + B.w) && (A.x >= B.x);

	// AとBが縦方向に重なっているか？
	bool overlap_y = (A.y < B.y + B.h) && (A.y + A.h > B.y);

	if (overlap_x && overlap_y)
	{
		return true;
	}
	return false;
}

bool CHitJudgment::RightSquare(Hitjudgment A, Hitjudgment B)
{

	// Aの右端がBの左端を越え、かつBの右端を越えていないか
	bool overlap_x = (A.x + A.w >= B.x) && (A.x + A.w <= B.x + B.w);

	// AとBが縦方向に重なっているか
	bool overlap_y = (A.y < B.y + B.h) && (A.y + A.h > B.y);

	if (overlap_x && overlap_y)
	{
		return true;
	}
	return false;
}
//bool CHitJudgment::circlesquare(Hitjudgment A, Hitjudgment B)
//{
//#undef min
//#undef max
//
//	float x = std::max(PPosisyon.x, std::min(EPosisyon.x + dia / 2, PPosisyon.x + esca));			//最近点x=最大値(矩形x,最小値(円の中心地,矩形の幅)
//	float y = std::max(PPosisyon.y, std::min(EPosisyon.y + dia / 2, PPosisyon.y + esca));			//最近点y=最大値(矩形y,最小値(円の中心地,矩形の高さ)
//
//	//最近点と円の中心の距離
//	float dx = (EPosisyon.x + dia / 2) - x;
//	float dy = (EPosisyon.y + dia / 2) - y;
//
//	//距離の二乗
//	float range = dx * dx + dy * dy;
//
//	//当たっているかどうか
//	if (range < (dia / 2) * (dia / 2)) {
//
//		return false;
//
//	}
//	return true;
//}
