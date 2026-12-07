#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "Enemy1Shot.h"
#include "MyMacro.h"

class Enemy1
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

	static const int EnemyShotMax = 20;



public:
	Enemy1();
	~Enemy1();

	void Update() override;

	void Draw(CCamera* pCamera) override;

	void PosPlayer(VECTOR2 position) { Ppos = position; }

	void EnemyShot(int i) { SAFE_DELETE(Shot[i]); }

	int GetEnemy1life(int i) { return Life -= i; }

	VECTOR2 GetEnemyPosi() { return m_Position;  }

	VECTOR2 GetEnemy1BPosi(int i);

	void BombEnemyDead(){ State = enCharaState::Dead;}
	
	void BombEnemyShotDead(int i) { Shot[i]->ShotState = Enemy1Shot::enCharaState::Dead; }

	void Setpos(VECTOR2 pos) { m_Position = pos; }

	bool GetHitA() { return Hit; }

	void AtacckHitA() { Hit = true; }

	void SetCoolTime(int i) { Cooltime = i; }
	void SetShotMax(int i) { ShotOver = i; }

	void Dying1();
private:
	int Life;
	int DeadCnt;
	int ExsCnt;
	int Cnt;
	int ShotcoolTime;
	int ShotCnt;
	int ShotOver;
	int Cooltime;
	VECTOR2 Size;

	bool Hit;


	VECTOR2 Ppos;
	Enemy1Shot* Shot[EnemyShotMax];
	
};

