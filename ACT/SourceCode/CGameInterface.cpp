#include "CGameInterface.h"


//コンストラクタ
CGameInterface::CGameInterface()
	: m_pmojiImg3	(nullptr)
	, m_pPlayerImg	(nullptr)
	, m_Gauge		(nullptr)
	, m_pLife		(nullptr)
{
	//変数を作成
	CRankingSave ranking;
	// 作った変数を使ってハイスコアを取り出す.
	m_HighScore = ranking.GetHighScore();
}
//デストラクタ
CGameInterface::~CGameInterface()
{
}

//更新関数
void CGameInterface::Update()
{
}

//描画関数
void CGameInterface::Draw()
{
	//スコアの表示
	{
		m_pmojiImg3->TransBlt(
			8, 0,  //表示先X座標、Y座標
			32 * 5, 32 * 2, //表示先幅、高さ
			0, 32 * 2);  //読み込み元X座標、Y座標

		int score = CScoreManager::GetInstance()->GetScore();

		int man = (score / 100000);		// 万の位
		int sen = (score / 10000) % 10;	// 千の位
		int hyaku = (score / 1000) % 10;	// 百の位
		int juu = (score / 100) % 10;	// 十の位
		int ichi = (score / 10) % 10;	// 一の位

		//------数字の表示-------
		//万の位
		m_pmojiImg3->TransBlt(
			0, 32 * 2,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * man, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			32 * 1, 32 * 2,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * sen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			32 * 2, 32 * 2,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * hyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			32 * 3, 32 * 2,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * juu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			32 * 4, 32 * 2,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * ichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			32 * 5, 32 * 2,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標
	}


	//ハイスコアの表示
	{
		m_pmojiImg3->TransBlt(
			8, 32 * 5,  //表示先X座標、Y座標
			32 * 7, 32 * 2, //表示先幅、高さ
			0, 32 * 4);  //読み込み元X座標、Y座標

		int man = (m_HighScore / 100000);		// 万の位
		int sen = (m_HighScore / 10000) % 10;	// 千の位
		int hyaku = (m_HighScore / 1000) % 10;	// 百の位
		int juu = (m_HighScore / 100) % 10;	// 十の位
		int ichi = (m_HighScore / 10) % 10;	// 一の位


		//------数字の表示-------
			//万の位
		m_pmojiImg3->TransBlt(
			0, 32 * 7,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * man, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			32 * 1, 32 * 7,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * sen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			32 * 2, 32 * 7,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * hyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			32 * 3, 32 * 7,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * juu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			32 * 4, 32 * 7,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * ichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			32 * 5, 32 * 7,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標
	}

	//ボムの画像の表示
	m_pPlayerImg->TransBlt(
		32 - 6, 32 * 13.5,		//表示先X座標、Y座標
		32, 32,				//表示先幅、高さ
		32 * 2, 32 * 3);	//読み込み元X座標、Y座標

	//×（かける）の表示
	m_pmojiImg3->TransBlt(
		32 * 2, 32 * 13,		//表示先X座標、Y座標
		32 * 2, 32 * 2,			//表示先幅、高さ
		32 * 0, 32 * 9);	//読み込み元X座標、Y座標



	//ボムの残り個数の表示
	currentbomb = m_pBomb->GetBombcnt(); // 現在のボム回数を取得

	m_pmojiImg3->TransBlt(
		32 * 4, 32 * 13 - 8,		//表示先X座標、Y座標
		32, 32 * 2,					//表示先幅、高さ
		32 * currentbomb, 0); //読み込み元x座標		//画像の左４文字目から順番に表示しているので画像の修正が必要(2025.12.14)


	//残機の表示
	m_pPlayerImg->TransBlt(
		32 / 3, 32 * 15,		//表示先X座標、Y座標
		32 * 2, 32 * 2,			//表示先幅、高さ
		0, 0);	//読み込み元X座標、Y座標

	//×（かける）の表示
	m_pmojiImg3->TransBlt(
		32 * 2, 32 * 15,		//表示先X座標、Y座標
		32 * 2, 32 * 2,			//表示先幅、高さ
		32 * 0, 32 * 9);		//読み込み元X座標、Y座標

	//残機
		int currentLife = m_pLife->GetLife(); // 現在のライフを取得
		// 数字画像の1文字分の幅
	
		//表示
		m_pmojiImg3->TransBlt(
			32 * 4, 32 * 15 - 8,		//表示先X座標、Y座標
			32, 32 * 2,					//表示先幅、高さ
			32 * currentLife + 1, 0); //読み込み元x座標		//画像の左４文字目から順番に表示しているので画像の修正が必要(2025.12.14)
	
		//必殺技ゲージの表示(仮)	2025.12.12（今は適当な画像を入れているので連動が必要）

		currentspecial = m_pSpecial->GetSpecialpoint();
		i = currentspecial / 10;
		m_Gauge->TransBlt(
			32 / 2, 32 * 17,		//表示先X座標、Y座標
			32 * 6, 32 * 3,			//表示先幅、高さ
			192 * i, 0);			//読み込み元X座標、Y座標		//X座標にかけている数値を帰るとゲージが増える。

		//if ( i == 10)
		//{
		//	m_Gauge->TransBlt(
		//		32 / 2, 32 * 17,		//表示先X座標、Y座標
		//		32 * 6, 32 * 3,			//表示先幅、高さ
		//		192 * 10, 0);			//読み込み元X座標、Y座標		//X座標にかけている数値を帰るとゲージが増える。
		//}
		//else
		//{
		//	m_Gauge->TransBlt(
		//		32 / 2, 32 * 17,		//表示先X座標、Y座標
		//		32 * 6, 32 * 3,			//表示先幅、高さ
		//		192 * i, 0);			//読み込み元X座標、Y座標		//X座標にかけている数値を帰るとゲージが増える。
		//}


}
void CGameInterface::Initialize()
{
	// ランキングクラスを作成
	CRankingSave ranking;

	//最新のハイスコアを取得
	m_HighScore = ranking.GetHighScore();
}