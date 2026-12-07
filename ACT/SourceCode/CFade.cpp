#include "CFade.h"
#include "Global.h"

//コンストラクタ.
CFade::CFade()
	: m_pTItle(nullptr)
	, m_pBossFadeImg(nullptr)
	, alppoint(255)
	, Bossalppoint(0)
	, Endhingalppoint(0)
	, GameOveralppoint(0)
	, m_FadeEnd(false)
	, m_BossFadeEnd(false)
	, m_BossFadeOk(false)
	, m_EndhingFadeOk	(false)
	, m_GameOverFadeOk	(false)
{
}

//デストラクタ.
CFade::~CFade()
{
}

//ゲーム開始フェード
void CFade::Update()
{
	if (alppoint > 0)
	{
		alppoint -= 3;

	}
	// 0を下回らないように補正
	else
	{
		alppoint = 0;
		m_FadeEnd = true; //フェードの時代は終わりや
	}

}

//BOSS前のフェードイン
void CFade::BossFadeUpdate1()
{

	if (m_BossFadeOk == false)
	{
		if (Bossalppoint < 255)
		{
			Bossalppoint += 5;
		}
		// 0を下回らないように補正
		else
		{
			Bossalppoint = 255;
			m_BossFadeOk = true;
		}
	}
}
//BOSS前のフェードアウト
void CFade::BossFadeUpdate2()
{
	if (m_BossFadeOk == true)
	{
		if (Bossalppoint > 0)
		{
			Bossalppoint -= 5;
		}
		// 0を下回らないように補正
		else
		{
			Bossalppoint = 0;
			m_BossFadeEnd = true; //フェードの時代は終わりや
		}
	}
}

//エンディングのフェード
void CFade::EndhingFadeUpdate()
{
	if (m_EndhingFadeOk == false)
	{
		if (Endhingalppoint < 255)
		{
			Endhingalppoint += 1;
		}
		else
		{
			Endhingalppoint = 255;
			m_EndhingFadeOk = true;	//フェードの時代は終わりや
		}
	}
}

//ゲームオーバーのフェード
void CFade::GameOverFadeUpdate()
{
	if (m_GameOverFadeOk == false)
	{
		if (GameOveralppoint < 255)
		{
			GameOveralppoint += 3;
		}
		else
		{
			GameOveralppoint = 255;
			m_GameOverFadeOk = true;	//フェードの時代は終わりや
		}
	}
}

void CFade::Draw()
{
	m_pTItle->TransAlBlend(
		0, 0,
		WND_W, WND_H,
		0, 0,
		alppoint,
		WND_W, WND_H);
}

void CFade::BossFadeDraw()
{
	m_pBossFadeImg->TransAlBlend(
		0, 0,
		WND_W, WND_H,
		0, 0,
		Bossalppoint,
		WND_W, WND_H);
}

void CFade::EndhingFadeDraw()
{
	m_pTItle->TransAlBlend(
		0, 0,
		WND_W, WND_H,
		0, 0,
		Endhingalppoint,
		WND_W, WND_H);
}

void CFade::GameOverFadeDraw()
{
	m_pTItle->TransAlBlend(
		0, 0,
		WND_W, WND_H,
		0, 0,
		GameOveralppoint,
		WND_W, WND_H);
}

void CFade::FadoInitialize()
{
	alppoint = 255;
	Bossalppoint = 0;
	Endhingalppoint = 0;
	GameOveralppoint = 0;
	 m_FadeEnd = false;
	 m_BossFadeEnd = false;
	 m_BossFadeOk = false;
	 m_EndhingFadeOk = false;
	 m_GameOverFadeOk = false;
}
