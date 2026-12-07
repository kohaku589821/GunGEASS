#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "MyMacro.h"
#include "CEnemymanager.h"

class CCannonC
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
	int LeftState = enCharaState::Living;
	int RightState = enCharaState::Living;


 public:
	CCannonC();
	~CCannonC();
	
	void Update()override;

	void Draw(CCamera* pCamera) override;
	
	void DrawCover(CCamera* pCamera);

	void SpawnerSet(CEnemymanager* enemySpawner) { EnemySpawner = enemySpawner; }

	void LeftUpdate();

	void RightUpdate();

	void PlayPos(VECTOR2 pos) { PlayerPos = pos;}

	VECTOR2 GetRightCannonpos() { return RIGHTCannon; }

	VECTOR2 GetLEFTCannonpos() { return LEFTCannon; }

	bool LeftCannnonflag() { if (LeftState == enCharaState::Living) { return true; } else { return false; } }

	bool RightCannnonflag() { if (RightState == enCharaState::Living) { return true; } else { return false; } }

	void EnemySetup();

	void Initialize();

	void OnOffflag() { OnOff=true; }

	void DeadExsEnemy();

	void LeftLifedead();

	void RightLifedead();

	void LeftDawnHp(float Dawn) { LeftLife -= Dawn;	damageLeft = true;}

	void RightDawnHp(float Dawn) { RightLife -= Dawn; 	damageRight = true;}
private:
	VECTOR2 LEFTCannon;
	VECTOR2 RIGHTCannon;
	int EnemyCnt;
	int ShotCool;
	
	int LeftLife;
	int RightLife;

	CEnemymanager* EnemySpawner;
	
	int	 Cover;
	int  Covercnt;

	bool OnOff;
	bool SpawnRedyflag;
	bool SpawnGoflag;
	bool CoverOn;
	bool Coverflag;

	//int	 RightCover;
	//int  RightCovercnt;

	//bool RightOnOff;
	//bool RightSpawnRedyflag;
	//bool RightSpawnGoflag;
	//bool RightCoverOn;
	//bool RightCoverflag;
	int ShotCnt;
	int ShotcoolCnt;
	VECTOR2 PlayerPos;

	VECTOR2 CannonLEFT;
	VECTOR2 CannonRIGHT;
	VECTOR2 LeftExs;
	VECTOR2 RightExs;

	float DeadXLeft;
	float DeadXRight;


	int ExsCnt[2][5];
	bool Exsflag[2][5];
	VECTOR2 Exspos[2][5];
	bool ExsOffLeft;
	int ShotnullCntLeft;
	bool ExsOffRight;
	int ShotnullCntRight;

	bool damageRight;
	bool damageLeft;
};

