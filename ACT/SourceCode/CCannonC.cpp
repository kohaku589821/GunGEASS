#include "CCannonC.h"

CCannonC::CCannonC()
	: LEFTCannon(WND_W/2-46*2.5,39*2.5)
	, RIGHTCannon(WND_W / 2 - 46 * 2.5, 39 * 2.5)
	, EnemyCnt(0)
	, ShotCool(0)
	, LeftLife(40)
	, RightLife(40)
	, EnemySpawner( nullptr )
	, Cover(0)
	, Covercnt(0)
	, OnOff(false)
	, SpawnRedyflag(false)
	, SpawnGoflag(false)
	, CoverOn(false)
	, Coverflag( false)
	, ShotCnt(0)
	, ShotcoolCnt(1)
	, ExsOffRight(false)
	, ExsOffLeft(false)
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
}

CCannonC::~CCannonC()
{
	EnemySpawner = nullptr;
}

void CCannonC::Update()
{

	//EnemySpawner->SetPlayerPos(PlayerPos);

	//EnemySpawner->Update();

	if (LeftState == enCharaState::Living)
	{
		if (LeftLife <= 0)
		{
			Exsflag[1][0] = true;
			Exspos[1][0] = VECTOR2(LEFTCannon.x-15, (LEFTCannon.y - 15.5) + (rand() % (55 - 0 + 1) + 0));
			DeadXLeft = LEFTCannon.x;
			LeftState = enCharaState::Dying;
		}
	}
	if (RightState == enCharaState::Living)
	{
		if (RightLife <= 0)
		{
			Exsflag[0][0] = true;
			Exspos[0][0] = VECTOR2(RIGHTCannon.x - 20, (RIGHTCannon.y - 15.5) + (rand() % (55 - 0 + 1) + 0));
			DeadXRight = RIGHTCannon.x;
			RightState = enCharaState::Dying;
		}
	}

	if (OnOff == true)
	{
		if (SpawnRedyflag == false)
		{
			if (Coverflag == true)
			{
				if (SpawnGoflag == false)
				{
					Covercnt++;
					if (Covercnt < 30)
					{
						Cover = Covercnt / 3.75;
					}
					else if (Covercnt >= 30)
					{
						SpawnRedyflag = true;

					}
				}
				else
				{
					Covercnt--;
					if (Covercnt > 0)
					{
						Cover = Covercnt / 3.75;
					}
					else if (Covercnt <= 0)
					{
						Cover = 0;
						Coverflag = false;
					}
				}
			}
			else
			{
				if (SpawnGoflag == false)
				{
					if (LeftState == enCharaState::Living)
					{
						LEFTCannon.x -= 4;
						if (LEFTCannon.x <= WND_W / 2 - 96 * 2.5)
						{
							LEFTCannon.x = WND_W / 2 - 96 * 2.5;
							Coverflag = true;

						}
					}
					if (RightState == enCharaState::Living)
					{
						RIGHTCannon.x += 4;
						if (RIGHTCannon.x >= WND_W / 2+50*2.5)
						{
							RIGHTCannon.x = WND_W / 2+50 * 2.5;
							Coverflag = true;

						}
					}
				}
				else
				{
					if (LeftState == enCharaState::Living)
					{
						LEFTCannon.x += 4;
						if (LEFTCannon.x >= WND_W / 2 - 46 * 2.5)
						{
							LEFTCannon.x = WND_W / 2 - 46 * 2.5;
							/*OnOff = false;*/
							SpawnGoflag = false;
							OnOff = false;
						}
					}
					if (RightState == enCharaState::Living)
					{
						RIGHTCannon.x -= 4;
						if (RIGHTCannon.x <= WND_W / 2)
						{
							RIGHTCannon.x = WND_W / 2;
							/*OnOff = false;*/
							SpawnGoflag = false;
							OnOff = false;
						}
					}
					ShotcoolCnt = 2;
				}

			}
		}
		else
		{
			if (SpawnGoflag == false)
			{
				if (ShotCool <= 0)
				{
					ShotCool = 0;
					if (LeftState == enCharaState::Living)
					{
						EnemySpawner->EnmeySpawnA(VECTOR2((LEFTCannon.x + 33), (LEFTCannon.y + 50)), 1, 1,10);
					}
					if (RightState == enCharaState::Living)
					{
						EnemySpawner->EnmeySpawnA(VECTOR2((RIGHTCannon.x + 33), (RIGHTCannon.y + 50)), 1, 1, 10);
					}
					
				
					if (ShotcoolCnt <= 0)
					{
					
						SpawnGoflag = true;
						ShotCnt = 64;
						
					}
					else
					{
						ShotcoolCnt--;
						ShotCool = 160;
					}
				}
				ShotCool--;

			}
			else
			{
				ShotCnt--;
				if (ShotCnt <= 0)
				{
					SpawnRedyflag = false;
				}
			}
		}

	}




	if (LeftState == enCharaState::Dying)
	{

		if (DeadXLeft >= WND_W / 2 - 46 * 2.5)
		{
			DeadXLeft = WND_W / 2 - 46 * 2.5;
		}
		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[1][i] == true)
			{
				ExsCnt[1][i]--;
				if (ExsCnt[1][i] == 21)
				{
					Exsflag[1][i + 1] = true;
					Exspos[1][i + 1] = VECTOR2(DeadXLeft - 15, (97.5 - 15.5) + (rand() % (55 - 0 + 1) + 0));
				}
				if (ExsCnt[1][i] == 15)
				{
					DeadXLeft += 30;

					if (DeadXLeft >= WND_W / 2 - 46 * 2.5)
					{
						DeadXLeft = WND_W / 2 - 46 * 2.5;
					}
				}
				if (ExsCnt[1][4] <= 0)
				{
					ExsOffLeft = true;
					if (DeadXLeft >= WND_W / 2 - 46 * 2.5)
					{
						DeadXLeft = WND_W / 2 - 46 * 2.5;
					}
				}
			}
		}
		if (ExsOffLeft == true)
		{
			LeftState = enCharaState::Ready;
		}

	}
	if (RightState == enCharaState::Dying)
	{

		if (DeadXRight <= WND_W / 2 )
		{
			DeadXRight = WND_W / 2;
		}
		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[0][i] == true)
			{
				ExsCnt[0][i]--;
				if (ExsCnt[0][i] == 21)
				{
					Exsflag[0][i + 1] = true;
					Exspos[0][i + 1] = VECTOR2(DeadXRight - 20, (97.5 - 15.5) + (rand() % (55 - 0 + 1) + 0));
				}
				if (ExsCnt[0][i] == 15)
				{
					DeadXRight -= 30;
					if (DeadXRight <= WND_W / 2)
					{
						DeadXRight = WND_W / 2;
					}
				}
				if (ExsCnt[0][4] <= 0)
				{
					ExsOffRight = true;
					if (DeadXRight <= WND_W / 2)
					{
						DeadXRight = WND_W / 2;
					}
				}
			}
		}
		if (ExsOffRight == true)
		{
			RightState = enCharaState::Ready;
		}
	}
}


void CCannonC::Draw(CCamera* pCamera)
{

	if (LeftState == enCharaState::Dying)
	{
		m_pImg->TransAlBlend(
			DeadXLeft,	//表示位置x座標.
			LEFTCannon.y,		//表示位置y座標.
			46 * 2.5,							//画像幅
			55 * 2.5,							//画像高さ.
			0,						//元画像x座標.
			465,							//元画像y座標.
			255,
			46,
			55);
		m_pImg->TransAlBlend(
			DeadXLeft,	//表示位置x座標.
			LEFTCannon.y,		//表示位置y座標.
			46 * 2.5,							//画像幅
			55 * 2.5,							//画像高さ.
			Cover * 46,						//元画像x座標.
			410,							//元画像y座標.
			255,
			46,
			55);

		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[1][i] == true) {
				m_pImg->TransAlBlend(
					Exspos[1][i].x,	//表示位置x座標.
					Exspos[1][i].y,		//表示位置y座標.
					130,							//画像幅
					130,							//画像高さ.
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
			DeadXRight,	//表示位置x座標.
			RIGHTCannon.y,		//表示位置y座標.
			46 * 2.5,							//画像幅
			55 * 2.5,							//画像高さ.
			0,						//元画像x座標.
			465,							//元画像y座標.
			255,
			46,
			55);
		m_pImg->TransAlBlend(
			DeadXRight,	//表示位置x座標.
			RIGHTCannon.y,		//表示位置y座標.
			46 * 2.5,							//画像幅
			55 * 2.5,							//画像高さ.
			Cover * 46,						//元画像x座標.
			410,							//元画像y座標.
			255,
			46,
			55);

		for (int i = 0; i < 5; i++)
		{
			if (Exsflag[0][i] == true) {
				m_pImg->TransAlBlend(
					Exspos[0][i].x,	//表示位置x座標.
					Exspos[0][i].y,		//表示位置y座標.
					130,							//画像幅
					130,							//画像高さ.
					(11 - (ExsCnt[0][i] / 3)) * 64,						//元画像x座標.
					128,							//元画像y座標.
					255,
					64,
					64);
			}

		}
	}
	if (LeftState == enCharaState::Living)
	{
		m_pImg->TransAlBlend(
			LEFTCannon.x,	//表示位置x座標.
			LEFTCannon.y,		//表示位置y座標.
			46 * 2.5,							//画像幅
			55 * 2.5,							//画像高さ.
			0,						//元画像x座標.
			465,							//元画像y座標.
			255,
			46,
			55);
	}
	

	if (RightState == enCharaState::Living)
	{
		m_pImg->TransAlBlend(
			RIGHTCannon.x,	//表示位置x座標.
			RIGHTCannon.y,		//表示位置y座標.
			46 * 2.5,							//画像幅
			55 * 2.5,							//画像高さ.
			0,						//元画像x座標.
			465,							//元画像y座標.
			255,
			46,
			55);
	}

}

void CCannonC::DrawCover(CCamera* pCamera)
{
	if (LeftState == enCharaState::Living)
	{
		if (damageLeft == true)
		{
			m_pImg->TransAlBlend(
				LEFTCannon.x,	//表示位置x座標.
				LEFTCannon.y,		//表示位置y座標.
				46 * 2.5,							//画像幅
				55 * 2.5,							//画像高さ.
				Cover * 46,						//元画像x座標.
				526,							//元画像y座標.
				255,
				46,
				55);
			damageLeft = false;
		}
		else
		{
			m_pImg->TransAlBlend(
				LEFTCannon.x,	//表示位置x座標.
				LEFTCannon.y,		//表示位置y座標.
				46 * 2.5,							//画像幅
				55 * 2.5,							//画像高さ.
				Cover * 46,						//元画像x座標.
				410,							//元画像y座標.
				255,
				46,
				55);
		}
		
	}

	if (RightState == enCharaState::Living)
	{
		if (damageRight == true)
		{
			m_pImg->TransAlBlend(
				RIGHTCannon.x,	//表示位置x座標.
				RIGHTCannon.y,		//表示位置y座標.
				46 * 2.5,							//画像幅
				55 * 2.5,							//画像高さ.
				Cover * 46,						//元画像x座標.
				526,							//元画像y座標.
				255,
				46,
				55);
			damageRight = false;
		}
		else
		{
			m_pImg->TransAlBlend(
				RIGHTCannon.x,	//表示位置x座標.
				RIGHTCannon.y,		//表示位置y座標.
				46 * 2.5,							//画像幅
				55 * 2.5,							//画像高さ.
				Cover * 46,						//元画像x座標.
				410,							//元画像y座標.
				255,
				46,
				55);
		}
		
	}
}

void CCannonC::LeftUpdate()
{
	
	
}

void CCannonC::RightUpdate()
{

	//if (RightState = enCharaState::Living)
	//{
	//	if (OnOff == true)
	//	{
	//		if (SpawnRedyflag == false)
	//		{
	//			if (Coverflag == true)
	//			{
	//				if (SpawnGoflag == false)
	//				{
	//					Covercnt++;
	//					if (Covercnt < 30)
	//					{
	//						Cover = Covercnt / 3.75;
	//					}
	//					else if (Covercnt >= 30)
	//					{
	//						SpawnRedyflag = true;

	//					}
	//				}
	//				else
	//				{
	//					Covercnt--;
	//					if (Covercnt > 0)
	//					{
	//						Cover = Covercnt / 3.75;
	//					}
	//					else if (Covercnt <= 0)
	//					{
	//						Cover = 0;
	//						Coverflag = false;
	//					}
	//				}
	//			}
	//			else
	//			{
	//				if (SpawnGoflag == false)
	//				{
	//					RIGHTCannon.x += 4;
	//					if (RIGHTCannon.x >= WND_W / 2+50*2.5)
	//					{
	//						RIGHTCannon.x = WND_W / 2+50 * 2.5;
	//						Coverflag = true;

	//					}
	//				}
	//				else
	//				{
	//					RIGHTCannon.x -= 4;
	//					if (RIGHTCannon.x <= WND_W / 2)
	//					{
	//						RIGHTCannon.x = WND_W / 2;
	//						/*OnOff = false;*/
	//						SpawnGoflag = false;

	//					}
	//				}

	//			}
	//		}
	//		else
	//		{
	//			if (ShotCool <= 0)
	//			{
	//				EnemySpawner->EnmeySpawnA(VECTOR2((RIGHTCannon.x + 33), (RIGHTCannon.y + 50)), 1, 3);
	//				SpawnGoflag = true;
	//				SpawnRedyflag = false;

	//			}
	//		}

	//	}

	//}
}

void CCannonC::EnemySetup()
{
}

void CCannonC::Initialize()
{
	LEFTCannon = VECTOR2(WND_W / 2 - 46 * 2.5, 39 * 2.5);
	RIGHTCannon = VECTOR2(WND_W / 2, 39 * 2.5);
	EnemyCnt = 0;
	ShotCool = 0;
	LeftLife = 300;
	RightLife = 300;
	Cover = 0;
	Covercnt = 0;
	OnOff = false;
	SpawnRedyflag = false;
	SpawnGoflag = false;
	CoverOn = false;
	Coverflag = false;
	ShotCnt = 0;
	LeftState = enCharaState::Living;
	RightState = enCharaState::Living;
}

void CCannonC::DeadExsEnemy()
{
	EnemySpawner->DeadExsEnemy();
}
void CCannonC::LeftLifedead()
{
	LeftLife = 0;

}

void CCannonC::RightLifedead()
{
	RightLife = 0;

}
