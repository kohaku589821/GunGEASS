#pragma once
#include "CCharacter.h"		//キャラクタークラス.
#include "CPlayerBullet.h"	//弾クラス.
#include "Cspecialweapon.h"	//必殺技クラス.
#include "CPlayerLife.h"	//ライフクラス.
#include "CBoss.h"			//ボスクラス.


/********************************************************************
*	プレイヤークラス.
**/
class CPlayer
	: public CCharacter	//キャラクタークラスを継承.
{
public:

	//----------------------------------
	//	定数宣言.
	//----------------------------------
	enum enCharaState
	{
		Ready = 0,//準備完了.
		Living,		//生存中.
		Dying,		//死亡中.
		Dead,		//死んだ.
	};

	//動作状態列挙型.
	enum enAction
	{
		Wait = 0,	//待機.
		MoveLeft,	//左移動.
		MoveRight,	//右移動.

		None = -1,	//未設定.
	};

public:
	CPlayer();
	~CPlayer() override;


	void InitializePlayer();

	//動作関数.
	virtual void Update() override;	//override:再定義前の関数が仮想関数化チェックできる.
	//		   仮想関数でない場合はエラーになる.

	void SetBulletPosition(CPlayerBullet* pos) { Po = pos; }

	void SetSpecialPosition(Cspecialweapon* pos) { specialposi = pos; }

	void SetPlayerInvincible(CPlayerLife* invi) { Invinci = invi; }

	bool Getbombhflag() { return m_bombhflag; }

	int Getendtime() { return Gameendtime; }

	int GetPlayerState() { return m_State; }

	bool GetPlyaerGameEndMove() { return m_GameEndMoveflag; }

	bool Getinvisibleokflag() { return m_invisibleokflag; }

	//void SetBossinterfacetimej(CBossInterface* time) { Bossinterface = time; }

	void SetBossState(CBoss* State) { Boss = State; }

	void bombend(bool bomb);

	void bombrdy(int bombcnt);

	//描画関数.
	void Draw(CCamera* pCamera) override;

	void GetPlayerHit();

	void GameEndPlayerMove();

	void Playerinvisibleokfalse();

	void Gamestartmove();

	void Bombdead();
private:
	//操作処理.
	void KeyInput();
	//アニメーション処理.

private:
	int			m_GroundPos;	//地面の位置(定数でも可).

	VECTOR2		m_OldPosition;	//移動前の位置.
	int			m_Action;		//動作状態.
	bool		m_ps_shotflag;	//ショットフラグ.

	bool		m_pRightflag;	//左右移動フラグ.
	bool		m_pLeftflag;	//左右移動フラグ.
	bool		m_pUpflag;		//左右移動フラグ.
	bool		m_pDownflag;	//左右移動フラグ.
	bool		m_bombhflag;	//爆弾ヒットフラグ.
	bool		m_GameEndMoveflag;	//爆弾準備フラグ.	
	bool		m_invisibleokflag;

	int			m_ps_cnt;		//クールタイム.
	int			m_pspe_cnt;		//クールタイム.
	int			m_State;		//プレイヤーの状態管理用変数.
	int			ExpAnimCnt;		//爆発クールタイム.
	int			Gameendtime;	//ゲーム終了タイムカウント.

	CPlayerLife*   Invinci;

	CPlayerBullet* Po;

	Cspecialweapon* specialposi;

	CBoss* Boss;

	//CBossInterface* Bossinterface;
};

