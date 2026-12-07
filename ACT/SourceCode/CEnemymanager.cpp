#include "CEnemymanager.h"



CEnemymanager::CEnemymanager()
	:PlayerPos()
{
	for (int i = 0; i < EnemyMax; i++)
	{
		EnemyA[i] = nullptr;
	}
	for (int i = 0; i < EnemyMax; i++)
	{
		EnemyB[i] = nullptr;
	}
}

CEnemymanager::~CEnemymanager()
{
	for (int i = 0; i < EnemyMax; i++)
	{
		EnemyA[i] = nullptr;
	}
	for (int i = 0; i < EnemyMax; i++)
	{
		EnemyB[i] = nullptr;
	}
}

void CEnemymanager::Update()
{
	DeadEnemy = 0;
	for (int i = 0; i < EnemyMax; i++)
	{
		if (EnemyA[i] != nullptr)
		{
			
			if (EnemyA[i]->State == Enemy1::enCharaState::Dead)
			{
				DestroyBulletA(i);
				DeadEnemy++;
			}
			else  
			{
				EnemyA[i]->PosPlayer(PlayerPos);
				EnemyA[i]->Update();
			}

		}
		if (EnemyB[i] != nullptr)
		{
			if (EnemyB[i]->State == Enemy1::enCharaState::Dead)
			{
				DestroyBulletB(i);
				DeadEnemy++;
			}
			else
			{
				EnemyB[i]->Update();
			}
		}
		
	}
}

void CEnemymanager::Draw(CCamera* pCamera)
{
	for (int i = 0; i < EnemyMax; i++)
	{
		if (EnemyA[i] != nullptr)
		{
			EnemyA[i]->Draw(pCamera);
		}
		if (EnemyB[i] != nullptr)
		{
			EnemyB[i]->Draw(pCamera);
		}
		
	}
}

void CEnemymanager::EnmeySpawnA(VECTOR2 pos, int coolTime, int Max,int Hp )
{
	for (int i = 0; i < EnemyMax; i++)
	{
		if (EnemyA[i] == nullptr)
		{
			EnemyA[i] = new Enemy1;
			EnemyA[i]->SetImage(m_pImg);
			EnemyA[i]->Setpos(pos);
			EnemyA[i]->SetCoolTime(coolTime);
			EnemyA[i]->SetShotMax(Max);
			break;
		}
	}
}

void CEnemymanager::EnmeySpawnB(VECTOR2 pos, int spd, int Hp)
{
	for (int i = 0; i < EnemyMax; i++)
	{
		if (EnemyB[i] == nullptr)
		{
			EnemyB[i] = new Enemy2;
			EnemyB[i]->SetImage(m_pImg);
			EnemyB[i]->Setpos(pos);
			EnemyB[i]->SpeadSet(spd);
			break;
		}
	}
}

bool CEnemymanager::nullEnmeyA(int i)
{
	if (EnemyA[i] != nullptr && (EnemyA[i]->State == Enemy1::enCharaState::Living|| EnemyA[i]->State == Enemy1::enCharaState::Ready ))
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool CEnemymanager::nullEnmeyAShot(int i)
{
	if (EnemyA[i] != nullptr && (EnemyA[i]->State == Enemy1::enCharaState::Living || EnemyA[i]->State == Enemy1::enCharaState::Ready || EnemyA[i]->State == Enemy1::enCharaState::Dying))
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool CEnemymanager::nullEnemyB(int i)
{
	if (EnemyB[i] != nullptr && (EnemyB[i]->State == Enemy1::enCharaState::Living || EnemyB[i]->State == Enemy1::enCharaState::Ready))
	{
		return true;
	}
	else
	{
		return false;
	}
}

void CEnemymanager::ExsDraw(CCamera* pCamera)
{
	for (int i = 0; i < EnemyMax; i++)
	{	
		if (EnemyA[i] != nullptr)
		{
			if (EnemyA[i]->State == Enemy1::enCharaState::Dying)
			{
				EnemyA[i]->Draw(pCamera);
			}
		}
		if (EnemyB[i] != nullptr)
		{
			if (EnemyB[i]->State == Enemy2::enCharaState::Dying)
			{
				EnemyB[i]->Draw(pCamera);
			}
		}
	}

}

void CEnemymanager::Initialize()
{
	for (int i = 0; i < EnemyMax; i++)
	{
		EnemyA[i] = nullptr;
	}
	for (int i = 0; i < EnemyMax; i++)
	{
		EnemyB[i] = nullptr;
	}
}


void CEnemymanager::DeadExsEnemy()
{
	for (int i = 0; i < EnemyMax; i++)
	{
		if (EnemyA[i] != nullptr)
		{
			if (EnemyA[i]->State == Enemy1::enCharaState::Living)
			{
				EnemyA[i]->State = Enemy1::enCharaState::Dying;
			}
		}
	}

}