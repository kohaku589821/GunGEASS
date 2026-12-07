#pragma once
#include <algorithm>
#define NOMINMAX
#include "CCharacter.h"	//キャラクタークラス.
#include "CPlayer.h"
#include "CEnemy.h"
#include "Global.h"

/**************************************
*	エネミークラス.
**/
class pBom
	: public CCharacter	//キャラクタークラスを継承.
{
public:
	pBom();
	~pBom() override;

	void Update();
	void Draw(CCamera* pCamera) override;
	void Bomblife();

	void SEtPlyPosi(CPlayer* pos) { p = pos; }

	bool Getbombendflag() { return bombboot; }

	int GetBombcnt() { return bombcnt; }

	float MyCircleSize() { return sca; }

	bool BombBool() { return bombboot; }

	bool Bombnow() { return Resetsize; }

	int ResetSize(float size) { sca = size; }

	/*void GEtScan(CEnemy* pos) { esize = pos; }*/
	bool CIRCLESCAN(VECTOR2 MyPosisyon, VECTOR2 EnemyPosisyon, float MySize, VECTOR2 Enemysize);

	void Initialize();

	bool Resetsizeflag() { if (grace == true) { return true; } else { return false; } }

private:

	CPlayer* p;
	
	int bombcnt;

	bool bombboot;
	bool Big;
	bool tikatika;

	int tikacnt;
	VECTOR2 Pposisyon;
	VECTOR2 Eposisyon;
	float esca;

	float sca;

	int kakudai;
	//float size;

	bool scan;

	

	bool grace;
	bool standflag;
	int	standcnt;

	int plusCnt;

	int trans;

	bool Resetsize;
};
