#pragma once
#include"CImage.h"
#include"CPlayerLife.h"
#include "pBom.h"
#include "Cspecialweapon.h"
#include "CScoreManager.h"
#include "CRankingSave.h"


class CGameInterface
{


public:
	CGameInterface();
	~CGameInterface();

	//更新関数
	void Update();
	//描画関数
	void Draw();

	//初期化・ハイスコア再読み込み用の関数
	void Initialize();

	//CImageのポインタを受け取る関数
	void SetImage(CImage* m_Interfase) { m_pmojiImg3 = m_Interfase; }
	void SetImage2(CImage* m_ItemInterfase) { m_pPlayerImg = m_ItemInterfase; }
	void SetImage3(CImage* m_ItemInterfase) { m_Gauge = m_ItemInterfase; }

	//ライフのポインタを受け取る関数
	void SetPlayerLife(CPlayerLife* pLife) { m_pLife = pLife; }

	void SetPlayerBomb(pBom* bomcnt) { m_pBomb = bomcnt; }

	void SetSpecialpoint(Cspecialweapon* special) { m_pSpecial = special; }

private:
	int currentbomb;
	int currentspecial;
	int i;
	CImage* m_pmojiImg3;
	CImage* m_pPlayerImg;
	CImage* m_Gauge;

	CPlayerLife*	m_pLife;
	Cspecialweapon* m_pSpecial;
	pBom*			m_pBomb;

	int m_HighScore;
};