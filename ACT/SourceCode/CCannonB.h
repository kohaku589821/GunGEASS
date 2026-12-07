#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバルクラス.	
#include "CBossBulletB.h"
#include "MyMacro.h"

/******************************
**	ボスの砲台Bクラス.
***/

class CCannonB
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
	static const int BulletMax = 20;
public:
	CCannonB();
	~CCannonB();

	void Update() override;

	void Draw(CCamera* pCamera) override;


	void initialize();
	bool OnOff = false;
	void ONOF() { OnOff = false; };

	void DrawCover(CCamera* pCamera);

	void DestroyBullet(int i) { SAFE_DELETE(m_pBulletB[i]);}

	VECTOR2 GetSize(int i);

	VECTOR2 GetBulletPosi(int i);

	bool NullBullet();

	void DawnHp(float Dawn) { Life -= Dawn; damageflag = true; }

	void Lifedead();
private:
	CImage::FRAMESPLIT BulletFrameSize;
	CImage::FRAMESPLIT BulletMainFrameSize;
	
	bool ShotGoFlag;
	bool ShotRadyFlag;

	int Life;

	int  ShotCnt;
	float BulletMainLeft;
	float BulletMainRight;
	int	 Cover;
	int  Covercnt;
	bool ShotOnOff;
	bool CoverOn;
	bool CoverOff;
	int  ShotLEFTRIGHT;
	int	 Shotcool;


	int ExsCnt		[4];
	bool Exsflag	[4];
	VECTOR2 Exspos	[4];
	bool ExsOff;
	int ShotnullCnt;

	bool damageflag;
	CBossBulletB* m_pBulletB[BulletMax];
};
