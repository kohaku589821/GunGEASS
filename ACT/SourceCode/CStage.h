#pragma once
#include "CGameObject.h"//ゲームオブジェクトクラス.
#include "CImage.h"		//イメージクラス
#include "Global.h"		//ウィンドウサイズで必要.
#include "MyMath.h"		//VECTOR2構造体で必要.

/************************************
*	ステージクラス.
**/


class CStage
	: public CGameObject	//ゲームオブジェクトクラスを継承.
{
public:
	//定数化.
	static const int DATA_X_MAX = 20;
	static const int DATA_Y_MAX = 20;

public:
	CStage();
	~CStage();

	void Update() override ;
	void Draw( CCamera* pCamera) override ;

	//画像を設定する.
	void SetImage(CImage* pImg) { m_pImg = pImg; }
	//ステージの幅を取得.※データ読み込み完了後のみ取得設定.
	int	GetWidth() const { return m_Chip.w * m_MapMax.x; }
	

	//マップデータ読み込み.
	bool LoadData(const char* fileName);
	//マップデータ解放.
	void ReleaseData();

private:
	CImage*				m_pImg;	//画像(外部で読み込んだデータを入れる).
	CImage::FRAMESPLIT	m_Chip;	//マップチップ画像一つあたりの幅,高さ.

	int		m_Data[DATA_Y_MAX][DATA_X_MAX];			//マップデータ[Y][X].

	VECTOR2				m_MapMax;	//マップデータの縦と横の最大数.
	int**				m_ppData;	//マップデータ(ポインタのポインタorダブルポインタ).

	VECTOR2				m_Position;		//ステージ位置.

};

