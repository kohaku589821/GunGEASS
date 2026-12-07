#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "CBossBulletA.h"
#include "MyMacro.h"

/******************************
**	ボスの砲台Aクラス.
***/

class CCannonA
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
	static const int BulletMax = 300;
	bool OnOff = false;
public:
	CCannonA();
	~CCannonA();



	void Update() override;

	void Draw(CCamera* pCamera) override;


	void initialize();

	void ONOF();

	VECTOR2 GetBulletPosi(int i);

	VECTOR2 GetCannonAposLeft() { return VECTOR2((WND_W / 2 - 38 * 2.5 - 16 * 2.5), (m_Position.y)); }

	VECTOR2 GetCannonAposRight() { return VECTOR2((WND_W / 2 + 38 * 2.5), (m_Position.y)); }

	void DestroyBulletA(int i) { SAFE_DELETE(m_pBulletA[i]) }

	void Initialize();

	void LeftLifedead();

	void RightLifedead();

	void  LeftDawnHp(float Dawn) { LeftLife -= Dawn; 	damageLeft = true;}

	void RightDawnHp(float Dawn) { RightLife -= Dawn;	damageRight = true;}

private:
	CImage::FRAMESPLIT BulletFrameSize;
	CImage::FRAMESPLIT BulletMainFrameSize;
	bool ShotGoFlag;
	bool ShotRadyFlag;

	int LeftLife;
	int RightLife;

	
	int  ShotCnt;
	float BulletMainLeft;
	float BulletMainRight;
	int Cnt;
	bool deleteflg;

	float DeadYLeft ;
	float DeadYRight;


	int ExsCnt[2][5];
	bool Exsflag[2][5];
	VECTOR2 Exspos[2][5];
	bool ExsOffLeft;
	int ShotnullCntLeft;
	bool ExsOffRight;
	bool BossshotASEflag;

	bool damageRight;
	bool damageLeft;

	CBossBulletA* m_pBulletA[BulletMax];
};

