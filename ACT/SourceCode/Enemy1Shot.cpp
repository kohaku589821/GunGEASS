#include "Enemy1Shot.h"
#include <math.h>

Enemy1Shot::Enemy1Shot()
	:px()
	,py()
	,dx()
	,dy()
	,ShotState()
{

}

Enemy1Shot::~Enemy1Shot()
{
}

void Enemy1Shot::Update()
{

		
	/*	dx =cosf(px)*4.0;
		dy =sinf(py)*4.0;*/

	/*	m_Position.x += dx;
		m_Position.y += dy;*/

		float angle = atan2f(px, py);
		dx = sinf(angle)*6.0;
		dy = cosf(angle)*6.0;
		m_Position.x += dx;
		m_Position.y += dy;
		if (m_Position.y > WND_H|| m_Position.y <-64)
		{
			ShotState = enCharaState::Dead;
		}
		if (m_Position.x <= 224-16 || m_Position.x >= 224 + 576)
		{
			ShotState = enCharaState::Dead;
		}
	
	
}

void Enemy1Shot::Draw(CCamera* pCamera)
{
	m_pImg->TransAlBlend(
		m_Position.x,		//表示位置x座標.
		m_Position.y,		//表示位置y座標.
		16,					//画像幅
		16,					//画像高さ.
		270,					//元画像x座標.
		0,					//元画像y座標.
		255,
		92,
		92);
}

void Enemy1Shot::initialize()
{

}
