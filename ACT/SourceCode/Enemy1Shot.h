#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	

class Enemy1Shot
	:public CCharacter
{
public:
	enum enCharaState
	{
		Ready = 0,//準備完了.
		Living,		//生存中.
		Dying,		//死亡中.
		Dead,		//死んだ.
	};
	int ShotState = 0;

public:
	Enemy1Shot();
	~Enemy1Shot();

	void Update() override;

	void Draw(CCamera* pCamera) override;

	void PlayerPos(VECTOR2 PlayerPos) { Ppos = PlayerPos;}
	void EnemyPos(VECTOR2 enmeyPos) { m_Position.x = enmeyPos.x+16; m_Position.y = enmeyPos.y+16;}

	void initialize();

	void atackPos() { px =  Ppos.x+24 - m_Position.x ; py = Ppos.y + 24 - m_Position.y; }
private:

	float px;
	float py;
	float dx;
	float dy;
	VECTOR2 Ppos;
	VECTOR2 Epos;
};

