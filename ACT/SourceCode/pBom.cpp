#include "pBom.h"
#include "CSoundManager.h"	//サウンドマネージャークラス.

pBom::pBom()
	:p()
	, bombboot(false)
	, Pposisyon()
	, scan(true)
	, esca()
	, sca(80)
	, Eposisyon()
	, bombcnt(4)
	, Big(false)
	, tikatika(false)
	, tikacnt(30)
	, kakudai(20)
	, grace(false)
	, standflag(false)
	, standcnt(20)
	, trans	  (200)
	, plusCnt	(0)
	, Resetsize(false)

{

}

pBom::~pBom()
{
	p = nullptr;

}

void pBom::Update()
{

	Pposisyon = p->GetPosition();	//プレイヤーの位置をもらう
	m_Position = p->GetPosition();
	//m_Position.x = Pposisyon.x;
	//m_Position.y = Pposisyon.y;

	if (p->GetPlayerState() == CPlayer::enCharaState::Living)
	{
		if (p->Getbombhflag() == true)
		{
			if (Resetsize == false)
			{
				sca = 70;
				Resetsize = true;
			}

			if (grace == true)
			{
				if (bombboot == false) {
					if (standflag == false)
					{
						if (Big == false)
						{
							sca += kakudai;
							kakudai += 10;
							if (sca > 200) {
								sca = 500;
								standflag = true;
								standcnt = 20;
								Big = true;
								kakudai = 2;
								trans = 200;

								CSoundManager::PlaySE(CSoundManager::SE_Bomb);
							}

						}
						else if (Big == true)
						{
							trans -= kakudai;
							plusCnt++;
							kakudai += (3 + plusCnt);
							sca -= 10;
							if (trans <= 0)
							{
								sca = 0;
								bombcnt -= 1;
								bombboot = true;
								Big = false;
								Resetsize = false;
								grace = false;
								trans = 200;
							}

						}
					}
					else
					{
						standcnt--;
						if (standcnt <= 0)
						{
							standcnt = 0;
							standflag = false;
						}
					}
					/*if (tikatika == true)
					{
						tikacnt--;
						if (tikacnt <= 0)
						{
							Big = true;
							tikatika = false;
						}
					}*/

				}
			}
			else {
				sca -= 3;
				if (sca <= 0)
				{
					sca = 0;
					grace = true;
				}
			}
			//else {

			//	sca -= 6;
			//	if (sca < 0) {
			//		sca = 0;
			//		Big = false;
			//	}

			//}
			/*m_Position.x -= sca / 2 - 32/2;
			m_Position.y -= sca / 2 - 32/2;*/
			m_Position.x -= (sca / 2) - 32;
			m_Position.y -= (sca / 2) - 32;

			//esca = e->Getsca();

			esca = 32;
			//scan = CIRCLESCAN(m_Position//自分の座標, Eposisyon//エネミーのposition, sca//自分のサイズ, esca//敵のサイズ);//円の当たり判定

		}

		else if (p->Getbombhflag() == false)
		{
			bombboot = false;
			sca = 0;
			Resetsize = false;
			grace = false;
		}
	}
	else
	{
		p->Bombdead();
	}
}
void pBom::Draw(CCamera* pCamera)
{
	m_FrameSplit.w = 64;
	m_FrameSplit.h = 64;

	m_FrameSplit.x = 32 * 6;

	//if (scan == true) {
	//	m_FrameSplit.x = 32 * 6;
	//}
	//else if (scan == false) {
	//	m_FrameSplit.x = 32 * 8;
	//}
	m_FrameSplit.y = 0;

	/*VECTOR2 DispPos = pCamera->CalcToPositionInCamera(&m_Position, &m_FrameSplit);*/



	if (bombboot == false)
	{
		//敵の表示.
		m_pImg->TransAlBlend(
			m_Position.x,			//表示位置x座標.
			m_Position.y,			//表示位置y座標.
			sca,					//拡大率幅.
			sca,					//拡大率高さ.
			512,			//元画像読込開始x座標.
			194,			//元画像読込開始y座標.
			trans,					//α値.
			288,						//表示幅
			288);					//表示高さ
	}
}

void pBom::Bomblife()
{
	bombcnt += 1;
}

bool pBom::CIRCLESCAN(VECTOR2 MyPosisyon, VECTOR2 EnemyPosisyon, float MySize, VECTOR2 Enemysize)
{
#undef min
#undef max
	
	float x = std::max(EnemyPosisyon.x, std::min(MyPosisyon.x + MySize / 2, EnemyPosisyon.x + Enemysize.x));			//最近点x=最大値(矩形x,最小値(円の中心地,矩形の幅)
	float y = std::max(EnemyPosisyon.y, std::min(MyPosisyon.y + MySize / 2, EnemyPosisyon.y + Enemysize.y));			//最近点y=最大値(矩形y,最小値(円の中心地,矩形の高さ)

	//最近点と円の中心の距離
	float dx = (MyPosisyon.x + MySize / 2) - x;
	float dy = (MyPosisyon.y + MySize / 2) - y;

	//距離の二乗
	float range = dx * dx + dy * dy;

	//当たっているかどうか
	if (range < (MySize / 2) * (MySize / 2)) {

		return true;

	}

	return false;
}

void pBom::Initialize()
{
	m_Position = VECTOR2(0, 0);
	bombboot = false;
	scan = true;
	sca = 80;
	bombcnt = 4;
	Big = false;
	tikatika=false;
	tikacnt=30;
	kakudai = 20;
	grace = false;
	standflag=false;
	standcnt = 20;
	trans=200;
	plusCnt = 0;
	Resetsize = false;
}