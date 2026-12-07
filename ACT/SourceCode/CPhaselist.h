#pragma once
#include "Global.h"
#include "CEnemylist.h"
#include "CEnemymanager.h"
#include "CItemEnemy.h"

class CPhaselist
{
public:
	CPhaselist();
	~CPhaselist();

	enum  WhatPhase
	{
		EnemyPhase = 1,
		BossPhase,

		Done = 0
	};
	int Phase1 = WhatPhase::EnemyPhase;

	void Update(CEnemymanager* Enemymanager);

	void SetItemEnemy(CItemEnemy* item) { ItemEnemy = item; }

	void Initialize();

	void InList(CEnemylist* Enemylist) { list = Enemylist; }

private:

	CEnemylist* list;
	int		PhaseCnt;
	int		leftEnemyCnt;
	CItemEnemy* ItemEnemy;


};

