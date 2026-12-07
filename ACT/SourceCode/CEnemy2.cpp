#include "CEnemy2.h"
#include "CSoundManager.h"
#include "CScoreManager.h"

Enemy2::Enemy2()
	:Life(3)
	, ExsCnt()
	, Cnt()
	, Spead(5)
{
}

Enemy2::~Enemy2()
{
}

void Enemy2::Update()
{
	if (State == enCharaState::Living)
	{
		m_Position.y += Spead;
		if (m_Position.y >= WND_H)
		{
			State = enCharaState::Dead;
		}
		if (Life <= 0)
		{
			State = enCharaState::Dying;
			CSoundManager::PlaySE(CSoundManager::SE_Eexplosion);
			CScoreManager::GetInstance()->AddScore(500);
		}
	}
	else if (State == enCharaState::Dying)
	{
		ExsCnt++;
		if (ExsCnt > 11 * 2)
		{
			State = enCharaState::Dead;
		}
	}
}

void Enemy2::Draw(CCamera* pCamera)
{
	if (State == enCharaState::Living)
	{
		m_pImg->TransAlBlend(
			m_Position.x,        //表示位置x座標.
			m_Position.y,        //表示位置y座標.
			32,                    //画像幅
			32,                    //画像高さ.
			128,                    //元画像x座標.
			64,                    //元画像y座標.
			255,
			32,
			32);

	}
	else if (State == enCharaState::Dying)
	{
		m_pImg->TransAlBlend(
			m_Position.x,	//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			32,							//画像幅
			32,							//画像高さ.
			(ExsCnt / 2) * 64,									//元画像x座標.
			128,								//元画像y座標.
			255,
			64,
			64);
	}
}

void Enemy2::Dying2()
{
	State = enCharaState::Dying;
	CSoundManager::PlaySE(CSoundManager::SE_Eexplosion);

}

