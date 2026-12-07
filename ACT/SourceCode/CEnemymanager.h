#pragma once
#include "CCharacter.h"
#include "Global.h"		//グローバルクラス.	
#include "Enemy1.h"
#include "CEnemy2.h"


class CEnemymanager
	:public CCharacter
{
public:
	static const int EnemyMax=40;
	int DeadEnemy = 0;
public:


	CEnemymanager();
	~CEnemymanager();

	void Update() override;

	void Draw(CCamera* pCamera) override;

	void SetPlayerPos(VECTOR2 player) { PlayerPos = player; }

	void EnmeySpawnA(VECTOR2 pos,int coolTime,int Max,int Hp);
	void EnmeySpawnB(VECTOR2 pos, int spd, int Hp);
	


	void DestroyBulletA(int i) { SAFE_DELETE(EnemyA[i]) }

	void DestroyBulletB(int i) { SAFE_DELETE(EnemyB[i]) }

	bool nullEnmeyA(int i);

	bool nullEnmeyAShot(int i);

	bool nullEnemyB(int i);


	void BombEnemyADead(int i) { EnemyA[i]->BombEnemyDead(); }

	void BombEnemyAShotDead(int E,int S) { EnemyA[E]->BombEnemyShotDead(S); }

	VECTOR2 EnmeyApos(int i) {  return EnemyA[i]->GetEnemyPosi();}

	VECTOR2 EnmeyBpos(int i) { return EnemyB[i]->GetPosition(); }

	VECTOR2 EnemyAShotpos(int i,int j) { return EnemyA[i]->GetEnemy1BPosi(j);}

	void EnemyADamage(int i, int damage) { EnemyA[i]->GetEnemy1life(damage); }

	void EnemyBDamage(int i, int damage) { EnemyB[i]->GetEnemy2life(damage); }

	void EnemyAShotDelete(int EnemyNo, int ShotNo) { EnemyA[EnemyNo]->EnemyShot(ShotNo); }

	void ResetEnemy() { DeadEnemy = 0; }

	void ExsDraw(CCamera* pCamera);

	void Initialize();

	bool HitEnemyA(int i) { return  EnemyA[i]->GetHitA(); }

	bool EnemyAState(int i) { if (EnemyA[i]->State == EnemyA[i]->Enemy1::enCharaState::Living) { return true; } }

	bool EnemyBState(int i) { if (EnemyB[i]->State == EnemyB[i]->Enemy2::enCharaState::Living) { return true; } }

	bool HitEnemyB(int i) { return EnemyB[i]->GetHitB(); }

	void AtacckHitA(int i) { EnemyA[i]->AtacckHitA(); }

	void AtacckHitB(int i) { EnemyB[i]->AtacckHitB(); }

	void BombDeadA(int i) { EnemyA[i]->Dying1(); }

	void BombDeadB(int i) { EnemyB[i]->Dying2(); }

	void DeadExsEnemy();
private:

	VECTOR2 PlayerPos;
	Enemy1* EnemyA[EnemyMax];
	Enemy2* EnemyB[EnemyMax];



};

