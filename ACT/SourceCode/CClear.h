#pragma once
#include"CImage.h"

class CClear
{
public:
	CClear();
	~CClear();

	void Update();
	void Draw();

	void SetImage(CImage* m_pEnding) { m_pTItle = m_pEnding; }
	void SetImage2(CImage* m_pEnding) { m_pmojiImg2 = m_pEnding;}
	

private:
	CImage* m_pTItle;
	CImage* m_pmojiImg2;

};
