#include "CItemEnemy.h"

CItemEnemy::CItemEnemy()
	:	m_rdycnt	(1)
	,	m_Moveflag	(true)
	,	m_boundcnt	(0)
	,	m_State		(enCharaState::Ready)
	,	ExpAnimCnt	(0)
	,	m_Item		()
	,	time		()
	,	m_ItemEScore()
	, Itemflag( false )
{
	ExpAnimCnt = 0;
	m_Position = VECTOR2(-38, 64);
	m_rdycnt = 1;
	m_boundcnt = 0;
	m_State	= enCharaState::Ready;
	m_Item.ItemPos = m_Position;
	m_Item.ItemState = enCharaState::Ready;
}

CItemEnemy::~CItemEnemy()
{

}

void CItemEnemy::InitializeItemEnemy()
{
	m_Position	= VECTOR2(-38, 64);
	m_rdycnt	= 1;
	m_boundcnt  = 0;
	m_State		= enCharaState::Ready;
	m_Moveflag  = true;
	ExpAnimCnt = 0;	
	m_Item.ItemPos = m_Position;
	m_Item.ItemState = enCharaState::Ready;
	Itemflag = false;
	time = 0;
}

void CItemEnemy::Update()
{
	if (Itemflag == true)
	{
		time++;
		//5秒経過で出現.
		if (time == 60 * 1)
		{
			m_State = enCharaState::Living;
		}

		//生存している.
		if (m_State == enCharaState::Living)
		{
			//右移動.
			if (m_Moveflag == true)
			{
				m_Position.x += 3.5;
			}
			//左移動.
			else if (m_Moveflag == false)
			{
				m_Position.x -= 3.5;
			}
			//バウンド回数が4回未満なら.
			if (m_boundcnt < 4)
			{
				//右移動中.
				if (m_Moveflag == true)
				{
					//右画面到達したら.
					if (m_Position.x > WND_W - 334)
					{
						//左移動へ.
						m_Moveflag = false;
						//カウント1増加.
						m_boundcnt += 1;
					}
				}
				//左移動中.
				else if (m_Moveflag == false)
				{
					//左画面到達したら.
					if (m_Position.x < 294)
					{
						//右移動へ.
						m_Moveflag = true;
						//カウント1増加.
						m_boundcnt += 1;
					}
				}
			}

		}
		//死亡している.
		if (m_State == enCharaState::Dying)
		{

			++ExpAnimCnt;
			//アニメーション終了したら.
			if (ExpAnimCnt > 11 * 3)
			{
				m_State = enCharaState::Dead;	//死亡状態へ.
			}
		}

		//アイテムを落とす.
		if (m_Item.ItemState == enCharaState::itemLiving)
		{
			//アイテムを下に移動.
			m_Item.ItemPos.y += 2.0f;
		}
	}

}

void CItemEnemy::Draw(CCamera* pCamera)
{
	//アイテムが出現している.
	if (m_Item.ItemState == enCharaState::itemLiving)
	{
		m_pImg->TransBlt(
			m_Item.ItemPos.x,		//表示位置x座標.
			m_Item.ItemPos.y,		//表示位置y座標.
			32,						//画像幅
			32,						//画像高さ.
			160,					//元画像x座標.
			0);						//元画像y座標.
	}

	//生存している.
	if (m_State == enCharaState::Living)
	{
		m_pImg->TransBlt(
			m_Position.x,		//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			38,					//画像幅
			38,					//画像高さ.
			0,					//元画像x座標.
			0);					//元画像y座標.
	}
	//死亡している.
	else if (m_State == enCharaState::Dying)
	{
		m_pImg->TransAlBlend(
			m_Position.x -3,				//表示位置x座標.
			m_Position.y - 3,				//表示位置y座標.
			38,								//表示幅拡大率.
			38,								//表示高さ拡大率.
			(ExpAnimCnt / 3) * 64, 128,		//元画像x座標:13で割った余りを出す(0～12を繰り返す).
			255,							//アルファ値.
			64,								//画像幅
			64);							//画像高さ.
	}

}

void CItemEnemy::GetItemEnemyHit()
{
	CSoundManager::PlaySE(CSoundManager::SE_Eexplosion);
	m_State = enCharaState::Dying;	//死亡状態へ.
	m_Item.ItemState = enCharaState::itemLiving;	//アイテムを出現させる.
	m_Item.ItemPos = m_Position;	//アイテムの位置をエネミーの位置に合わせる.
}

void CItemEnemy::ItemHit()
{
	CSoundManager::PlaySE(CSoundManager::SE_Getitem);
	m_Item.ItemState = enCharaState::itemDead;	//アイテム消滅.
	m_ItemEScore += 200;
}
