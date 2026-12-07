#include "CSelect.h"

//コンストラクタ
CSelect::CSelect()
	: m_pTItle(nullptr)
	, m_pmojiImg(nullptr)
	, m_pSelectCnt(nullptr)
{
}

//デストラクタ
CSelect::~CSelect()
{
}


void CSelect::Update()
{
}

void CSelect::Draw()
{
	//背景のまっくろのやつ表示
	m_pTItle->TransBlt(
		0,0,			//表示先X座標、Y座標
		WND_W, WND_H,	//表示先幅、高さ
		0, 0);			//読み込み元X座標、Y座標


	m_pmojiImg->TransBlt(
		300, WND_H/3,
		32*16, 32*4,
		0, 0);

	//select文字
	m_pmojiImg->TransBlt(
		435, WND_H / 2,		//表示先X座標、Y座標
		32 * 6, 32 * 6,						//表示先幅、高さ
		0, 32*6);							//読み込み元X座標、Y座標;


	//矢印
	int currentSelect = *m_pSelectCnt;
	int arrow = 0;

	// 取り出した数字(currentSelect)で場所を決める
	if (currentSelect == 0)
	{
		arrow = (WND_H / 2) - (32 / 2);
	}
	else if (currentSelect == 1)
	{
		arrow= (WND_H / 2) + (32 + 32 / 2);
	}
	else if (currentSelect == 2)
	{
		arrow = (WND_H / 2) + (32 * 3 + 32 / 2);
	}

	// 矢印を描画する（1回だけ）
	m_pmojiImg->TransBlt(
		430-32, arrow,	//表示先X座標、Y座標
		32 * 2, 32 * 3,						//表示先幅、高さ
		32 * 6, 32 * 15);					//読み込み元X座標、Y座標;
			



	


}