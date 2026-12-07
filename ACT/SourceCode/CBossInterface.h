#pragma once
#include"CImage.h"
#include"CPlayerLife.h"
#include "pBom.h"
#include "Cspecialweapon.h"
#include "CScoreManager.h"
#include "CRankingSave.h"

class CBossInterface
{


public:
	int m_timecnt = 60;
	CBossInterface();
	~CBossInterface();
	//更新関数
	void Update();
	//描画関数
	void Draw();

	//初期化・ハイスコア再読み込み用の関数
	void Initialize();


	//CImageのポインタを受け取る関数
	void SetImage(CImage* m_BossInterfase) { m_pmojiImg3 = m_BossInterfase; }
	void SetImage2(CImage* m_BossInterfase) { m_pPlayerImg = m_BossInterfase; }
	void SetImage3(CImage* m_BossInterfase) { m_Gauge = m_BossInterfase; }
	void SetImage4(CImage* m_BossInterfase) { m_pmojiImg2 = m_BossInterfase; }

	//ライフのポインタを受け取る関数
	void SetPlayerLife(CPlayerLife* pLife) { m_pLife = pLife; }

	void SetPlayerBomb(pBom* bomcnt) { m_pBomb = bomcnt; }

	void SetSpecialpoint(Cspecialweapon* special) { m_pSpecial = special; }

	int GetTime() { return m_timecnt; }

	int GetBomb(){ return currentbomb;}

	//タイムを初期化する関数
	void ResetTime() { m_timecnt = 60; }

private:
	int currentbomb;
	int currentspecial;
	int i;

	CImage* m_pmojiImg3;
	CImage* m_pPlayerImg;
	CImage* m_Gauge;
	CImage* m_pmojiImg2;

	CPlayerLife* m_pLife;
	Cspecialweapon* m_pSpecial;
	pBom* m_pBomb;

	
	int m_losetime;

	int m_HighScore;
};