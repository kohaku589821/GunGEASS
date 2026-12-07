#include "CBossInterface.h"


//コンストラクタ
CBossInterface::CBossInterface()
	: m_pmojiImg3(nullptr)
	, m_pPlayerImg(nullptr)
	, m_Gauge(nullptr)
	, m_pLife(nullptr)
	, m_pmojiImg2(nullptr)
	, m_losetime(0)


{
	//変数を作成
	CRankingSave ranking;
	// 作った変数を使ってハイスコアを取り出す.
	m_HighScore = ranking.GetHighScore();
}
//デストラクタ
CBossInterface::~CBossInterface()
{
}

//更新関数
void CBossInterface::Update()
{
	if (m_timecnt > 0)
	{
		m_losetime++;

		if (m_losetime >= 60) {
			m_timecnt--;
			m_losetime = 0;
		}
	}
	else if (m_timecnt <= 0)
	{
		m_timecnt = 0;
	}

}

//描画関数
void CBossInterface::Draw()
{
	//左側のUI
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
			{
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
			 {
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
		}

		//ボムの画像の表示
		{
			m_pPlayerImg->TransBlt(
				32, 32 * 13.5,		//表示先X座標、Y座標
				32, 32,				//表示先幅、高さ
				32 * 2, 32 * 3);	//読み込み元X座標、Y座標

			//×（かける）の表示
			m_pmojiImg3->TransBlt(
				32 * 2, 32 * 13,		//表示先X座標、Y座標
				32 * 2, 32 * 2,			//表示先幅、高さ
				32 * 0, 32 * 9);	//読み込み元X座標、Y座標

			currentbomb = m_pBomb->GetBombcnt(); // 現在のボム回数を取得


			//ボムの残り個数の表示
			m_pmojiImg3->TransBlt(
				32 * 4, 32 * 13 - 8,		//表示先X座標、Y座標
				32, 32 * 2,					//表示先幅、高さ
				32 * currentbomb, 0);						//読み込み元X座標、Y座標
		}

		//残機の表示
		{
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

			//表示
			m_pmojiImg3->TransBlt(
				32 * 4, 32 * 15 - 8,		//表示先X座標、Y座標
				32, 32 * 2,					//表示先幅、高さ
				32 * currentLife, 0);		//読み込み元x座標		
		}

		//必殺技ゲージの表示
		currentspecial = m_pSpecial->GetSpecialpoint();
		i = currentspecial / 10;
		m_Gauge->TransBlt(
			32 / 2, 32 * 17,		//表示先X座標、Y座標
			32 * 6, 32 * 3,			//表示先幅、高さ
			192 * i, 0);			//読み込み元X座標、Y座標		//X座標にかけている数値を帰るとゲージが増える。
	}


	//左側のUI
	{
		//残り時間の表示
		m_pmojiImg2->TransBlt(
			(WND_W / 2 + PWND_W / 2) + 32 + 16, 32 * 2,		//表示先X座標、Y座標
			32 * 3, 32 * 2,		//表示先幅、高さ
			32 * 10, 32 * 11);	//読み込み元X座標、Y座標



		//time
		{



			int nowtimecnt = m_timecnt;
			int timejuu = (m_timecnt / 10) % 10;
			int timeichi = m_timecnt % 10;

			//秒数
			m_pmojiImg3->TransBlt(
				(WND_W / 2 + PWND_W / 2) + 32*2.5, 32 * 4,		//表示先X座標、Y座標
				32, 32 * 2,		//表示先幅、高さ
				32 * timejuu, 0);	//読み込み元X座標、Y座標
			m_pmojiImg3->TransBlt(
				(WND_W / 2 + PWND_W / 2) + 32 * 3.5, 32 * 4,		//表示先X座標、Y座標
				32, 32 * 2,		//表示先幅、高さ
				32 * timeichi, 0);	//読み込み元X座標、Y座標
		}

		////警告
		//m_pmojiImg3->TransBlt(
		//	(WND_W / 2 + PWND_W / 2), 32 * 8,		//表示先X座標、Y座標
		//	32 * 7, 32 * 3,		//表示先幅、高さ
		//	0, 32 * 6);	//読み込み元X座標、Y座標
	}
}

void CBossInterface::Initialize()
{
	// ランキングクラスを作成
	CRankingSave ranking;

	//最新のハイスコアを取得
	m_HighScore = ranking.GetHighScore();
}