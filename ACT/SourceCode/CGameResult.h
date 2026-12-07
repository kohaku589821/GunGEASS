#pragma once
#include"CImage.h"
#include "CPlayerLife.h"
#include "Global.h"
#include "CBossInterface.h"
#include "CScoreManager.h"
#include "CRankingSave.h"


class CGameResult
{
public:
	CGameResult();
	~CGameResult();

	//初期化関数
	void ResetResult();

	void Update();
	void Draw();

	void SetImage(CImage* m_pResult) { m_pTItle = m_pResult; }
	void SetImage2(CImage* m_pResult) { m_pmojiImg2 = m_pResult; }
	void SetImage3(CImage* m_pResult) { m_pmojiImg3 = m_pResult; }

	//ライフのポインタを受け取る関数
	void SetPlayerLife(CPlayerLife* m_pResultLife) { m_pLife = m_pResultLife; }

	//タイムを受け取る関数.
	void SetTime(int m_pResultTime) { m_losetime = m_pResultTime; }

	int GetTime(){ return m_losetime; }

	//アイテムを受け取る関数
	void SetBomb(int m_pResultBomb) { currentbomb = m_pResultBomb; }

	int GetBomb() { return currentbomb; }

	//クリアフラグをセットする関数
	void SetClearFlag(bool flag) { m_ClearFlag = flag; }

	//今回ランクインした順位を取得する関数(-1ならランク外)
	int GetNewRankIndex() { return m_RankIndex; }
	
	int GetSumCntSteat() { return m_SumCnt;  }

private:
	int FinalcurrentLife = 0;
	int FinalcurrentBomb = 0;
	int FinalcurrentTime = 0;

private:

	CImage* m_pTItle;
	CImage* m_pmojiImg2;
	CImage* m_pmojiImg3;


	CPlayerLife* m_pLife;
	
	int m_losetime;

	int currentbomb;


private:
	//スコアにボーナス足すまでのカウント
	int m_SumCnt;

private:
	//セーブしたかどうかを管理するフラグ
	bool m_IsRankSaved;

	//ハイスコアを保存しておく変数
	int m_HighScore;
		
	//ゲームクリアしたかどうかのフラグ
	bool m_ClearFlag;

	//今回ランクインした順位
	int m_RankIndex;	//（0:1位, 1 : 2位, 2 : 3位, -1 : ランク外）

};
