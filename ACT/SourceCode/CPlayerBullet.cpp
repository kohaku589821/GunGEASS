#include "CPlayerBullet.h"
#include "Global.h"
#include "CSoundManager.h"
CPlayerBullet::CPlayerBullet()
	:	m_ps_ctcnt	()
	,	pBullet		()
{

}

CPlayerBullet::~CPlayerBullet()
{


}

void CPlayerBullet::InitializePlayerBullet()
{
	for (int i = 0; i < PS_MAX; i++)
	{
		pBullet[i].m_BulletPosition.x = -100;		//表示位置x座標.
		pBullet[i].m_BulletPosition.y = -100;		//表示位置y座標.
		pBullet[i].m_Bulletstartflag = false;		//発射フラグオフ.
	}
	for (int i = 0; i < PS_MAX2; i++)
	{
		pBullet2[i].m_BulletPosition.x = -150;		//表示位置x座標.
		pBullet2[i].m_BulletPosition.y = -150;		//表示位置y座標.
		pBullet2[i].m_Bulletstartflag  = false;		//発射フラグオフ.
	}
}
void CPlayerBullet::Start(VECTOR2 Position)
{
	for (int i = 0; i < PS_MAX; i++)
	{
		//発射されていない
		if (pBullet[i].m_Bulletstartflag == false)
		{
			//プレイヤーにポジションを合わせる.
			pBullet[i].m_BulletPosition.x = Position.x + 8;
			pBullet[i].m_BulletPosition.y = Position.y + 20;

			//SE再生.
			CSoundManager::PlaySE(CSoundManager::SE_shot);

			//発射フラグをオンにする.
			pBullet[i].m_Bulletstartflag = true;

			break;
		}
	}
	for (int i = 0; i < PS_MAX2; i++)
	{
		//発射されていない
		if (pBullet2[i].m_Bulletstartflag == false)
		{
			//プレイヤーにポジションを合わせる.
			pBullet2[i].m_BulletPosition.x = Position.x + 40;
			pBullet2[i].m_BulletPosition.y = Position.y + 20;

			////SE再生.
			//CSoundManager::PlaySE(CSoundManager::SE_shot);

			//発射フラグをオンにする.
			pBullet2[i].m_Bulletstartflag = true;

			break;
		}
	}
}

void CPlayerBullet::Update()
{
	for (int i = 0; i < PS_MAX; i++)
	{
		//発射フラグがオンなら.
		if (pBullet[i].m_Bulletstartflag == true)
		{
			//弾を上に飛ばすスピード
			pBullet[i].m_BulletPosition.y -= 16;
			//画面買いに出れば.
			if (pBullet[i].m_BulletPosition.y < -80)
			{
				//発射フラグをオフに.
				pBullet[i].m_Bulletstartflag = false;
				//画面外へ.
				pBullet[i].m_BulletPosition.x = 0 - 80;
			}
		}
	}
	for (int i = 0; i < PS_MAX2; i++)
	{
		//発射フラグがオンなら.
		if (pBullet2[i].m_Bulletstartflag == true)
		{
			//弾を上に飛ばすスピード
			pBullet2[i].m_BulletPosition.y -= 16;
			//画面買いに出れば.
			if (pBullet2[i].m_BulletPosition.y < -80)
			{
				//発射フラグをオフに.
				pBullet2[i].m_Bulletstartflag = false;
				//画面外へ.
				pBullet2[i].m_BulletPosition.x = 0 - 80;
			}
		}
	}

}

void CPlayerBullet::Draw(CCamera* pCamera)
{
	for (int i = 0; i < PS_MAX; i++)
	{
		//発射フラグがオンなら.
		if (pBullet[i].m_Bulletstartflag == true)
		{
			m_pImg->TransBlt(
				pBullet[i].m_BulletPosition.x,			//表示位置x座標.
				pBullet[i].m_BulletPosition.y,		//表示位置y座標.
				16,										//画像幅
				16,										//画像高さ.
				64,										//元画像x座標.
				0);										//元画像y座標.
		}
	}

	for (int i = 0; i < PS_MAX2; i++)
	{
		//発射フラグがオンなら.
		if (pBullet2[i].m_Bulletstartflag == true)
		{
			m_pImg->TransBlt(
				pBullet2[i].m_BulletPosition.x,		//表示位置x座標.
				pBullet2[i].m_BulletPosition.y,		//表示位置y座標.
				16,										//画像幅
				16,										//画像高さ.
				64,										//元画像x座標.
				0);										//元画像y座標.
		}
	}
}

void CPlayerBullet::GetEnemyHit(int i)
{
		pBullet[i].m_Bulletstartflag = false;
		pBullet[i].m_BulletPosition.x = 0;		//表示位置x座標.
		pBullet[i].m_BulletPosition.y = 0;
}

void CPlayerBullet::GetEnemyHit2(int i)
{
		pBullet2[i].m_Bulletstartflag = false;
		pBullet2[i].m_BulletPosition.x = 0;		//表示位置x座標.
		pBullet2[i].m_BulletPosition.y = 0;

}
