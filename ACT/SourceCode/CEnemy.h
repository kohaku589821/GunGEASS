#pragma once
#include "CCharacter.h"	//キャラクタークラス.
#include "MyMath.h"		//数学クラス.
#include "Global.h"		//グローバルクラス.


/**************************************
*	エネミークラス.
**/
class CEnemy
	: public CCharacter	//キャラクタークラスを継承.
{
public:
	enum enCharaState
	{
		Ready = 0,//準備完了.
		Living,		//生存中.
		Dying,		//死亡中.
		Dead,		//死んだ.
	};

	CEnemy();
	~CEnemy() override;

	int GetEnemyState() { return m_State;}

	void Update() override;

	void Draw(CCamera* pCamera) override;

	void GetEnemyHit();

	VECTOR2 GetEnemyPosi() const  { return m_Position; }

private:
	int		m_State; //エネミーの状態管理用変数.
	

};

