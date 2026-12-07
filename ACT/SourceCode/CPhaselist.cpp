#include "CPhaselist.h"

CPhaselist::CPhaselist()
	:list(nullptr)
	, leftEnemyCnt(-1)
	, PhaseCnt(0)
{
	ItemEnemy = nullptr;
}

CPhaselist::~CPhaselist()
{
	list = nullptr;
	ItemEnemy = nullptr;
}

void CPhaselist::Update(CEnemymanager* Enemymanager)
{
	if (Phase1 == WhatPhase::EnemyPhase)
	{

		leftEnemyCnt -= Enemymanager->DeadEnemy;
		if (PhaseCnt == 0)
		{
			leftEnemyCnt = list->GetEnemyDataList()[3].id;

			PhaseCnt++;
			leftEnemyCnt = 0;

			for (int i = 0; i < list->Maxsize; i++)
			{
				if (list->GetEnemyDataList()[i].id == PhaseCnt)
				{
					if (list->GetEnemyDataList()[i].type == 1)
					{
						Enemymanager->EnmeySpawnA(VECTOR2(list->GetEnemyDataList()[i].x, list->GetEnemyDataList()[i].y), 1, 2, list->GetEnemyDataList()[i].hp);
						leftEnemyCnt++;
					}
					else if (list->GetEnemyDataList()[i].type == 2)
					{
						Enemymanager->EnmeySpawnB(VECTOR2(list->GetEnemyDataList()[i].x, list->GetEnemyDataList()[i].y), list->GetEnemyDataList()[i].speed, list->GetEnemyDataList()[i].hp);
						leftEnemyCnt++;
					}
				}
			}
		}
		if (leftEnemyCnt == 0)
		{

			PhaseCnt++;

			leftEnemyCnt = 0;

			for (int i = 0; i < list->Maxsize; i++)
			{
				if (list->GetEnemyDataList()[i].id == PhaseCnt)
				{
					if (list->GetEnemyDataList()[i].type == 1)
					{
						Enemymanager->EnmeySpawnA(VECTOR2(list->GetEnemyDataList()[i].x, list->GetEnemyDataList()[i].y), 1, 2, list->GetEnemyDataList()[i].hp);
						leftEnemyCnt++;
					}
					else if (list->GetEnemyDataList()[i].type == 2)
					{
						Enemymanager->EnmeySpawnB(VECTOR2(list->GetEnemyDataList()[i].x, list->GetEnemyDataList()[i].y), list->GetEnemyDataList()[i].speed, list->GetEnemyDataList()[i].hp);
						leftEnemyCnt++;
					}
				}
			}
			if (PhaseCnt == 7)
			{
				ItemEnemy->BoolItem();
			}
			
		}
		
	}
	if (PhaseCnt > 9)
	{
		Phase1 = WhatPhase::BossPhase;
	}
}
void CPhaselist::Initialize()
{
	leftEnemyCnt = -1;
	PhaseCnt = 0;
	Phase1 = WhatPhase::EnemyPhase;
}