#pragma once
#include <Windows.h>
#include "Global.h"				//グローバル.
#include "MyMacro.h"			//マクロ.
#include "MyMath.h"				//数学クラス.
#include "CImage.h"				//イメージクラス.
#include "CPlayer.h"			//プレイヤークラス.
#include "CStage.h"				//ステージクラス.
#include "CCamera.h"			//カメラクラス.
#include "CPlayerBullet.h"		//プレイヤー弾クラス.
#include "Cspecialweapon.h"		//必殺技クラス.
#include "CHitJudgment.h"		//当たり判定確認クラス.
#include "CCollisionResolver.h"	//当たり判定発生後処理クラス.
#include "CPlayerLife.h"		//プレイヤーライフクラス.
#include "pBom.h"				//プレイヤーボムクラス.
#include "CTitleFade.h"			//タイトルフェイドクラス.
#include "CItemEnemy.h"			//アイテムエネミークラス.
#include "CGameInterface.h"		//ゲームインターフェースクラス.
#include "CBossInterface.h"     //ゲームインターフェースクラス.
#include "CSelect.h"            //セレクトクラス
#include "CGameResult.h"        //リザルトクラス
#include "CGameOver.h"          //ゲームオーバークラス
#include "CClear.h"             //クリアクラス
#include "CRanking.h"           //ランキングクラス
#include "CBoss.h"				//ボスクラス
#include "CBossBulletB.h"		//ボス弾クラス
#include "CCannonB.h"			//キャノンBクラス
#include "Enemy1.h"				//エネミー1クラス
#include "Enemy1Shot.h"			//エネミー1弾クラス
#include "CEnemymanager.h"		//エネミーマネージャークラス
#include "CEnemylist.h"			//エネミーリストクラス
#include "CPhaselist.h"			//フェーズリストクラス
#include "CFade.h"				//フェードクラス


/**************************************************
*	ゲームクラス.
**/
class CGame
{
public:
	//---------------------------------------
	//	定数宣言.
	//---------------------------------------
	static const int C_SIZE = 64;	//キャラクターサイズ.
	static const int P_SPD = 4;		//プレイヤー移動速度.

	//---------------------------------------
	//	列挙型宣言.
	//---------------------------------------
	//キャラクター状態列挙型.
	enum enCharaState
	{
		Ready = 0,//準備完了.
		Living,		//生存中.
		Dying,		//死亡中.
		Dead,		//死んだ.
	};
	//シーン列挙型.
	enum enScene
	{
		Title,		//タイトル.
		Select,		//セレクト.
		GameMain,	//ゲーム中.
		GameOver,	//ゲームオーバー.
		Ending,		//エンディング.
		Result,		//リザルト
		Ranking,	//ランキング
		Ranking2,	//ランキング
	};

	//---------------------------------------
	//	構造体宣言.
	//---------------------------------------
	//キャラクター構造体.
	struct CHARA
	{
		int x;			//x座標.
		int y;			//y座標.
		int state;		//状態.
		int ExpAnimCnt;	//爆発アニメーションカウンタ.
	};

public:
	CGame();	//コンストラクタ.
	CGame( GameWindow* pGameWnd );//コンストラクタ(引数あり).
	~CGame();	//デストラクタ.

	//初期化(リセット)関数.
	void InitializeGame();
	//構築関数.
	bool Create();
	//破棄関数.
	void Destroy();
	//更新関数(キー入力や動作処理を行う).
	void Update();
	//描画関数(画像の表示処理を行う).
	void Draw();

	//ウィンドウを閉じているか確認.
	BOOL IsWindowClosed() const { return m_pGameWnd->isWndClose; }
	//FPSを取得.
	DWORD GetFPS() const { return m_pGameWnd->dwFPS; }
	//バックバッファを取得.
	HDC GetScreenDC() const { return m_pGameWnd->hScreenDC; }
	//ウィンドウハンドルを取得.
	HWND GetWnd() const { return m_pGameWnd->hWnd; }
	

private:
	GameWindow*	m_pGameWnd;			//ゲームウィンドウ構造体.
	HDC			m_hMemDC;			//メモリデバイスコンテキスト.
	HDC			m_hWorkDC;			//作業用DC.
	HBITMAP		m_hWorkBmp;			//作業用BITMAP.
	HFONT		m_hFont;			//フォントハンドル.
	
	
	CImage*		m_pBackImg;			//背景画像.
	CImage*		m_pBossBackImg;		//boss背景画像.
	CImage*		m_pCharaImg;		//キャラクター画像.
	CImage*		m_pEnemyImg;		//敵画像.
	CImage*		m_pPlayerImg;		//プレイヤー画像.
	CImage*		m_pBulletImg;		//プレイヤー弾画像.
	CImage*		m_pStageImg;		//ステージ画像.
	CImage*		m_pbg2Img;			//背景2画像.
	CImage*		m_pmojiImg;			//ロゴ画像
	CImage*		m_pmojiImg2;		//文字画像(Resultなど)
	CImage*		m_pmojiImg3;		//文字画像(数字など)
	CImage*		m_pTItle;			//タイトル画像.
	CImage*		m_pGauge;			//ゲージ画像.
	CImage*		m_pBossImg;			//ボス.
	CImage*		m_pSozaiImg;	//素材.
	CImage*		m_pBossFadeImg;


	//-----自機-----.
	CPlayer*		m_pPlayer;	//プレイヤー.
	//-----ステージ------
	CStage*		m_pStage;
	//-----カメラ---.
	CCamera* m_pCamera;
	//-----プレイヤー弾-----.
	CPlayerBullet* m_pPlayerBullet;
	//-----プレイヤー必殺----.
	Cspecialweapon* m_pPlayerSpecial;
	//-----当たり判定-------
	CHitJudgment* m_pHitJudgment;
	//-----当たり判定発生後処理クラス-----
	CCollisionResolver* m_pCollisionResolver;
	//-----プレイヤーライフ-----
	CPlayerLife* m_pPlayerLife;
	//-----プレイヤーボム-----
	pBom* m_pBom;
	//--------フェード------
	CTitleFade* m_Logo;
	CFade* m_Fade;
	//-------アイテムエネミー-----
	CItemEnemy* m_pItemEnemy;
   //-------UI---
	CGameInterface* m_Interfase;
	//-----BossUI-------
	CBossInterface* m_BossInterfase;
	//-----セレクト------
	CSelect* m_pSelect;
	//-----エンディング-----
	CClear* m_pEnding;
	//-----ゲームオーバー-----
	CGameOver* m_pGameOver;
	//-----リザルト-----------
	CGameResult* m_pResult;
	//-----ランキング-----------
	CRanking* m_pRanking;
	//------ボス--------
	CBoss*			m_pBoss;
	CCannonB*		m_pBossb;
	////------エネミー1--------
	//Enemy1*			m_pEnemy1;
	//Enemy1Shot*		m_pEnemy1Shot;

	CEnemymanager* m_pEnemymanager;

	CEnemylist* m_Enemylist;
	
	CPhaselist* m_pPhaselist;

	int m_SelectCnt;    //セレクトカウント

	//シーンスイッチ.
	int m_Switch;	//スイッチ.

	int Cool;
	
	//背景スクロール用変数.
	float m_back_y; //背景y座標.

	int alppoint;	//α値

	bool GameOverFadeFlag;

	bool timeflag;
};


//矩形同士の当たり判定.
bool CollisionDetection(
	int Ax, int Ay, int Aw, int Ah,		//矩形Aのx,y座標と幅高さ.
	int Bx, int By, int Bw, int Bh );	//矩形Bのx,y座標と幅高さ.