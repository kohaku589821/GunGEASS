#pragma once
#include "CImage.h"
#include "CRankingSave.h"

class CRanking
{
public:

	static const int RANK_MAX = 3; //ランキングの最大数の定数宣言

	CRanking();
	~CRanking();


	//更新関数
	void Update();
	//描画関数
	void Draw();

	//描画関数
	void Draw2();

	void SetImage (CImage* m_pRanking) { m_pTItle = m_pRanking; }
	void SetImage2(CImage* m_pRanking) { m_pmojiImg= m_pRanking; }
	void SetImage3(CImage* m_pRanking) { m_pmojiImg2 = m_pRanking; }
	void SetImage4(CImage* m_pRanking) { m_pmojiImg3 = m_pRanking; }

	//セーブデータへアクセスする関数.
	int GetScore(int rankIndex);

	//初期化・ハイスコア再読み込み用の関数
	void Initialize();

	//新記録のランクをセットする関数
	void SetNewRecordIndex(int index) { m_NewRankIndex = index; }

private:
	CRankingSave m_saveData;	//セーブ管理クラスのインスタンス

private:
	CImage* m_pTItle;
	CImage* m_pmojiImg;
	CImage* m_pmojiImg2;
	CImage* m_pmojiImg3;

private:
	int m_HighScore;
	int m_SecondScore;
	int m_ThirdScore;

	//今回の新記録の順位
	int m_NewRankIndex;		//(0:1位, 1:2位, 2:3位, -1:なし)

	bool FadeNow;		//フェードなうフラグ
	int Newalppoint;	//　NEWのα値
		
};
