#include "CTitleFade.h"
#include "Global.h"


// コンストラクタ.
CTitleFade::CTitleFade()
	: m_pmojiImg		(  )
	, m_xpoint			(640*2)
	, m_ypoint			(0)
	, alppoint			(0)
	, FadeNow			(false)
{
}

// デストラクタ.
CTitleFade::~CTitleFade()
{
}

void CTitleFade::Update()
{
	//ロゴのフェードイン
	if (m_xpoint >= WND_W / 2 - 389 / 2)
	{

		m_xpoint -= 20;
	}
	else
	{
		//増えていかないように300で固定
		m_xpoint = 300;
	}
	
	//STARTロゴの点滅処理
	if (m_xpoint == 300)
	{
		if (FadeNow)
		{
			alppoint -= 5;
			if (alppoint == 0)
			{
				FadeNow = false;
			}
		}
		else
		{
			alppoint += 5;
			if (alppoint == 255)
			{
				FadeNow = true;
			}
		}
	}
}

void CTitleFade::Draw()
{

	//「ガンギアス」のロゴ
	m_pmojiImg->TransBlt(
		m_xpoint, WND_H/3,	//表示ｘ座標（画面右（640*2）から2づつ左にフェードイン）
		640, 32*4,
		0, 0);

	if (m_xpoint == 300)
	{
		//「START」ロゴの表示と点滅
		m_pmojiImg->TransAlBlend(
			322, 400,
			480, 32*2,
			0, 128,
			alppoint, 480, 32 * 2);


	}

	//
	m_pSozaiImg->TransBlt(
		0, WND_H-32*2,
		32 * 8, 32*2,
		0, 0);
}

//フェードの状態を初期化する関数
void CTitleFade::InitializeFade()
{
	m_xpoint = 640*2;
	m_ypoint = 480*2;
}
