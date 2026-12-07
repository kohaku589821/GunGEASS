#pragma once
#include "Global.h"
//#include "CPlayer.h"

class CPlayerLife
{
public:
	CPlayerLife();
	~CPlayerLife();

	int GetLife() { return m_Life; }

	bool GetInvincible() { return m_Invincible; }

	void InitializeLife();

	/*void InitializeLife();*/
	void Create();
	void Update();

	void PlayerLiving();

private:

	int		m_Life;
	bool	m_Invincible;
	float	m_Invincible_cnt;
};

