#include "Enemy1.h"
#include "CSoundManager.h"
#include "CScoreManager.h"

Enemy1::Enemy1()
	:Life(5)
	, Cnt(0)
	, ShotcoolTime(0)
	, ShotCnt(0)
	, ShotOver(1)
	, Cooltime (1)
	, Size(48,48)
	, Ppos ()
	, DeadCnt(0)
	, ExsCnt(0)
{
	for (int i = 0; i < EnemyShotMax; i++)
	{
		Shot[i] = nullptr;
	}
	//m_Position = { WND_W / 2 - Size.x ,WND_H / 2 - Size.x };
}

Enemy1::~Enemy1()
{
}

void Enemy1::Update()
{
	for (int i = 0; i < EnemyShotMax; i++)
	{
		if (Shot[i] != nullptr)
		{
			Shot[i]->Update();
			if (Shot[i]->ShotState == Enemy1Shot::enCharaState::Dead)
			{
				EnemyShot(i);
			}
		}
	}
	if(State == enCharaState::Living)
	{
		m_Position.y+=2;
	
		if (m_Position.y > WND_H)
		{
			State = enCharaState::Ready;
		}

		if (ShotcoolTime <= 0)
		{
			if (Cnt <= 0)
			{
				for (int i = 0; i < EnemyShotMax; i++)
				{
					if (Shot[i] == nullptr)
					{
						CSoundManager::PlaySE(CSoundManager::SE_Eshot);
						Shot[i] = new Enemy1Shot();
						Shot[i]->SetImage(m_pImg);
						Shot[i]->PlayerPos(Ppos);
						Shot[i]->EnemyPos(m_Position);
						Shot[i]->atackPos();
						Shot[i]->ShotState = Enemy1Shot::enCharaState::Living;
						ShotCnt++;
						Cnt = 30;
						break;
					}
				}
			}
			else {
				Cnt--;
			}

			if (ShotCnt == ShotOver)
			{
				ShotCnt = 0;
				ShotcoolTime = Cooltime * 60;
			}
		}
		else
		{
			ShotcoolTime--;
			if (ShotcoolTime <= 0)
			{
				ShotcoolTime = 0;
			}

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
		if (ExsCnt > 11*2)
		{
			State = enCharaState::Ready;
		}
	}
	else if (State == enCharaState::Ready)
	{
		m_Position.y = WND_H + 64;
		DeadCnt = 0;
		for (int i = 0; i < EnemyShotMax; i++)
		{
			if (Shot[i] == nullptr)
			{
				DeadCnt++;
			}
		}
		if (DeadCnt == EnemyShotMax)
		{
			State = enCharaState::Dead;
		}
		else
		{
			State = enCharaState::Ready;
		}
	}
}

void Enemy1::Draw(CCamera* pCamera)
{
	for (int i = 0; i < EnemyShotMax; i++)
	{
		if (Shot[i] != nullptr)
		{
			Shot[i]->Draw(pCamera);
		}
	}
	if (State == enCharaState::Living)
	{
		m_pImg->TransAlBlend(
			m_Position.x,		//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			Size.x,					//画像幅
			Size.y,					//画像高さ.
			0,					//元画像x座標.
			64,					//元画像y座標.
			255,
			56,
			56);
	
	}
	else if (State == enCharaState::Dying)
	{
		m_pImg->TransAlBlend(
			m_Position.x,	//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			Size.x,							//画像幅
			Size.y,							//画像高さ.
			(ExsCnt / 2) * 64,									//元画像x座標.
			128,								//元画像y座標.
			255,
			64,
			64);
	}

}


VECTOR2 Enemy1::GetEnemy1BPosi(int i)
{
	if (Shot[i] != nullptr)
	{
		return Shot[i]->GetPosition();
	}
	else
	{
		return VECTOR2(-32, -32);
	}
}
void Enemy1::Dying1()
{
	State = enCharaState::Dying;
	CSoundManager::PlaySE(CSoundManager::SE_Eexplosion);

}