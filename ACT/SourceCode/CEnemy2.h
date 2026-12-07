#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "MyMacro.h"

class Enemy2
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
	int State = enCharaState::Living;

public:
	Enemy2();
	~Enemy2();

	void Update() override;

	void Draw(CCamera* pCamera) override;

	int GetEnemy2life(int i) { return Life -= i; }

	void Setpos(VECTOR2 pos) { m_Position = pos; }

	void SpeadSet(int Spd) { Spead = Spd; }

	VECTOR2 GetEnemyPosi() { return m_Position; }

	void AtacckHitB() { Hit = true; }

	bool GetHitB() { return Hit; }

	void Dying2();

private:
	int Life;
	int ExsCnt;
	int Cnt;
	int Spead;
	bool Hit;

};

