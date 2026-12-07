#include "CRanking.h"
#include "Global.h"

//コンストラクタ
CRanking::CRanking()
:m_pTItle			( nullptr )
,m_pmojiImg			( nullptr )
,m_pmojiImg2		( nullptr )
,m_pmojiImg3		( nullptr )
, m_HighScore		( 0 )
, m_SecondScore		( 0 )
, m_ThirdScore		( 0 )
, m_NewRankIndex	( -1 )
, FadeNow			(false)
, Newalppoint		(0)
{
	// CRankingSaveがコンストラクタで自動ロードするため、そこから値をもらう
	m_HighScore		= m_saveData.GetHighScore();
	m_SecondScore	= m_saveData.GetSecondScore();
	m_ThirdScore	= m_saveData.GetThirdScore();
}

//デストラクタ
CRanking::~CRanking()
{
}

void CRanking::Update()
{
	//STARTロゴの点滅処理
		if (FadeNow)
		{
			Newalppoint -= 5;
			if (Newalppoint == 0)
			{
				FadeNow = false;
			}
		}
		else
		{
			Newalppoint += 5;
			if (Newalppoint == 255)
			{
				FadeNow = true;
			}
		}
}

//Title->Ranking
void CRanking::Draw()
{
	m_pTItle->BBlt(
		0, 0,			//表示位置
		WND_W, WND_H,	//表示サイズ
		0, 0);			//元画像から取り出す位置

	//rankingMOZI
	m_pmojiImg2->TransBlt(
		(WND_W/2-32*5)+4, 32*3,	//表示位置(x,y)
		32*9, 32*3,	//表示サイズ
		32*7, 32*8);	//元画像から取り出す位置

	//1st
	m_pmojiImg2->TransBlt(
		358, 32 * 7,	//表示位置(x,y)
		32 * 4, 32 * 2,		//表示サイズ
		32*10, 32 * 15);			//元画像から取り出す位置


	int Highman = (m_HighScore / 100000);		// 万の位
	int Highsen = (m_HighScore / 10000) % 10;	// 千の位
	int Highhyaku = (m_HighScore / 1000) % 10;	// 百の位
	int Highjuu = (m_HighScore / 100) % 10;	// 十の位
	int Highichi = (m_HighScore / 10) % 10;	// 一の位


	//------数字の表示-------
	{
		//万の位
		m_pmojiImg3->TransBlt(	
		358+(32*4) , 32 * 7,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Highman, 0);  //読み込み元X座標、Y座標
	//千の位
	m_pmojiImg3->TransBlt(
		358+(32 * 5), 32 * 7,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Highsen, 0);  //読み込み元X座標、Y座標
	//百の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 6), 32 * 7,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Highhyaku, 0);  //読み込み元X座標、Y座標
	//十の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 7), 32 * 7,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Highjuu, 0);  //読み込み元X座標、Y座標
	//一の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 8), 32 * 7,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Highichi, 0);  //読み込み元X座標、Y座標
	//ゼロを表示
	m_pmojiImg3->TransBlt(
		358 + (32 * 9), 32 * 7,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		0, 0);  //読み込み元X座標、Y座標
	}





	//2nd
	m_pmojiImg2->TransBlt(
		358, 32 * 10,	//表示位置(x,y)
		32 * 4, 32 * 2,		//表示サイズ
		32*14, 32 * 15);			//元画像から取り出す位置
	
	int secondman = (m_SecondScore / 100000);		// 万の位
	int secondsen = (m_SecondScore / 10000) % 10;	// 千の位
	int secondhyaku = (m_SecondScore / 1000) % 10;	// 百の位
	int secondjuu = (m_SecondScore / 100) % 10;	// 十の位
	int secondichi = (m_SecondScore / 10) % 10;	// 一の位


	//------数字の表示-------
	{
		//万の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 4), 32 * 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * secondman, 0);  //読み込み元X座標、Y座標
	//千の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 5), 32 * 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * secondsen, 0);  //読み込み元X座標、Y座標
	//百の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 6), 32 * 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * secondhyaku, 0);  //読み込み元X座標、Y座標
	//十の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 7), 32 * 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * secondjuu, 0);  //読み込み元X座標、Y座標
	//一の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 8), 32 * 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * secondichi, 0);  //読み込み元X座標、Y座標
	//ゼロを表示
	m_pmojiImg3->TransBlt(
		358 + (32 * 9), 32 * 10,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		0, 0);  //読み込み元X座標、Y座標
	}


	//3rd
	m_pmojiImg2->TransBlt(
		358, 32 * 13,	//表示位置(x,y)
		32 * 4, 32 * 2,		//表示サイズ
		32*18, 32 * 15);			//元画像から取り出す位置

	int Sardman = (m_ThirdScore / 100000);		// 万の位
	int Sardsen = (m_ThirdScore / 10000) % 10;	// 千の位
	int Sardhyaku = (m_ThirdScore / 1000) % 10;	// 百の位
	int Sardjuu = (m_ThirdScore / 100) % 10;	// 十の位
	int Sardichi = (m_ThirdScore / 10) % 10;	// 一の位


	//------数字の表示-------
	{
		//万の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 4), 32 * 13,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Sardman, 0);  //読み込み元X座標、Y座標
	//千の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 5), 32 * 13,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Sardsen, 0);  //読み込み元X座標、Y座標
	//百の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 6), 32 * 13,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Sardhyaku, 0);  //読み込み元X座標、Y座標
	//十の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 7), 32 * 13,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Sardjuu, 0);  //読み込み元X座標、Y座標
	//一の位
	m_pmojiImg3->TransBlt(
		358 + (32 * 8), 32 * 13,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		32 * Sardichi, 0);  //読み込み元X座標、Y座標
	//ゼロを表示
	m_pmojiImg3->TransBlt(
		358 + (32 * 9), 32 * 13,  //表示先X座標、Y座標
		32 * 1, 32 * 2, //表示先幅、高さ
		0, 0);  //読み込み元X座標、Y座標
	}


	//戻るを表示
	m_pmojiImg3->TransBlt(
		311, 32 * 17,  //表示先X座標、Y座標
		32*13, 32 * 2, //表示先幅、高さ
		32*8, 32*2);  //読み込み元X座標、Y座標

}

//Reslut->Ranking
void CRanking::Draw2()
{
	m_pTItle->BBlt(
		0, 0,			//表示位置
		WND_W, WND_H,	//表示サイズ
		0, 0);			//元画像から取り出す位置

	//rankingMOZI
	m_pmojiImg2->TransBlt(
		(WND_W / 2 - 32 * 5) + 4, 32 * 5,	//表示位置(x,y)
		32 * 9, 32 * 3,	//表示サイズ
		32 * 7, 32 * 8);	//元画像から取り出す位置

	//1st
	m_pmojiImg2->TransBlt(
		358, 32 * 9,	//表示位置(x,y)
		32 * 4, 32 * 2,		//表示サイズ
		32 * 10, 32 * 15);			//元画像から取り出す位置


	int Highman = (m_HighScore / 100000);		// 万の位
	int Highsen = (m_HighScore / 10000) % 10;	// 千の位
	int Highhyaku = (m_HighScore / 1000) % 10;	// 百の位
	int Highjuu = (m_HighScore / 100) % 10;	// 十の位
	int Highichi = (m_HighScore / 10) % 10;	// 一の位


	//------数字の表示-------
	{
		//万の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 4), 32 * 9,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Highman, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 5), 32 * 9,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Highsen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 6), 32 * 9,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Highhyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 7), 32 * 9,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Highjuu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 8), 32 * 9,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Highichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			358 + (32 * 9), 32 * 9,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標
	}

	// 1位がNewRecordなら
	if (m_NewRankIndex == 0)
	{
		//STARTロゴの点滅処理
		if (FadeNow)
		{
			Newalppoint -= 5;
			if (Newalppoint == 0)
			{
				FadeNow = false;
			}
		}
		else
		{
			Newalppoint += 5;
			if (Newalppoint == 255)
			{
				FadeNow = true;
			}
		}

		m_pmojiImg3->TransAlBlend(
			32 * 22, 32 * 9,	//表示先X座標、Y座標
			32 * 10, 32 * 3,		//表示先幅、高さ
			32 * 14, 32 * 4,	//読み込み元X座標、Y座標
			Newalppoint,
			32 * 10, 32 * 3);	//表示先幅、高さ
	}



	//2nd
	m_pmojiImg2->TransBlt(
		358, 32 * 12,	//表示位置(x,y)
		32 * 4, 32 * 2,		//表示サイズ
		32*14, 32 * 15);			//元画像から取り出す位置
	
	int secondman = (m_SecondScore / 100000);		// 万の位
	int secondsen = (m_SecondScore / 10000) % 10;	// 千の位
	int secondhyaku = (m_SecondScore / 1000) % 10;	// 百の位
	int secondjuu = (m_SecondScore / 100) % 10;	// 十の位
	int secondichi = (m_SecondScore / 10) % 10;	// 一の位


	//------数字の表示-------
	{
		//万の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 4), 32 * 12,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * secondman, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 5), 32 * 12,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * secondsen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 6), 32 * 12,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * secondhyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 7), 32 * 12,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * secondjuu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 8), 32 * 12,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * secondichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			358 + (32 * 9), 32 * 12,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標
	}

	// 2位がNewRecordなら
	if (m_NewRankIndex == 1)
	{
		//STARTロゴの点滅処理
		if (FadeNow)
		{
			Newalppoint -= 5;
			if (Newalppoint == 0)
			{
				FadeNow = false;
			}
		}
		else
		{
			Newalppoint += 5;
			if (Newalppoint == 255)
			{
				FadeNow = true;
			}
		}

		m_pmojiImg3->TransAlBlend(
			32 * 22, 32 * 12,	//表示先X座標、Y座標
			32 * 10, 32 * 3,		//表示先幅、高さ
			32 * 14, 32 * 4,	//読み込み元X座標、Y座標
			Newalppoint,
			32 * 10, 32 * 3);	//表示先幅、高さ

	}


	//3rd
	m_pmojiImg2->TransBlt(
		358, 32 * 15,	//表示位置(x,y)
		32 * 4, 32 * 2,		//表示サイズ
		32*18, 32 * 15);			//元画像から取り出す位置

	int Sardman = (m_ThirdScore / 100000);		// 万の位
	int Sardsen = (m_ThirdScore / 10000) % 10;	// 千の位
	int Sardhyaku = (m_ThirdScore / 1000) % 10;	// 百の位
	int Sardjuu = (m_ThirdScore / 100) % 10;	// 十の位
	int Sardichi = (m_ThirdScore / 10) % 10;	// 一の位


	//------数字の表示-------
	{
		//万の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 4), 32 * 15,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Sardman, 0);  //読み込み元X座標、Y座標
		//千の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 5), 32 * 15,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Sardsen, 0);  //読み込み元X座標、Y座標
		//百の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 6), 32 * 15,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Sardhyaku, 0);  //読み込み元X座標、Y座標
		//十の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 7), 32 * 15,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Sardjuu, 0);  //読み込み元X座標、Y座標
		//一の位
		m_pmojiImg3->TransBlt(
			358 + (32 * 8), 32 * 15,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			32 * Sardichi, 0);  //読み込み元X座標、Y座標
		//ゼロを表示
		m_pmojiImg3->TransBlt(
			358 + (32 * 9), 32 * 15,  //表示先X座標、Y座標
			32 * 1, 32 * 2, //表示先幅、高さ
			0, 0);  //読み込み元X座標、Y座標
	}

	// 3位がNewRecordなら
	if (m_NewRankIndex == 2)
	{
		//STARTロゴの点滅処理
		if (FadeNow)
		{
			Newalppoint -= 5;
			if (Newalppoint == 0)
			{
				FadeNow = false;
			}
		}
		else
		{
			Newalppoint += 5;
			if (Newalppoint == 255)
			{
				FadeNow = true;
			}
		}

		m_pmojiImg3->TransAlBlend(
			32 * 22, 32 * 15,	//表示先X座標、Y座標
			32 * 10, 32 * 3,		//表示先幅、高さ
			32 * 14, 32 * 4,	//読み込み元X座標、Y座標
			Newalppoint,
			32 * 10, 32 * 3);	//表示先幅、高さ
	}

}

// スコア取得関数
int CRanking::GetScore(int rankIndex)
{
	//何番目のデータが欲しいか
	if (rankIndex == 0) return m_saveData.GetHighScore();
	if (rankIndex == 1) return m_saveData.GetSecondScore();
	if (rankIndex == 2) return m_saveData.GetThirdScore();

	return 0;
}

void CRanking::Initialize()
{
	//ファイルから最新データを読み込む.
	m_saveData.LoadRanking();

	//読み込んだデータを、表示用の変数にセットし直す
	m_HighScore = m_saveData.GetHighScore();
	m_SecondScore = m_saveData.GetSecondScore();
	m_ThirdScore = m_saveData.GetThirdScore();

	FadeNow == false;
	Newalppoint == 0;
	m_NewRankIndex = -1;
}


