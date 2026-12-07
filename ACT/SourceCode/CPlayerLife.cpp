#include "CPlayerLife.h"
#include "CSoundManager.h"	//サウンドマネージャークラス.

CPlayerLife::CPlayerLife()
	: m_Life(3)
	, m_Invincible(false)
	, m_Invincible_cnt(0)
{

}

CPlayerLife::~CPlayerLife()
{

}
void CPlayerLife::InitializeLife()
{
	m_Life			 = 3;
	m_Invincible	 = false;
	m_Invincible_cnt = 0;
}

void CPlayerLife::Create()
{
	m_Life = 3;
	m_Invincible = false;
	m_Invincible_cnt = 0;
}

void CPlayerLife::Update()
{
	//無敵なら
	if (m_Invincible == true)
	{
		//無敵になってからの秒数を増やす
		m_Invincible_cnt++;
		//無敵からが決まった時間たったなら初期化
		if (m_Invincible_cnt > 60 * 3.3)
		{
			m_Invincible = false;
			m_Invincible_cnt = 0;
		}
	}
}

void CPlayerLife::PlayerLiving()
{

	if (m_Invincible == false)
	{
		m_Life -= 1;
		m_Invincible = true;
	}
	if (m_Life > 0)
	{
		//被ダメージ音再生
		CSoundManager::PlaySE(CSoundManager::SE_Pdamage);
		//無敵状態にする
		m_Invincible = true;
	}

}










