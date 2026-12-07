#include "CClear.h"
#include"Global.h"

//コンストラクタ
CClear::CClear()
	:m_pTItle(nullptr)
	,m_pmojiImg2(nullptr)
{
}

//デストラクタ
CClear::~CClear()
{
}

void CClear::Update()
{
}

void CClear::Draw()
{
	//背景のまっくろのやつ表示
	m_pTItle->TransBlt(
		0, 0,			//表示先X座標、Y座標
		WND_W, WND_H,	//表示先幅、高さ
		0, 0);			//読み込み元X座標、Y座標

	//クリアの文字
	m_pmojiImg2->TransBlt(
		WND_W/2-((32*21)/2), WND_H/3,			//表示先X座標、Y座標
		32*21, 32*4,	//表示先幅、高さ
		0, 0);			//読み込み元X座標、Y座標


	
}