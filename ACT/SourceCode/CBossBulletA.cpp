#include "CBossBulletA.h"
#include <math.h>

CBossBulletA::CBossBulletA()
	:shotFlag(true)
	, LeftRightFlag(false)
	, dx(0)
	, dy(0)
	, angle( 0 )

{
	m_Position = VECTOR2(WND_W / 2,WND_H/2);
}

CBossBulletA::~CBossBulletA()
{
}

inline void CBossBulletA::Update()
{

	if (shotFlag == true)
	{

		if (LeftRightFlag == false)
		{
			angle = baseAngle - (PI / 4.0f) / 2.0f;
			dx = cosf(angle) * 4.0;
			dy = sinf(angle) * 4.0;
			
			m_Position.x += dx;
			m_Position.y += dy;
			if (m_Position.y > WND_H)
			{
				shotFlag = false;
			}
		}
		else if (LeftRightFlag == true)
		{
			angle = baseAngle - (PI / 4.0f) / 2.0f;
			dx = cosf(angle) * 4.0;
			dy = sinf(angle) * 4.0;

			m_Position.x -= dx;
			m_Position.y += dy;
			if (m_Position.y > WND_H)
			{
				shotFlag = false;
			}
		}
	}
}

inline void CBossBulletA::Draw(CCamera* pCamera)
{
	m_pImg->TransAlBlend(
		m_Position.x,	//表示位置x座標.
		m_Position.y,		//表示位置y座標.
		16,							//画像幅
		16,							//画像高さ.
		416,						//元画像x座標.
		428,							//元画像y座標.
		255,
		96,
		96);
}

void CBossBulletA::start(bool LeftRight)
{
	LeftRightFlag = LeftRight;
	shotFlag = true;
	if (LeftRight == false)
	{
		m_Position.x = WND_W / 2 + 42 * 2.5;
	}
	else 
	{
		m_Position.x = WND_W / 2 - 42 * 2.5-16;
	}
	m_Position.y = 140 * 2.5;
}
