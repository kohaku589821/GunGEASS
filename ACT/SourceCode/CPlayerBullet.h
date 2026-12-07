#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "Global.h"		//グローバル.


/*********************************************
*	プレイヤー弾クラス.
*/
class CPlayerBullet
	: public CCharacter	//キャラクタークラスを継承.
{
public:
//---------------------------------------
//	定数宣言.
//---------------------------------------
	static const int PS_SPD = 16;	//プレイヤー弾移動速度.
	static const int PS_MAX = 50;	//プレイヤー弾最大値.
	static const int PS_MAX2 = 50;	//プレイヤー弾最大値.
	
	struct CHARA
	{
		VECTOR2 m_BulletPosition;
		bool	m_Bulletstartflag;
	};
	

	void SetPPosition(VECTOR2 pos) { Pposi = pos; }
	
	VECTOR2 GetPBulletPosi(int i) { return pBullet[i].m_BulletPosition; }

	bool GetPBulletstartflag(int i) { return pBullet[i].m_Bulletstartflag; }

	VECTOR2 GetPBulletPosi2(int i) { return pBullet2[i].m_BulletPosition; }

	bool GetPBulletstartflag2(int i) { return pBullet2[i].m_Bulletstartflag; }


	CPlayerBullet();
	~CPlayerBullet() override ;
	//~CPlayerBullet();

	//void Update() override;
	void InitializePlayerBullet();

	void Start(VECTOR2 Position);

	void Update();

	void Draw(CCamera* pCamera) override;

	void GetEnemyHit(int i);
	void GetEnemyHit2(int i);

	float m_ps_ctcnt;

private:
	
	CHARA	pBullet[PS_MAX];
	CHARA	pBullet2[PS_MAX];
	VECTOR2 Pposi;
};
