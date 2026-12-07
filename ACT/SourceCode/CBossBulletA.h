#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	


/******************************
**	ボスの弾Aクラス.
***/

class CBossBulletA
	: public CCharacter
{
public:
	const float baseAngle = PI / 2.0f;
	bool shotFlag =false;
public:
	CBossBulletA();
	~CBossBulletA();

	void Update() override;

	void Draw(CCamera* pCamera) override;

	void start(bool LeftRight);

	

private:

	bool LeftRightFlag;


	float angle;

	float dx;
	float dy;

	
};

