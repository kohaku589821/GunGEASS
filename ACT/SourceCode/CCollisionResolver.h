#pragma once
#include "CEnemy.h"			//エネミークラス.
#include "CPlayer.h"		//プレイヤークラス.
#include "CPlayerBullet.h"	//プレイヤー弾クラス.
#include "CHitJudgment.h"	//当たり判定クラス.
#include "CPlayerLife.h"	//プレイヤーライフクラス.
#include "Cspecialweapon.h"	//必殺技クラス.
#include "CItemEnemy.h"		//アイテムエネミークラス.
#include "pBom.h"			//ボム.
#include "CCannonB.h"		//ボス弾クラス.
#include "CBoss.h"			//ボスクラス.
#include "Global.h"			//グローバル.
#include "CEnemy2.h"		//エネミー2クラス.
//#include "Enemy1.h"
//#include "Enemy1Shot.h"
#include "CEnemymanager.h"


//---------------------
//	当たり判定発生後処理クラス
//--------------------

class CCollisionResolver
{
public:
	static const int PS_MAX = 50;	//プレイヤー弾最大値.
	static const int PS_MAX2 = 50;	//プレイヤー弾最大値.

	CCollisionResolver();
	~CCollisionResolver();

	void SetPlayerPosition(CPlayer* posi) { PPosi = posi; }

	void SetPlayerBulletPosition(CPlayerBullet* po) { PBulletPosi = po; }

	void SetPlayerLife(CPlayerLife* life) { PLife = life; }

	void SetPlayerInvincible(CPlayerLife* Invincible) { PInvincible = Invincible; }

	void SetSpecialPosition(Cspecialweapon* pos) { specialposi = pos; }

	void SetItemEnemyPosition(CItemEnemy* pos) { ItemEnemy = pos; }

	void SetItem(CItemEnemy* item) { Item = item; }

	void SetBossPosi(CBoss* Boss) { m_pBoss = Boss; }

	void Setbomb(pBom* bomb) { m_pbomb = bomb; }

	//void SetEnemy1Position(Enemy1* Pos) { m_pEnemy1 = Pos; }

	//void SetEnemy1Shot(Enemy1Shot* Shot) { m_pEnemy1Shot = Shot; }
	
	void SetEnemymanager(CEnemymanager* manager) { m_pEnemymanager = manager; }

	void SetBossBPosition(CCannonB* Position);

	void SetBossAPosition(CCannonA* Position);

	/*void SetEnemyBPosition(Enemy1* Position);*/



	void Create();
	void Update();

	void itemEnemyCollision();
	void BossCollision();
	void EnemyCollision();
	void SpecialCollision();


	void BombCollision(CCannonA* CannonAPosition, CCannonB* CannonBPosition);
private:
	pBom*			m_pbomb;
	CItemEnemy*		Item;
	CItemEnemy*		ItemEnemy;
	Enemy2*			m_pEnemy2;	
	Cspecialweapon* specialposi;
	CPlayerLife*	PInvincible;
	CPlayerLife*	PLife;
	CPlayerBullet*  m_pPlayerBullet;
	CPlayerBullet*	PBulletPosi;
	CPlayer*		PPosi;
	CPlayer*		m_pPlayer;
	CHitJudgment*	m_pHitJudgment;
	CCannonB*		m_pBossBPosition;
	CBoss*			m_pBoss;
	//Enemy1*			m_pEnemy1;	
	//Enemy1Shot*		m_pEnemy1Shot;
	CEnemymanager* m_pEnemymanager;

};

