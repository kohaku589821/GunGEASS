#include "Cspecialweapon.h"
#include "CSoundManager.h"	//サウンドマネージャークラス.

Cspecialweapon::Cspecialweapon()
	:Special_H(0)
	, m_Specialcnt(0)
	, m_Specialflag(false)
	, m_SpecialHitflag()
	, m_SpecialPosition()
	, Specialposi()
	, m_Specialpoint(0)
	, m_SpecialSEcnt(1)
{
}

Cspecialweapon::~Cspecialweapon()
{
}

void Cspecialweapon::Initialize()
{
	Special_H = 0;
	m_Specialcnt = 0;
	m_Specialflag = false;
	m_SpecialHitflag = false;
	m_Specialpoint = 0;
	m_SpecialInvincible = false;
	m_SpecialInvinciCnt = 0;
	m_SpecialSEcnt = 1;
}

void Cspecialweapon::Create()
{
	Special_H = 0;
	m_Specialcnt = 0;
	m_Specialflag = false;
	m_SpecialHitflag = false;
	m_Specialpoint = 0;
	m_SpecialSEcnt = 1;
}

void Cspecialweapon::Start(VECTOR2 SPPosition)
{
	//発射されていない
	if (m_Specialflag == false)
	{
		Special_H = 0;
		//プレイヤーにポジションを合わせる.
		m_SpecialPosition.x = SPPosition.x - 48;
		m_SpecialPosition.y = SPPosition.y;

		//発射フラグをオンにする.
		m_Specialflag = true;
		m_SpecialInvincible = true;
	}
}

void Cspecialweapon::Update()
{
	//必殺技ポイントが100を超えたら100にする.
	if (m_Specialpoint > 100)
	{
		m_Specialpoint = 100;
	}

	if (m_Specialpoint >= 100)
	{
		if (m_SpecialSEcnt > 0)
		{
			CSoundManager::PlaySE(CSoundManager::SE_Specialmax);
			m_SpecialSEcnt = 0;
		}
	}

	//発射フラグがオンなら.
	if (m_Specialflag == true)
	{
		//弾を上に飛ばす
		m_SpecialPosition.y -= 20;

		if (m_Specialpoint > 0)
		{
			if (Special_H < 2000)
			{
				Special_H += 20;
			}
			if (Special_H % 200 == 0)
			{
				m_Specialpoint -= 10;
			}
		}

		//画面買いに出れば.
		if (m_SpecialPosition.y < -2088)
		{
			//発射フラグをオフに.
			m_Specialflag = false;
			m_SpecialHitflag = false;
			//specialを即使えるようにする.
			m_Specialpoint = 0;
			//画面外へ.
			m_SpecialPosition.x = 0 - 64;
			m_SpecialSEcnt = 1;
		}
	}
	if (m_SpecialInvincible == true)
	{
		m_SpecialInvinciCnt++;
	}
	if (m_SpecialInvinciCnt > 60 * 5)
	{
		m_SpecialInvincible = false;
		m_SpecialInvinciCnt = 0;
	}

}

void Cspecialweapon::Draw(CCamera* pCamera)
{
	//発射フラグがオンなら.
	if (m_Specialflag == true)
	{
		m_pImg->TransBlt(
			m_SpecialPosition.x,		//表示位置x座標.
			m_SpecialPosition.y,		//表示位置y座標.
			159,		//画像幅
			Special_H,	//画像高さ.
			96,			//元画像x座標.
			0);		//元画像y座標.
	}
}

void Cspecialweapon::ItemEnemyDead()
{
	//必殺技ポイントを増加.
	m_Specialpoint += 20;
}

void Cspecialweapon::EnemyHitspecialup()
{
	//必殺技ポイントを0増加.
	m_Specialpoint += 0.7;

}

void Cspecialweapon::SpecialHitjudge()
{
	//敵に命中しているか？(命中しているとtrue)
	m_SpecialHitflag = true;
}

