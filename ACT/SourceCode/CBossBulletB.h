#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "CBossBulletB.h"
/******************************
**	ボスの弾Bクラス.
***/


class CBossBulletB
	: public CCharacter
{
public:
	enum enState
	{
		Ready,
		Living,
		Dead,

		Max,
	};

	int BulletState = enState::Max;


public:
	CBossBulletB();
	~CBossBulletB();


	void Update() override;

	void Draw(CCamera* pCamera) override;

	void initialize();

	void ONOF();
	
	void LeftRight(bool Flag) { LeftRightflag = Flag;}

	VECTOR2 Getexpansion() { return expansion; }

	VECTOR2 GetBulletBposi() { return m_Position; }
	
private:

	bool	LeftRightflag;
	VECTOR2	expansion;

};

