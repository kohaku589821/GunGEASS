#pragma once
#include"CImage.h"


class CTitleFade
{
public:
	CTitleFade();
	~CTitleFade();


	void Update();

	void Draw();

	//CImageのポインタを受け取る関数
	void SetImage(CImage* m_Logo) { m_pmojiImg = m_Logo; }
	//CImageのポインタを受け取る関数
	void SetImage2(CImage* m_Logo) { m_pSozaiImg = m_Logo; }

	//フェードの状態を初期化する関数
	void InitializeFade();

	//フェードなう
	void Fadenow() { FadeNow = true; };

private:
	CImage* m_pTitleLogoImg;
	CImage* m_pStartLogoImg;
	CImage* m_pmojiImg;
	CImage* m_pSozaiImg;

	int m_xpoint;	//x座標
	int m_ypoint;	//y座標

	int alppoint;	//α値

	bool	FadeNow;	

	};
