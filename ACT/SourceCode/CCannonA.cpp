#include "CCannonA.h"
#include "CSoundManager.h"

CCannonA::CCannonA()
	: BulletFrameSize()
	, BulletMainFrameSize()
	, ShotGoFlag(false)
	, ShotRadyFlag(false)
	, LeftLife(40)
	, RightLife(40)
	, OnOff(true)
	, ShotCnt()
	, BulletMainLeft()
	, BulletMainRight()
	, Cnt(0)
	, deleteflg(false)
	, ExsOffLeft(false)
	, ShotnullCntLeft(0)
	, DeadYLeft (0)
	, DeadYRight(0)
	, BossshotASEflag(false)
	, damageRight(false)
	, damageLeft(false)
{
	for (int i = 0; i < 5; i++)
	{
		for (int T = 0; T < 2; T++)
		{
			ExsCnt[T][i] = 33;
			Exsflag[T][i] = false;
			Exspos[T][i] = VECTOR2{ 0,0 };
	
		}
	}
	for (int i = 0; i < BulletMax; i++)
	{
		m_pBulletA[i] = nullptr;
	}
	m_Position.y = 24 * 2.5;
}

CCannonA::~CCannonA()
{
	for (int i = 0; i < BulletMax; i++)
	{
		m_pBulletA[i] = nullptr;
	}
}

void CCannonA::Update()
{



	if (LeftState == enCharaState::Living)
	{
		if (LeftLife <= 0)
		{
			Exsflag[1][0] = true;
			Exspos[1][0] = VECTOR2(WND_W / 2 - (rand() % (160 - 135 + 1) + 135), m_Position.y + 105);
			DeadYLeft = m_Position.y;
			LeftState = enCharaState::Dying;
		}
	}
	if (RightState == enCharaState::Living)
	{
		if (RightLife <= 0)
		{
			Exsflag[0][0] = true;
			Exspos[0][0] = VECTOR2(WND_W / 2 + (rand() % (100 - 75 + 1) + 75), m_Position.y + 105);
			DeadYRight = m_Position.y;
			RightState = enCharaState::Dying;
		}
	}
	for (int i = 0; i < BulletMax; i++)
	{
		if (m_pBulletA[i] != nullptr)
		{
			m_pBulletA[i]->Update();
			if (m_pBulletA[i]->shotFlag == false)
			{
				DestroyBulletA(i);
			}
		}
	}
	
	

	if (OnOff == false)
	{
		if (ShotRadyFlag == false)
		{
			if (ShotGoFlag == false)
			{
				m_Position.y+=3;
				if (m_Position.y > 210)
				{
					BossshotASEflag = false;
					m_Position.y = 210;
					ShotRadyFlag = true;
					ShotGoFlag = true;
					ShotCnt = 6 * 60;

				}
			}

		}

		else if (ShotRadyFlag == true)
		{
			if (ShotGoFlag == false)
			{
				m_Position.y-= 3;
				if (m_Position.y <= 24 * 2.5)
				{
					m_Position.y = 24 * 2.5;
					ShotRadyFlag = false;
					OnOff = true;
					deleteflg = true;
				}

			}

		}
		if (ShotGoFlag == true)
		{
			if (Cnt <= 0)
			{
				if (RightState == enCharaState::Living)
				{
					for (int i = 0; i < BulletMax; i++)
					{
						if (m_pBulletA[i] == nullptr)
						{
							if (BossshotASEflag == false)
							{
								CSoundManager::PlaySE(CSoundManager::SE_BossAshot);
								BossshotASEflag = true;
							}
							m_pBulletA[i] = new CBossBulletA();
							m_pBulletA[i]->SetImage(m_pImg);
							m_pBulletA[i]->shotFlag = true;
							m_pBulletA[i]->start(false);
							break;
						}
					}
				}
				
				if (LeftState == enCharaState::Living)
				{
					for (int i = 0; i < BulletMax; i++)
					{
						if (m_pBulletA[i] == nullptr)
						{

							m_pBulletA[i] = new CBossBulletA();
							m_pBulletA[i]->SetImage(m_pImg);
							m_pBulletA[i]->shotFlag = true;
							m_pBulletA[i]->start(true);
							break;
						}
					}
				}

				Cnt = 3;
			}
			else
			{
				Cnt--;
			}
			ShotCnt--;
			if (ShotCnt <= 0)
			{
				ShotGoFlag = false;
			}
		}
	}

	if (LeftState == enCharaState::Dying)
	{
		if (DeadYLeft <= 24 * 2.5)
		{
			DeadYLeft = 24 * 2.5;
		}
		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[1][i] == true)
			{
				ExsCnt[1][i]--;
				if (ExsCnt[1][i] == 21)
				{
					Exsflag[1][i + 1] = true;
					Exspos[1][i + 1] = VECTOR2(WND_W / 2 - (rand() % (160 - 135 + 1) + 135), DeadYLeft + 95);
				}
				if (ExsCnt[1][i] == 15)
				{
					DeadYLeft -= 50;

					if (DeadYLeft <= 24 * 2.5)
					{
						DeadYLeft = 24 * 2.5;
					}
				}
				if (ExsCnt[1][4] <= 0)
				{
					ExsOffLeft = true;
					if (DeadYLeft <= 24 * 2.5)
					{
						DeadYLeft = 24 * 2.5;
					}
				}
			}
		}
		if (ExsOffLeft == true)
		{
			LeftState  = enCharaState::Ready;
		}

	}
	if (RightState == enCharaState::Dying)
	{
		if (DeadYRight <= 24 * 2.5)
		{
			DeadYRight = 24 * 2.5;
		}
		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[0][i] == true)
			{
				ExsCnt[0][i]--;
				if (ExsCnt[0][i] == 21)
				{
					Exsflag[0][i + 1] = true;
					Exspos[0][i + 1] = VECTOR2(WND_W / 2 + (rand() % (100 -75 + 1) + 75), DeadYRight + 95);
				}
				if (ExsCnt[0][i] == 15)
				{
					DeadYRight -= 50;

					if (DeadYRight <= 24 * 2.5)
					{
						DeadYRight = 24 * 2.5;
					}
				}
				if (ExsCnt[0][4] <= 0)
				{
					ExsOffRight = true;
					if (DeadYRight <= 24 * 2.5)
					{
						DeadYRight = 24 * 2.5;
					}
				}
			}
		}
		if (ExsOffRight == true)
		{
			RightState = enCharaState::Ready;
		}
	}

	/*m_Position.y = 24 * 2.5;*/
}

void CCannonA::Draw(CCamera* pCamera)
{
	BulletMainLeft = WND_W / 2 - 38 * 2.5 - 16 * 2.5;
	BulletMainRight = WND_W / 2 + 38 * 2.5;

	if (LeftState == enCharaState::Living)
	{
		m_pImg->TransAlBlend(
			BulletMainLeft,	//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			16 * 2.5,							//画像幅
			60 * 2.5,							//画像高さ.
			0,						//元画像x座標.
			192,							//元画像y座標.
			255,
			16,
			60);
	}
	if (LeftState == enCharaState::Dying)
	{
		m_pImg->TransAlBlend(
			BulletMainLeft,	//表示位置x座標.
			DeadYLeft,		//表示位置y座標.
			16 * 2.5,							//画像幅
			60 * 2.5,							//画像高さ.
			0,						//元画像x座標.
			192,							//元画像y座標.
			255,
			16,
			60);

		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[1][i] == true) {
				m_pImg->TransAlBlend(
					Exspos[1][i].x,	//表示位置x座標.
					Exspos[1][i].y,		//表示位置y座標.
					60,							//画像幅
					60,							//画像高さ.
					(11 - (ExsCnt[1][i] / 3)) * 64,						//元画像x座標.
					128,							//元画像y座標.
					255,
					64,
					64);
			}

		}
	}
	if (RightState == enCharaState::Dying)
	{

		m_pImg->TransAlBlend(
			BulletMainRight,	//表示位置x座標.
			DeadYRight,		//表示位置y座標.
			16 * 2.5,				//画像幅
			60 * 2.5,				//画像高さ.
			16,						//元画像x座標.
			192,							//元画像y座標.
			255,
			16,
			60);

		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[0][i] == true) {
				m_pImg->TransAlBlend(
					Exspos[0][i].x,	//表示位置x座標.
					Exspos[0][i].y,		//表示位置y座標.
					60,							//画像幅
					60,							//画像高さ.
					(11 - (ExsCnt[0][i] / 3)) * 64,						//元画像x座標.
					128,							//元画像y座標.
					255,
					64,
					64);
			}

		}
	}
	if (RightState == enCharaState::Living)
	{
		m_pImg->TransAlBlend(
			BulletMainRight,	//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			16 * 2.5,				//画像幅
			60 * 2.5,				//画像高さ.
			16,						//元画像x座標.
			192,							//元画像y座標.
			255,
			16,
			60);
	}

	for (int i = 0; i < BulletMax; i++)
	{
		if (m_pBulletA[i] != nullptr)
		{
			m_pBulletA[i]->Draw(pCamera);
		}
	}
	if (LeftState == enCharaState::Living)
	{
		if (damageLeft == true)
		{
			m_pImg->TransAlBlend(
				BulletMainLeft,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				16 * 2.5,							//画像幅
				60 * 2.5,							//画像高さ.
				64,						//元画像x座標.
				192,							//元画像y座標.
				255,
				16,
				60);

			damageLeft = false;
		}
		else
		{
			m_pImg->TransAlBlend(
				BulletMainLeft,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				16 * 2.5,							//画像幅
				60 * 2.5,							//画像高さ.
				32,						//元画像x座標.
				192,							//元画像y座標.
				255,
				16,
				60);
		}
	
	}
	if (RightState == enCharaState::Living)
	{
		if (damageRight == true)
		{
			m_pImg->TransAlBlend(
				BulletMainRight,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				16 * 2.5,				//画像幅
				60 * 2.5,				//画像高さ.
				112,						//元画像x座標.
				192,							//元画像y座標.
				255,
				16,
				60);
			damageRight = false;
		}
		else
		{
			m_pImg->TransAlBlend(
				BulletMainRight,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				16 * 2.5,				//画像幅
				60 * 2.5,				//画像高さ.
				48,						//元画像x座標.
				192,							//元画像y座標.
				255,
				16,
				60);
		}
		
	}
}

void CCannonA::initialize()
{
	for (int i = 0; i < 5; i++)
	{
		for (int T = 0; T < 2; T++)
		{
			ExsCnt[T][i] = 33;
			Exsflag[T][i] = false;
			Exspos[T][i] = VECTOR2{ 0,0 };

		}
	}
}

void CCannonA::ONOF()
{
	OnOff = false;
}

VECTOR2 CCannonA::GetBulletPosi(int i)
{
	if (m_pBulletA[i] != nullptr)
	{
		return m_pBulletA[i]->GetPosition();
	}
	else
	{
		return VECTOR2(-32, -32);
	}
}


void CCannonA::Initialize()
{
	for (int i = 0; i < BulletMax; i++)
	{
		m_pBulletA[i] = nullptr;
	}
	m_Position.y = 24 * 2.5;
	ShotGoFlag = false;
	ShotRadyFlag = false;
	OnOff = true;
	Cnt = 0;
	deleteflg = false;
	LeftState = enCharaState::Living;
	RightState = enCharaState::Living;
	LeftLife = 300;
	RightLife = 300;
	damageRight = false;
	damageLeft=false;
}

void CCannonA::LeftLifedead()
{
	LeftLife = 0;

}

void CCannonA::RightLifedead()
{
	RightLife = 0;

}
