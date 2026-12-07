#include "CBoss.h"
#include "CSoundManager.h"


CBoss::CBoss()
	:CannonB(nullptr)
	, CannonA(nullptr)
	, CannonC(nullptr)
	, PlayPos()
	, ImgB(nullptr)
	, HP(nullptr)
	, Bosslife(1000)
	, cannonBlife(300)
	, cannonAlife(200)
	, cannonCLeftlife(200)
	, cannonCRightlife(200)
	, cannonClife(200)
	, Enemyspawner(nullptr)
	, blackflag(false)
	, BlackAlpha(255)
	, BossAtackPattern(BossAtack::Done)
	, BossAtackPatternA(BossAtack::Done)
	, Atackflag(false)
	, Atack1(BossAtack::Done)
	, Atack2(BossAtack::Done)
	, Probability(0)
	, AtackCool(500)
	, patternAtack(0)
	, specialkeep(0)
	, AtackCnt(0)
	, AtackACnt(0)
	, cannonALeftlife(40)
	, cannonARightlife(40)
{
	for (int i = 0; i < 7; i++)
	{
		ExsCnt[i]  =36;
		Exsflag[i] = false;
		Exspos[i] = VECTOR2{ 0,0 };
	}
	for (int i = 0; i < 5; i++)
	{
		CannonExsSe[i] = false;
	}
	m_Position = { WND_W / 2 - (186 * 2.5) / 2, -140 * 2.5 };
}

CBoss::~CBoss()
{
	CannonB = nullptr;
	CannonA = nullptr;
	CannonC = nullptr;
	Enemyspawner = nullptr;
}

void CBoss::Initialize()
{
	for (int i = 0; i < 5; i++)
	{
		CannonExsSe[i] = false;
	}
	Bosslife = 1000;
	CannonB = new CCannonB();
	CannonB->SetImage(ImgB);
	CannonC->Initialize();
	CannonA->Initialize();
	cannonBlife = 400;
	cannonCLeftlife = 300;
	cannonCRightlife = 300;
	BlackAlpha = 255;
	m_Position = VECTOR2(WND_W / 2 - (186 * 2.5) / 2, -140 * 2.5);
	status = enCharaState::Ready;
	Atackflag = false;
	blackflag = false;
	AtackACnt = 0;

	Probability = 0;
	AtackCool=500;
	patternAtack = 0;
	specialkeep = 0;
	AtackCnt=0;
	
	cannonALeftlife = 300;
	cannonARightlife= 300;

	for (int i = 0; i < 7; i++)
	{
		ExsCnt[i] = 36;
		Exsflag[i] = false;
		Exspos[i] = VECTOR2{ 0,0 };
	}
}

void CBoss::Update()
{


	if (status == enCharaState::Living)
	{
		
		//if (CannonB->State==CCannonB::enCharaState::Living)
		//{
		//	CannonB->ONOF();
		//}
	
		if (Atackflag == false)
		{

			if (Bosslife >=400)
			{
				RndAtackA(2);

			/*	RndAtackA(2);*/
			}
			else
			{	
				RndAtackA(3);
			}
			/*CannonC->OnOffflag();*/
			//if (CannonB != nullptr)
			//{
			//	CannonB->ONOF();
			//	patternAtack = BossAtack::AtackB;
			//	AtackACnt--;
			//}
		/*	CannonA->OnOff = false;*/
			AtackCool = 480;
			Atackflag = true;
		}
		else
		{
			AtackCool--;
			if (AtackCool <= 0)
			{
				AtackCool = 0;
				Atackflag = false;
			}
		}
		//else
		//{
		//	if (CannonB != nullptr)
		//	{
		//		/*	CannonB->Update();*/
		//		if (CannonB->OnOff == true)
		//		{
		//			if (CannonB->NullBullet())
		//			{
		//				DestroycannonB();
		//			}
		//		}
		//	}
		//}
	
		if (CannonB != nullptr)
		{
			CannonB->Update();
			if (CannonB->State == enCharaState::Dead)
			{
				if (CannonB->NullBullet())
				{

					DestroycannonB();
				}
			}
		}

		
	
		CannonA->Update();

		/*if (CannonA != nullptr)
		{

			if (CannonA->OnOff == true)
			{
				DestroycannonA();
			}
		}*/

		/*else{
			if (CannonA != nullptr)
			{
				if (CannonA->OnOff == true)
				{
					DestroycannonA();
				}
			}
		}*/
		CannonC->SpawnerSet(Enemyspawner);
		CannonC->PlayPos(PlayPos);
		CannonC->LeftUpdate();
		CannonC->RightUpdate();
		CannonC->Update();

		if (cannonALeftlife <= 0)
		{
			if (CannonExsSe[0] == false)
			{
				CSoundManager::PlaySE(CSoundManager::SE_BossExs);
				CannonExsSe[0] = true;
			}
		}
		if (cannonARightlife <= 0)
		{
			if (CannonExsSe[1] == false)
			{
				CSoundManager::PlaySE(CSoundManager::SE_BossExs);
				CannonExsSe[1] = true;
			}
		}
		if (cannonBlife <= 0)
		{
			if (CannonExsSe[2] == false)
			{
				CSoundManager::PlaySE(CSoundManager::SE_BossExs);
				CannonExsSe[2] = true;
			}
		}
		if (cannonCLeftlife <= 0)
		{
			if (CannonExsSe[3] == false)
			{
				CSoundManager::PlaySE(CSoundManager::SE_BossExs);
				CannonExsSe[3] = true;
			}
		}
		if (cannonCRightlife <= 0)
		{
			if (CannonExsSe[4] == false)
			{
				CSoundManager::PlaySE(CSoundManager::SE_BossExs);
				CannonExsSe[4] = true;
			}
		}

		if (Bosslife <= 0)
		{
			Bosslife = 0;
			status = enCharaState::Dying;
			Exsflag[0] = true;
			Exspos[0] = VECTOR2((rand() % (512 - (362) + 1) + 362), rand() % (120 - 0 + 1) + 0);
			CSoundManager::PlaySE(CSoundManager::SE_BossExs);

			CannonC->DeadExsEnemy();

			if (CannonC->LeftState==enCharaState::Living)
			{
				CannonC->LeftLifedead();
			}
			if (CannonC->RightState == enCharaState::Living)
			{
				CannonC->RightLifedead();
			}

			if (CannonA->LeftState == enCharaState::Living)
			{
				CannonA->LeftLifedead();
			}
			if (CannonA->RightState == enCharaState::Living)
			{
				CannonA->RightLifedead();
			}
			if (CannonB != nullptr)
			{
				if (CannonB->State == enCharaState::Living)
				{
					CannonB->Lifedead();
				}
			}

		}
	}
	else if (status == enCharaState::Ready)
	{
		if (blackflag == false)
		{
			m_Position.y += 3;
			if (m_Position.y >= -26 * 2.5)
			{
				m_Position.y = -26 * 2.5;
				blackflag = true;
			}
		}
		else if (blackflag == true)
		{
			BlackAlpha-=15;
			if (BlackAlpha <= 0)
			{
				BlackAlpha = 0;
				status = enCharaState::Living;
			}
		}
	}
	else if (status == enCharaState::Dying)
	{
		if (CannonB != nullptr)
		{
			CannonA->Update();
			CannonB->Update();
			CannonC->Update();
			if (CannonB->State == enCharaState::Dead)
			{
				if (CannonB->NullBullet())
				{

					DestroycannonB();
					status = enCharaState::Dead;
				}
			}
		}
		for (int i = 0; i < 7; i++)
		{
			if (Exsflag[i] == true)
			{
				ExsCnt[i]--;
				if (ExsCnt[6] <= 21)
				{
					status = enCharaState::Exs;

				}
				else if (ExsCnt[i] == 21)
				{
					if (Exsflag[5] == true)
					{
						Exsflag[6] = true;
						Exspos[6] = VECTOR2(m_Position.x, -70);
						CSoundManager::PlaySE(CSoundManager::SE_BosslastExs);
					}
					else
					{
						Exsflag[i + 1] = true;
						Exspos[i + 1] = VECTOR2((rand() % (512 - (362) + 1) + 362), rand() % (120 - 0 + 1) + 0);
						if (i % 2 == 0)
						{
							CSoundManager::PlaySE(CSoundManager::SE_BossExs);
						}
					}
					
				}
				   
			}
		}

		
	}
	else if (status == enCharaState::Exs)
	{
		for (int i = 0; i < 7; i++)
		{
			if (Exsflag[i] == true)
			{
				ExsCnt[i]--;
				if (ExsCnt[6] <= 0)
				{
					status = enCharaState::Dead;

				}
			}
		}
	}
	else if (status == enCharaState::Dead)
	{
		if (CannonB != nullptr)
		{
			CannonA->Update();
			CannonB->Update();
			CannonC->Update();
			if (CannonB->State == enCharaState::Dead)
			{
				if (CannonB->NullBullet())
				{

					DestroycannonB();
				
				}
			}
		}
	}
}

void CBoss::Draw(CCamera* pCamera)
{
	m_FrameSplit.w	=	186;
	m_FrameSplit.h =	134;


	if (status != enCharaState::Dead)
	{
		if (status != enCharaState::Exs)
		{
			if (status != enCharaState::Ready)
			{
				CannonC->Draw(pCamera);

			}

			m_pImg->TransAlBlend(
				m_Position.x,	//表示位置x座標.
				m_Position.y,		//表示位置y座標.
				m_FrameSplit.w * 2.5,							//画像幅
				m_FrameSplit.h * 2.5,							//画像高さ.
				0,						//元画像x座標.
				0,							//元画像y座標.
				255,
				186,
				134);
		}

	
		
	}

	
}

void CBoss::DrawCover(CCamera* pCamera)
{
	if (status != enCharaState::Dead)
	{

		if (status != enCharaState::Ready)
		{
			if (status != enCharaState::Exs)
			{
				if (CannonA != nullptr)
				{
					CannonA->Draw(pCamera);
				}
				if (CannonB->State != enCharaState::Dead)
				{
					if (CannonB != nullptr)
					{
						CannonB->Draw(pCamera);
						CannonB->DrawCover(pCamera);
					}
				}

				CannonC->DrawCover(pCamera);


				m_pImg->TransAlBlend(
					m_Position.x,	//表示位置x座標.
					m_Position.y,		//表示位置y座標.
					m_FrameSplit.w * 2.5,							//画像幅
					m_FrameSplit.h * 2.5,							//画像高さ.
					186,						//元画像x座標.
					0,							//元画像y座標.
					255,
					186,
					134);

			}
			
	
		}
	}

	if (status == enCharaState::Ready)
	{
		m_pImg->TransAlBlend(
			m_Position.x,	//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			m_FrameSplit.w * 2.5,							//画像幅
			m_FrameSplit.h * 2.5,							//画像高さ.
			372,						//元画像x座標.
			0,							//元画像y座標.
			BlackAlpha,
			186,
			134);
	}
	if (status != enCharaState::Dead)
	{
		for (int i = 0; i < 7; i++)
		{
			if (Exsflag[i] == true) {
				if (i == 6)
				{
					ImgB->TransAlBlend(
						Exspos[i].x,	//表示位置x座標.
						Exspos[i].y,		//表示位置y座標.
						500,							//画像幅
						500,							//画像高さ.
						(11 - (ExsCnt[i] / 3)) * 64,						//元画像x座標.
						128,							//元画像y座標.
						255,
						64,
						64);
				}
				else
				{
					ImgB->TransAlBlend(
						Exspos[i].x,	//表示位置x座標.
						Exspos[i].y,		//表示位置y座標.
						160,							//画像幅
						160,							//画像高さ.
						(11 - (ExsCnt[i] / 3)) * 64,						//元画像x座標.
						128,							//元画像y座標.
						255,
						64,
						64);
				}

			}
		}
	}

}

void CBoss::cannonACreat()
{
	if (CannonA == nullptr)
	{
		CannonA = new CCannonA();
		CannonA->SetImage(ImgB);

	}

}

bool CBoss::CannnonBflag()
{
	if (CannonB != nullptr)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool CBoss::CannnonAflag()
{
	if (CannonA != nullptr)
	{
		return true;
	}
	else
	{
		return false;
	}

}



void CBoss::CannonCCreat()
{
	if (CannonC == nullptr)
	{
		CannonC = new CCannonC();
		CannonC->SetImage(ImgB);
		CannonC->SpawnerSet(Enemyspawner);
	}


}

void CBoss::RndAtackA(int random)
{
	if (AtackACnt <= 0&& random ==3)
	{
		Probability = 3;
	}
	else
	{
		Probability = rand() % random + 1;
	}
	if (Probability == 1)
	{
		if (cannonClife > 0)
		{
			if ( patternAtack == BossAtack::AtackC)
			{
				AtackCnt += 1;
			}
			else
			{
				AtackCnt = 0;
				patternAtack = BossAtack::AtackC;
			}
			if (CannonB->State == enCharaState::Living)
			{
				if (AtackCnt <= 1)
				{
					CannonC->OnOffflag();
					AtackACnt--;
				}
				else
				{
					if (cannonBlife > 0)
					{
						if (CannonB != nullptr)
						{
							CannonB->ONOF();
							patternAtack = BossAtack::AtackB;
							AtackACnt--;
						}
					}
				}
			}
			else
			{
				CannonC->OnOffflag();
				patternAtack = BossAtack::AtackC;
				AtackACnt--;
			}
		
		
			
		}
		

	}
	else if (Probability == 2)
	{
		if (cannonBlife > 0)
		{
			if (cannonBlife > 0)
			{
				if (patternAtack == BossAtack::AtackB)
				{
					AtackCnt += 1;
				}
				else
				{
					AtackCnt = 0;
					patternAtack == BossAtack::AtackB;
				}

				if (CannonC->LeftState == enCharaState::Living || CannonC->RightState == enCharaState::Living)
				{
					if (AtackCnt <= 1)
					{
						if (CannonB != nullptr)
						{
							CannonB->ONOF();
							patternAtack = BossAtack::AtackB;
							AtackACnt--;
						}
					}
					else
					{
						CannonC->OnOffflag();
						patternAtack = BossAtack::AtackC;
						AtackACnt--;
					}
				}

			}
			
		}
	}
	if (Probability == 3)
	{
		if (AtackACnt <= 0)
		{
			if (cannonAlife >0)
			{
				RndAtackA(2);
				CannonA->OnOff = false;
				AtackACnt = 3;
			}
			else
			{
				RndAtackA(2);
			}
		}
		else
		{
			RndAtackA(2);
		}

		
	}

}

void CBoss::HPDraw(CCamera* pCamera)
{
	if (status!=enCharaState::Ready)
	{
		if (status != enCharaState::Dead)
		{
			if (status != enCharaState::Exs)
			{
				HP->TransAlBlend(
					262,	//表示位置x座標.
					30,		//表示位置y座標.
					500,				//画像幅
					20,				//画像高さ.
					0,						//元画像x座標.
					590,							//元画像y座標.
					210,
					2,
					2);
				HP->TransAlBlend(
					262,	//表示位置x座標.
					30,		//表示位置y座標.
					Bosslife / 2,				//画像幅
					20,				//画像高さ.
					0,						//元画像x座標.
					598,							//元画像y座標.
					210,
					2,
					2);
				HP->TransAlBlend(
					262,	//表示位置x座標.
					30,		//表示位置y座標.
					500,				//画像幅
					20,				//画像高さ.
					600,						//元画像x座標.
					560,							//元画像y座標.
					230,
					200,
					40);
			}
		}
	}
	
}

void CBoss::DawnCannonBLife(float Dawn)
{

	if (cannonBlife > 0)
	{
		if (CannonB != nullptr)
		{
			cannonBlife -= Dawn;
			CannonB->DawnHp(Dawn);
		}
	}
}

void CBoss::DawnCannonARightLife(float Dawn)
{
	if (cannonARightlife > 0)
	{
		cannonARightlife -= Dawn;
		CannonA->RightDawnHp(Dawn);
	}
}

void CBoss::DawnCannonALeftLife(float Dawn)
{
	if (cannonALeftlife > 0)
	{
		cannonALeftlife -= Dawn;
		CannonA->LeftDawnHp(Dawn);
	}
}

void CBoss::DawnCannonCRightLife(float Dawn)
{
	if (cannonCRightlife > 0)
	{
		cannonCRightlife -= Dawn;
		CannonC->RightDawnHp(Dawn);
	}
}

void CBoss::DawnCannonCLeftLife(float Dawn)
{
	if (cannonCLeftlife > 0)
	{
		cannonCLeftlife -= Dawn;
		CannonC->LeftDawnHp(Dawn); 

	}
}
void CBoss::BossTimeDead()
{
	status = enCharaState::Dying;
	Exsflag[0] = true;
	Exspos[0] = VECTOR2((rand() % (512 - (362) + 1) + 362), rand() % (120 - 0 + 1) + 0);

	CannonC->DeadExsEnemy();

	if (CannonC->LeftState == enCharaState::Living)
	{
		CannonC->LeftLifedead();
	}
	if (CannonC->RightState == enCharaState::Living)
	{
		CannonC->RightLifedead();
	}

	if (CannonA->LeftState == enCharaState::Living)
	{
		CannonA->LeftLifedead();
	}
	if (CannonA->RightState == enCharaState::Living)
	{
		CannonA->RightLifedead();
	}
	if (CannonB != nullptr)
	{
		if (CannonB->State == enCharaState::Living)
		{
			CannonB->Lifedead();
		}
	}
}