#pragma once
#include "CCharacter.h"
#include "Global.h"

//-------------------------
//	•KŽE‹ZƒNƒ‰ƒX.
//-------------------------

class Cspecialweapon
	: public CCharacter
{
public:
	static const int PSPE_SPD = 16;
	static const int PSPE_MAX = 100;


	void SetSpecialWeapon(VECTOR2 pos) { Specialposi = pos; }

	bool GetSpecialflag() { return m_Specialflag; }

	VECTOR2 GetSpecialpos() { return m_SpecialPosition; }

	float GetSpecialpoint() { return m_Specialpoint; }

	bool GetSpecialInvincicnt() { return m_SpecialInvincible; }

	bool GetSpecialHitflag() { return m_SpecialHitflag; }

	bool GetSpecialInvincible() { return m_SpecialInvincible; }

	Cspecialweapon();
	~Cspecialweapon();

	void Create();

	void Start(VECTOR2 SPPosition);

	void Update()override;

	void Initialize();

	void Draw(CCamera* pCamera) override;
	void ItemEnemyDead();
	void EnemyHitspecialup();
	void SpecialHitjudge();

private:
	int		m_SpecialSEcnt;
	int		Special_H;
	float	m_Specialcnt;
	bool	m_Specialflag;
	bool	m_SpecialHitflag;
	bool	m_SpecialInvincible;
	float	m_Specialpoint;
	float	m_SpecialInvinciCnt;
	VECTOR2 m_SpecialPosition;

	VECTOR2 Specialposi;
};
