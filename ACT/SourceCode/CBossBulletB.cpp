#include "CBossBulletB.h"


CBossBulletB::CBossBulletB()
	:LeftRightflag()
	
{	
	expansion = VECTOR2(12.0f,4.0f);
	m_Position = VECTOR2(WND_W /2 - expansion.x / 2,335);
}

CBossBulletB::~CBossBulletB()
{
}

inline void CBossBulletB::Update()
{
	if (expansion.x < 200)
	{
		expansion.x += 8;

		if (LeftRightflag == false)
		{
			m_Position.x -= 8;
		}
			
		if (expansion.x >= 200)
		{
			expansion.x = 200;
		}
	}
	m_Position.y += 8;
	if (LeftRightflag == false)
	{
		if (m_Position.y <= 240)
		{
			m_Position.x -= 0.3;
		}
		
	}
	else if (LeftRightflag == true)
	{
		if (m_Position.y <= 240
			)
		{
			m_Position.x += 0.3;
		}
	}
	if (expansion.y < 56)
	{
		expansion.y += 2.5;
		if (expansion.y >= 56)
		{
			expansion.y = 56;
		}
	}
	if (m_Position.y > WND_H)
	{
		BulletState = enState::Dead;
	}

}

inline void CBossBulletB::Draw(CCamera* pCamera)
{
	
	m_pImg->TransAlBlend(
		m_Position.x,	//表示位置x座標.
		m_Position.y,		//表示位置y座標.
		expansion.x,							//画像幅
		expansion.y,							//画像高さ.
		0,									//元画像x座標.
		375,								//元画像y座標.
		230,
		112,
		35);
}
