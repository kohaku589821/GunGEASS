#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "CCannonB.h"
#include "MyMacro.h"
#include "CCannonA.h"
#include "CCannonC.h"

/**************************************************
*	ボスクラス.
**/

class CBoss
	:public CCharacter
{
public:

	float Bosslife = 1000;

	enum enCharaState
	{
		Ready = 0,//準備完了.
		Living,		//生存中.
		Dying,		//死亡中.

		Dead,		//死んだ.
		Exs,
	};
	int status = enCharaState::Ready;

	enum BossAtack
	{
		AtackA=1,
		AtackB,
		AtackC,

	
		AtackBA,
		AtackBB,
		Done=0,
	};


public:

	CBoss();
	~CBoss();
	void Update() override;

	void Draw(CCamera* pCamera) override;
	void DrawCover(CCamera* pCamera);

	void cannonB(CCannonB* B) { CannonB = B; }

	void cannonBImg(CImage* cannonBimg) { ImgB = cannonBimg; }

	void cannonACreat();

	void DestroycannonA() { SAFE_DELETE(CannonA); }

	void DestroycannonB() { SAFE_DELETE(CannonB); }

	void DestroycannonC() { SAFE_DELETE(CannonC); }

	void BossDamage(float i) { Bosslife-= i; }

	CCannonB* GetgoB() { return CannonB; }

	CCannonA* GetgoA() { return CannonA; }

	VECTOR2 GetBosPosition() { return m_Position; }


	int GetBosslife() { return Bosslife; }

	bool CannnonBflag();

	bool CannnonAflag();

	bool CannnonCLeftflag() { return CannonC->LeftCannnonflag(); }

	bool CannnonCRightflag() { return CannonC->RightCannnonflag(); }

	VECTOR2 GetCannonCLeftpos() { return CannonC->GetLEFTCannonpos(); }

	VECTOR2 GetCannonCRightpos() { return CannonC->GetRightCannonpos(); }

	VECTOR2 GetCannonBpos() { return CannonB->GetPosition(); }

	void DeadBulletA(int i) { CannonA->DestroyBulletA(i); }

	void DeadBulletB(int i) { CannonB->DestroyBullet(i); }

	void Initialize();

	void EnemyspawnerSet(CEnemymanager* Spawner) { Enemyspawner = Spawner; }

	void CannonCCreat();

	void PlayerPos(VECTOR2 pos) { PlayPos = pos; }

	VECTOR2 GetCannonAposLeft() { return CannonA->GetCannonAposLeft(); }

	VECTOR2 GetCannonAposRight() { return CannonA->GetCannonAposRight(); }

	void RndAtackA(int random);

	void HPDraw(CCamera* pCamera);

	void HPImg(CImage* HpImg) { HP = HpImg; }

	void DawnCannonBLife(float Dawn);
	
	void DawnCannonARightLife(float Dawn);

	void DawnCannonALeftLife(float Dawn);

	void DawnCannonCRightLife(float Dawn);

	void DawnCannonCLeftLife(float Dawn);

	void BossTimeDead();
private:


	CCannonB* CannonB;

	CCannonA* CannonA;

	CCannonC* CannonC;
	
	VECTOR2 PlayPos;

	CImage* ImgB;
	CImage* HP;

	float cannonBlife;
	float cannonAlife;
	float cannonCLeftlife;
	float cannonCRightlife;
	float cannonClife;

	bool blackflag;
	int BlackAlpha;

	int BossAtackPattern;
	int BossAtackPatternA;	
	CEnemymanager* Enemyspawner;

	int Atack1;
	int Atack2;

	int Probability;

	int AtackCool;

	bool Atackflag;

	int specialkeep;

	int patternAtack;
	
	int AtackCnt;

	int AtackACnt;

	int cannonALeftlife;
	int cannonARightlife;

	int		ExsCnt	[7];
	bool	Exsflag	[7];
	VECTOR2 Exspos	[7];
	bool CannonExsSe[5];
};			   
