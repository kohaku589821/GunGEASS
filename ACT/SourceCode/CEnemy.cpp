#include "CEnemy.h"

CEnemy::CEnemy()
	: m_State(enCharaState::Ready)

{
	m_Position = VECTOR2(WND_W / 2 - 16 ,  64);
	m_State = enCharaState::Living;
}

CEnemy::~CEnemy()
{
}

void CEnemy::Update()
{

}

void CEnemy::Draw(CCamera* pCamera)
{
	m_FrameSplit.w = 32;
	m_FrameSplit.h = 32;
	m_FrameSplit.x = 32 * 10;
	m_FrameSplit.y = 0;
	
	if (m_State == enCharaState::Living)
	{
		//敵の表示.
		m_pImg->TransBlt(
			m_Position.x,		//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			m_FrameSplit.w,		//表示幅.
			m_FrameSplit.h,		//表示高さ.
			m_FrameSplit.x,		//元画像読込開始x座標.
			m_FrameSplit.y		//元画像読込開始y座標.
		);
	}
	if (m_State == enCharaState::Dead)
	{
		//敵の表示.
		m_pImg->TransBlt(
			m_Position.x,		//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			m_FrameSplit.w,		//表示幅.
			m_FrameSplit.h,		//表示高さ.
			32 * 10,	//元画像読込開始x座標.
			32		//元画像読込開始y座標.
		);
	}

}

void CEnemy::GetEnemyHit()
{
	m_State = enCharaState::Dead;
}

