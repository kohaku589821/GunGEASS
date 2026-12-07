#pragma once
#include "CCharacter.h"		//キャラクタークラス.
#include "Global.h"			//グローバルクラス.	
#include "CSoundManager.h"	//サウンドマネージャークラス.

/******************************
**	アイテムエネミークラス.
***/

class CItemEnemy
	: public CCharacter	//キャラクタークラスを継承.
{
public:
	struct enItem
	{
		VECTOR2 ItemPos;
		int		ItemState;
	};
	enum enCharaState
	{
		Ready = 0,//	準備完了.
		Living,			//生存中.
		Dying,			//死亡中.
		Dead,			//死んだ.
		itemLiving,	//アイテム生きてる.
		itemDead,		//アイテム死んでる.
	};
	
	CItemEnemy();
	~CItemEnemy();

	VECTOR2 GetItemEnemyPosi() { return m_Position; }

	VECTOR2 GetItemPos() { return m_Item.ItemPos; }

	int GetItemState() { return m_Item.ItemState; }

	int  GetItemEnemyState() { return m_State; }
	void InitializeItemEnemy();
	void Update() override;
	void Draw(CCamera* pCamera) override;
	void GetItemEnemyHit();
	void ItemHit();

	void BoolItem() { Itemflag = true; }
private:
	int		m_ItemEScore;
	int		ExpAnimCnt;
	int		m_State;	//エネミーの状態管理用変数.	
	float	m_rdycnt;	//準備完了カウント.
	bool	m_Moveflag;	//移動フラグ.
	float	m_boundcnt; //バウンドカウント.
	int		time;
	enItem m_Item;
	
	bool Itemflag;
};

