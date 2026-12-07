#pragma once
#include"CImage.h"

class CGameOver
{
public:
	CGameOver();
	~CGameOver();

	void Update();
	void Draw();

	void SetImage(CImage* m_pGameOver) { m_pTItle = m_pGameOver;}
	void SetImage2(CImage* m_pGameOver) { m_pmojiImg2 = m_pGameOver; }

private:
	CImage* m_pTItle;
	CImage* m_pmojiImg2;

};

