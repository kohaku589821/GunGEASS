#include "CGameResult.h"

//コンストラクタ
CGameResult::CGameResult()
	:m_pTItle		( nullptr )
	, m_pmojiImg2	( nullptr )
	, m_pmojiImg3	( nullptr )
	, m_pLife		(nullptr)
	, m_losetime	( 0 )
	, currentbomb	( 0 )
	, m_SumCnt		( 0 )
	,m_ClearFlag	( false )

{
//ーー起動時に動かしたいいヤツーー
	m_IsRankSaved = false;

	//変数を作成
	CRankingSave ranking;

	// 作った変数を使ってハイスコアを取り出す.
	m_HighScore = ranking.GetHighScore();

}

//デストラクタ
CGameResult::~CGameResult()
{
}

void CGameResult::ResetResult()
{
	m_SumCnt = 0;
	m_IsRankSaved = false;
	FinalcurrentLife = 0;
	FinalcurrentBomb = 0;
	FinalcurrentTime = 0;

	m_ClearFlag = false;

	m_RankIndex = -1;

	// 最新のハイスコアを読み直す
	CRankingSave ranking;
	m_HighScore = ranking.GetHighScore();



}


void CGameResult::Update()
{
	//スコアにボーナスを足すカウント
	m_SumCnt++;


	if (m_SumCnt == 120 && m_IsRankSaved == false)
	{
		//スコアとボーナスをここで計算して合計スコアを出す
		int BaseScore = CScoreManager::GetInstance()->GetScore();
		int Bonus = FinalcurrentLife + FinalcurrentBomb + FinalcurrentTime;
		int TotalScore = BaseScore + Bonus;

		//ランキング保存クラスを使う
		CRankingSave rankingSave;

		//合計スコアでランクインの処理（何位に入ったかを受け取る）
		// ランクインしたら 0,1,2 が返ってくる。ダメなら -1
		m_RankIndex = rankingSave.UpdateRanking(TotalScore);

		if (m_RankIndex != -1) // ランクインしていたら
		{
			rankingSave.SaveRanking(); // ファイルに保存

			//もし更新されたら、表示しているハイスコアも最新にする
			m_HighScore = rankingSave.GetHighScore();
		}

		// セーブ.もう実行しないようにする
		m_IsRankSaved = true;
	}
}

void CGameResult::Draw()
{



	//後ろの真っ黒の画像
	m_pTItle->TransBlt(
		0, 0,			//表示先X座標、Y座標
		WND_W, WND_H,	//表示先幅、高さ
		0, 0);			//読み込み元X座標、Y座標

	//りざると文字
	m_pmojiImg2->TransBlt(
		WND_W/2-(32*7)/2, 32*4,		//表示先X座標、Y座標
		32*7, 32*3,		//表示先幅、高さ
		0, 32*8);	//読み込み元X座標、Y座標

//Resultのいろんなぼーなすmozi(適当に入れているので修正する必要あり)
	{

		//ライフボーナス
		{
			m_pmojiImg2->TransBlt(
				240, (32 * 9),		//表示先X座標、Y座標
				32 * 10, 32 * 2,		//表示先幅、高さ
				0, 32 * 11);	//読み込み元X座標、Y座標

			//残機
			int currentLife = 0;
			if (m_ClearFlag == true) //クリア時のみ取得
			{
				currentLife = m_pLife->GetLife(); // 現在のライフを取得
			}
			FinalcurrentLife = currentLife * 5000;//（仮）	（2025.12.18,現在は残機数*5000で数字を出しているので決まり次第修正）

			int Lifeman = (FinalcurrentLife / 100000)%10;		// 万の位
			int Lifesen = (FinalcurrentLife / 10000) % 10;	// 千の位
			int Lifehyaku = (FinalcurrentLife / 1000) % 10;	// 百の位
			int Lifejuu = (FinalcurrentLife / 100) % 10;	// 十の位
			int Lifeichi = (FinalcurrentLife / 10) % 10;	// 一の位

			//ライフボーナスの数字
				//万の位
			m_pmojiImg3->TransBlt(
				240+(32*10), (32 * 9) - 8,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * Lifeman, 0);  //読み込み元X座標、Y座標
			//千の位
			m_pmojiImg3->TransBlt(
				240+(32 * 11), (32 * 9) - 8,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * Lifesen, 0);  //読み込み元X座標、Y座標
			//百の位
			m_pmojiImg3->TransBlt(
				240+(32 * 12), (32 * 9) - 8,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * Lifehyaku, 0);  //読み込み元X座標、Y座標
			//十の位
			m_pmojiImg3->TransBlt(
				240+(32 * 13), (32 * 9) - 8,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * Lifejuu, 0);  //読み込み元X座標、Y座標
			//一の位
			m_pmojiImg3->TransBlt(
				240+(32 * 14), (32 * 9) - 8,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * Lifeichi, 0);  //読み込み元X座標、Y座標
			//ゼロを表示
			m_pmojiImg3->TransBlt(
				240+(32 * 15), (32 * 9) - 8,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				0, 0);  //読み込み元X座標、Y座標
		}

		//アイテムボーナス
		{
		m_pmojiImg2->TransBlt(
			240, (32 * 11),		//表示先X座標、Y座標
			32 * 10, 32 * 2,		//表示先幅、高さ
			0, 32 * 13);	//読み込み元X座標、Y座標

		int currentBomb = 0;

		if (m_ClearFlag == true) //クリア時のみ取得
		{
			currentBomb = currentbomb; // 現在のbombを取得
		}

		FinalcurrentBomb = currentBomb * 10000;//（仮）	（2026.01.14,現在Bomb*10000で数字を出しているので決まり次第修正）

		int Bombman = (FinalcurrentBomb / 100000)%10;		// 万の位
		int Bombsen = (FinalcurrentBomb / 10000) % 10;	// 千の位
		int Bombhyaku = (FinalcurrentBomb / 1000) % 10;	// 百の位
		int Bombjuu = (FinalcurrentBomb / 100) % 10;	// 十の位
		int Bombichi = (FinalcurrentBomb / 10) % 10;	// 一の位

		//アイテムボーナス数字
			//万の位
		m_pmojiImg3->TransBlt(
			240 +(32*10), (32 * 11) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Bombman, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 11), (32 * 11) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Bombsen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 12), (32 * 11) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Bombhyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 13), (32 * 11) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Bombjuu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 14), (32 * 11) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Bombichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			240 + (32 * 15), (32 * 11) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標

		
		}
		//タイムボーナス
		m_pmojiImg2->TransBlt(
			240+8, (32 * 13),		//表示先X座標、Y座標
			32 * 10, 32 * 2,		//表示先幅、高さ
			32 * 10, 32 * 11);	//読み込み元X座標、Y座標


		int currentTime = 0;
		if (m_ClearFlag == true) //クリア時のみ取得
		{
			currentTime = m_losetime; // 現在のtimeを取得
		}

		FinalcurrentTime = currentTime * 100;//（仮）	（2026.01.14,現在time*100で数字を出しているので決まり次第修正）

		int Timeman = (FinalcurrentTime / 100000)%10;		// 万の位
		int Timesen = (FinalcurrentTime / 10000) % 10;	// 千の位
		int Timehyaku = (FinalcurrentTime / 1000) % 10;	// 百の位
		int Timejuu = (FinalcurrentTime / 100) % 10;	// 十の位
		int Timeichi = (FinalcurrentTime / 10) % 10;	// 一の位

		//タイムボーナス数字
			//万の位
		m_pmojiImg3->TransBlt(
			240 +(32*10), (32 * 13) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Timeman, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 11), (32 * 13) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Timesen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 12), (32 * 13) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Timehyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 13), (32 * 13) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Timejuu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			240 + (32 * 14), (32 * 13) - 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Timeichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			240 + (32 * 15), (32 * 13)- 8,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標


		//横長の線の表示
		m_pmojiImg2->TransBlt(
			120, (32 * 15),			//表示先X座標、Y座標
			32 * 25, 32 * 1,	//表示先幅、高さ
			0, 32 * 17);			//読み込み元X座標、Y座標

	}
	//トータルスコア
	{
		m_pmojiImg2->TransBlt(
			225, (32 * 16),		//表示先X座標、Y座標
			32 * 10, 32 * 2,		//表示先幅、高さ
			32 * 10, 32 * 13);	//読み込み元X座標、Y座標+

		//基本スコアを取得
		int BaseScore = CScoreManager::GetInstance()->GetScore();

		//ボーナススコアの合計を計算
		int BonusScore = FinalcurrentLife + FinalcurrentBomb + FinalcurrentTime;
		
		//表示するスコア
		int DispScore = 0;

		if (m_SumCnt < 120) // 2秒経過するまでは
		{
			// 基本スコアを表示
			DispScore = BaseScore;
		}
		else // 2秒経過したら
		{
			// ボーナスを加算した最終スコアを表示
			DispScore = BaseScore + BonusScore;
		}

			int man		= (DispScore / 100000)%10;		// 万の位
			int sen		= (DispScore / 10000) % 10;	// 千の位
			int hyaku	= (DispScore / 1000) % 10;	// 百の位s
			int juu		= (DispScore / 100) % 10;	// 十の位
			int ichi	= (DispScore / 10) % 10;	// 一の位


			//------数字の表示-------

				//万の位
			m_pmojiImg3->TransBlt(
				225 +(32*10) + 15, (32 * 16) - 32 / 3,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * man, 0);  //読み込み元X座標、Y座標
			//千の位
			m_pmojiImg3->TransBlt(
				225 +(32 * 11) + 15, (32 * 16) - 32 / 3,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * sen, 0);  //読み込み元X座標、Y座標
			//百の位
			m_pmojiImg3->TransBlt(
				225 + (32 * 12) + 15, (32 * 16) - 32 / 3,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * hyaku, 0);  //読み込み元X座標、Y座標
			//十の位
			m_pmojiImg3->TransBlt(
				225 + (32 * 13) + 15, (32 * 16) - 32 / 3,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * juu, 0);  //読み込み元X座標、Y座標
			//一の位
			m_pmojiImg3->TransBlt(
				225+ (32 * 14) + 15, (32 * 16) - 32 / 3,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				32 * ichi, 0);  //読み込み元X座標、Y座標
			//ゼロを表示
			m_pmojiImg3->TransBlt(
				225+ (32 * 15) + 15, (32 * 16) - 32 / 3,  //表示先X座標、Y座標
				32 * 1, 32 * 2, //表示先幅、高さ
				0, 0);  //読み込み元X座標、Y座標
		}
	

//ハイスコア
	m_pmojiImg3->TransBlt(
		((240+8)+32*2)-20, (32 * 20),		//表示先X座標、Y座標
		32 * 7, 32 * 2, //表示先幅、高さ
		0, 32 * 4);  //読み込み元X座標、Y座標

	m_pmojiImg2->TransBlt(
		((240 + 32*7)+32 * 2)+4, (32 * 20)-5,	//表示先X座標、Y座標
		16, 32+28,			//表示先幅、高さ
		(32*3)+3, 32 * 8);			//読み込み元X座標、Y座標

	int man = (m_HighScore / 100000)%10;		// 万の位
	int sen = (m_HighScore / 10000) % 10;	// 千の位
	int hyaku = (m_HighScore / 1000) % 10;	// 百の位
	int juu = (m_HighScore / 100) % 10;	// 十の位
	int ichi = (m_HighScore / 10) % 10;	// 一の位

	//万の位
	m_pmojiImg3->TransBlt(
		((225+(32*8))+32 * 2)+20, ((32 *20) - 32 / 3) + 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * man, 0);  //読み込み元X座標、Y座標
	//千の位
	m_pmojiImg3->TransBlt(
		((225 +(32*9))+32 * 2)+20, ((32 * 20) - 32 / 3) + 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * sen, 0);  //読み込み元X座標、Y座標
	//百の位
	m_pmojiImg3->TransBlt(
		((225 +(32*10))+32 * 2)+20, ((32 * 20) - 32 / 3) + 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * hyaku, 0);  //読み込み元X座標、Y座標
	//十の位
	m_pmojiImg3->TransBlt(
		((225 +(32*11))+32 * 2)+20, ((32 * 20) - 32 / 3) + 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * juu, 0);  //読み込み元X座標、Y座標
	//一の位
	m_pmojiImg3->TransBlt(
		((225 +(32*12))+32 * 2)+20, ((32 * 20) - 32 / 3) + 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * ichi, 0);  //読み込み元X座標、Y座標
	//ゼロを表示
	m_pmojiImg3->TransBlt(
		((225 + (32*13))+32 * 2)+20, ((32 * 20) - 32 / 3) + 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		0, 0);  //読み込み元X座標、Y座標
		

}


