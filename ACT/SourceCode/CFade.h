#pragma once
#include "CImage.h"


class CFade
{
public:
	CFade();
	~CFade();

	void SetImage(CImage* m_Fade) { m_pTItle = m_Fade; }
	void SetImage2(CImage* m_Fade) { m_pBossFadeImg = m_Fade; }

	void Update();
	void BossFadeUpdate1();
	void BossFadeUpdate2();
	void EndhingFadeUpdate();
	void GameOverFadeUpdate();

	void Draw();
	void BossFadeDraw();
	void EndhingFadeDraw();
	void GameOverFadeDraw();

	// フェード開始
	void StartFade(){alppoint = 255; m_FadeEnd = false;}

	bool FadeEnd() const { return m_FadeEnd; }

	bool GetFadeFlag() const { return m_EndhingFadeOk; }

	bool GetBossFadeStart() const { return m_BossFadeOk; }

	bool GetGameOverFadeStart() const { return m_GameOverFadeOk; }

	void FadoInitialize();

private:

	CImage* m_pTItle;
	CImage* m_pBossFadeImg;

	int alppoint;	//α値
	int Bossalppoint; //ボス用のα値
	int Endhingalppoint;	//エンディング用α値
	int GameOveralppoint;	//ゲームオーバー用α値
	

	bool m_FadeEnd;

	bool m_BossFadeEnd;
	bool m_BossFadeOk;

	bool m_EndhingFadeOk;

	bool m_GameOverFadeOk;





};

