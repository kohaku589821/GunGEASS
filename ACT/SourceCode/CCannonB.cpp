#include "CCannonB.h"
#include "CSoundManager.h"


CCannonB::CCannonB()
	: BulletFrameSize()
	, BulletMainFrameSize()
	, ShotGoFlag(false)
	, ShotRadyFlag(false)
	, Life	(400)
	, OnOff(true)
	, ShotCnt()
	, BulletMainLeft()
	, BulletMainRight()
	, Cover			()
	, Covercnt		()
	, ShotOnOff		( false )
	, CoverOn		( false )
	, CoverOff		( false )
	, ShotLEFTRIGHT	()
	, Shotcool		()
	, ExsOff		(false)
	, ShotnullCnt	(0)
	, damageflag(false)
{
	for (int i = 0; i < 4; i++)
	{
		ExsCnt[i] = 33;
		Exsflag[i] = false;
		Exspos[i] = VECTOR2{ 0,0 };
	}

	for (int i = 0; i < BulletMax;i++)
	{
		m_pBulletB[i] = nullptr;
	}
	m_Position = { WND_W / 2 - (46 * 2.5) / 2,26 * 2.5 };
}

CCannonB::~CCannonB()
{
	for (int i = 0; i < BulletMax; i++)
	{
		m_pBulletB[i] = nullptr;
	}
}

void CCannonB::Update()
{

	if (Life <= 0)
	{
		Life = 0;
		State = enCharaState::Dying;
		Exsflag[0] = true;
		Exspos[0] = VECTOR2(WND_W / 2 - (rand() % (65 - 25 + 1) + 25), m_Position.y + 80);
	}
	if (State == enCharaState::Living)
	{
	
		if (OnOff == false)
		{
			if (ShotRadyFlag == false)
			{
				if (ShotGoFlag == false)
				{
					m_Position.y += 4;
					if (m_Position.y > 215)
					{
						m_Position.y = 215;
						ShotRadyFlag = true;
						ShotGoFlag = true;
						CoverOn = true;
						CoverOff = false;
					}
				}

			}
			else if (ShotRadyFlag == true)
			{
				if (CoverOn == false)
				{
					if (ShotGoFlag == false)
					{
						m_Position.y -= 4;

						if (m_Position.y <= 26 * 2.5)
						{
							m_Position.y = 26 * 2.5;
							ShotRadyFlag = false;
							Covercnt = 0;
							OnOff = true;
						}
					}
				}
			}
			if (ShotGoFlag == true)
			{
				if (CoverOn == true)
				{
					if (CoverOff == false)
					{
						Covercnt++;
						if (Covercnt < 60)
						{
							Cover = Covercnt / 7.5;
						}
						else if (Covercnt >= 60)
						{
							Covercnt = 60;
							CoverOn = false;
							ShotCnt = 4 * 60;
							Shotcool = 0;
							ShotLEFTRIGHT = rand() % 2;
						}
					}
					else if (CoverOff == true)
					{
						Covercnt--;
						if (Covercnt > 0)
						{
							Cover = Covercnt / 7.5;
						}
						else if (Covercnt <= 1)
						{
							Covercnt = 0;
							ShotGoFlag = false;
							ShotRadyFlag = true;
							CoverOn = false;
						}
					}

				}
				else if (CoverOn == false)
				{
					ShotCnt--;
					if (ShotCnt <= 0)
					{
						CoverOn = true;
						CoverOff = true;
					}
					if (Shotcool <= 0)
					{
						if (ShotLEFTRIGHT == 0)
						{
							for (int i = 0; i < BulletMax; i++)
							{
								if (m_pBulletB[i] == nullptr)
								{
									CSoundManager::PlaySE(CSoundManager::SE_BossBshot);
									m_pBulletB[i] = new CBossBulletB();
									m_pBulletB[i]->SetImage(m_pImg);
									m_pBulletB[i]->LeftRight(false);
									m_pBulletB[i]->BulletState = CBossBulletB::enState::Living;
									break;
								}
							}
							ShotLEFTRIGHT = 1;
							Shotcool = 30;
						}
						else if (ShotLEFTRIGHT == 1)
						{
							for (int i = 0; i < BulletMax; i++)
							{
								if (m_pBulletB[i] == nullptr)
								{
									CSoundManager::PlaySE(CSoundManager::SE_BossBshot);
									m_pBulletB[i] = new CBossBulletB();
									m_pBulletB[i]->SetImage(m_pImg);
									m_pBulletB[i]->LeftRight(true);
									m_pBulletB[i]->BulletState = CBossBulletB::enState::Living;
									break;
								}
							}
							ShotLEFTRIGHT = 0;
							Shotcool = /*55*/30;
						}
					}
					Shotcool--;


				}
				/*else if (ShotCnt <= 1 * 60)
				{
					Cover = ShotCnt / 7.5 -1 ;
					if (Cover <= -1)
					{
						Cover = 0;
					}
				}

				if (ShotCnt <= 0)
				{
					Cover = 0;
					ShotGoFlag = false;
				}*/
			}
		}

	}
    else if (State == enCharaState::Dying)
	{
		if (m_Position.y <= 26 * 2.5)
		{
			m_Position.y = 26 * 2.5;
		}
		for (int i = 0; i < 4; i++)
		{
			if (Exsflag[i] == true)
			{
				ExsCnt[i]--;
				if (ExsCnt[i] == 21)
				{
					Exsflag[i + 1] = true;
					Exspos[i + 1] = VECTOR2(WND_W/2 -(rand() % (65 - 25 + 1) + 25), m_Position.y + 80);
				}
				if (ExsCnt[i] == 15)
				{
					m_Position.y -= 65;
					if (m_Position.y <= 26 * 2.5)
					{
						m_Position.y = 26 * 2.5;
					}
				}
				if (ExsCnt[3] <= 0)
				{
					ExsOff = true;
					if (m_Position.y <= 26 * 2.5)
					{
						m_Position.y = 26 * 2.5;
					}
				}
			}
		}
		if (ExsOff == true)
		{
			State = enCharaState::Ready;
		}
	}
	else if (State == enCharaState::Ready)
	{
		if (m_Position.y <= 26 * 2.5)
		{
			m_Position.y = 26 * 2.5;
		}
		ShotnullCnt = 0;
		for (int i = 0; i < BulletMax; i++)
		{
			if (m_pBulletB[i] == nullptr)
			{
				ShotnullCnt++;
			}
			else
			{
				break;
			}
		}
		if (ShotnullCnt >= BulletMax)
		{
			State = enCharaState::Dead;
		}
	}
	for (int i = 0; i < BulletMax; i++)
	{
		if (m_pBulletB[i] != nullptr)
		{
			m_pBulletB[i]->Update();
			if (m_pBulletB[i]->BulletState == CBossBulletB::enState::Dead)
			{
				DestroyBullet(i);
			}
		}
	}
}
void CCannonB::Draw(CCamera* pCamera)
{
	if (State != enCharaState::Dead)
	{

	m_pImg->TransAlBlend(
		m_Position.x,	//表示位置x座標.
		m_Position.y,		//表示位置y座標.
		46 * 2.5,							//画像幅
		60 * 2.5,							//画像高さ.
		0,						//元画像x座標.
		315,							//元画像y座標.
		255,
		46,
		60);
	}
	


}
void CCannonB::DrawCover(CCamera* pCamera)
{

	for (int i = 0; i < BulletMax; i++)
	{
		if (m_pBulletB[i] != nullptr)
		{
			m_pBulletB[i]->Draw(pCamera);
		}
	}
	if (State != enCharaState::Dead)
	{
		if (damageflag == true)
		{
			m_pImg->TransAlBlend(
				m_Position.x,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				46 * 2.5,							//画像幅
				60 * 2.5,							//画像高さ.
				Cover * 46,						//元画像x座標.
				521,							//元画像y座標.
				255,
				46,
				60);
			damageflag = false;
		}
		else
		{
			m_pImg->TransAlBlend(
				m_Position.x,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				46 * 2.5,							//画像幅
				60 * 2.5,							//画像高さ.
				Cover * 46,						//元画像x座標.
				255,							//元画像y座標.
				255,
				46,
				60);
		}

	}
	for (int i = 0; i < 4; i++)
	{
		if (Exsflag[i]== true) {
			m_pImg->TransAlBlend(
				Exspos[i].x,	//表示位置x座標.
				Exspos[i].y,		//表示位置y座標.
				90,							//画像幅
				90,							//画像高さ.
				(11 - (ExsCnt[i] / 3))*64,						//元画像x座標.
				128,							//元画像y座標.
				255,
				64,
				64);
		}
	}
}

VECTOR2 CCannonB::GetSize(int i)
{
	if (m_pBulletB[i] != nullptr)
	{
		return m_pBulletB[i]->Getexpansion();
	}
	else
	{
		{ return VECTOR2(0, 0); }
	}
}

VECTOR2 CCannonB::GetBulletPosi(int i)
{
	if (m_pBulletB[i] != nullptr)
	{
		return m_pBulletB[i]->GetPosition();
	}
	else
	{
		return VECTOR2(-32, -32);
	}
}

bool CCannonB::NullBullet()
{
	for (int i = 0; i < BulletMax; i++)
	{
		if (m_pBulletB[i] != nullptr)
		{
			return false;
		}
	}
	return true;

}

void CCannonB::Lifedead()
{
	Life = 0;
	State = enCharaState::Dying;
	Exsflag[0] = true;
	Exspos[0] = VECTOR2(WND_W / 2 - (rand() % (65 - 25 + 1) + 25), m_Position.y + 80);
}
 



