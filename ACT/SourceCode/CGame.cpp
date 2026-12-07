#include "CGame.h"
#include <time.h>		//time関数を使用するために必要.
#include "CSoundManager.h"	//サウンドマネージャークラス.
#define ENABEL_UI 1			//0:boss 1:zako

void ClearKey() {
	if (GetAsyncKeyState(VK_RETURN) & 0x0001) {
		//なにもしない
	}
	if (GetAsyncKeyState(VK_UP) & 0x0001) {
		//なにもしない
	}
	if (GetAsyncKeyState(VK_DOWN) & 0x0001) {
		//なにもしない
	}

}

//コンストラクタ.
CGame::CGame()
	: CGame( nullptr )
{
}

//コンストラクタ(引数あり).
CGame::CGame( GameWindow* pGameWnd )
	: m_pGameWnd			( pGameWnd )
	, m_hMemDC				( nullptr )
	, m_hWorkDC				( nullptr )		
	, m_hWorkBmp			( nullptr )	
	, m_hFont				( nullptr )
	, m_pBackImg			( nullptr )
	, m_pCharaImg			( nullptr )
	, m_pEnemyImg			( nullptr )
	, m_pPlayerImg			( nullptr )
	, m_pStageImg			( nullptr )
	, m_pbg2Img				( nullptr )
	, m_pmojiImg			( nullptr )
	, m_pBossBackImg		( nullptr )
	, m_pBossImg			( nullptr )
	, m_pBossb				( nullptr )
	, m_pEnemymanager		( nullptr )
	, m_Enemylist			( nullptr )
	, m_pPhaselist			( nullptr )
	, m_pGauge				( nullptr )
	, m_pRanking			( nullptr )
	, m_pPlayer				( nullptr )
	, m_pItemEnemy			( nullptr )
	, m_pStage				( nullptr )
	, m_pCamera				( nullptr )
	, m_Logo				( nullptr )
	, m_pBulletImg			( nullptr )
	, m_pPlayerBullet		( nullptr )
	, m_pPlayerSpecial		( nullptr )
	, m_pHitJudgment		( nullptr )
	, m_pCollisionResolver	( nullptr )
	, m_pPlayerLife			( nullptr )
	, m_pBom				( nullptr )
	, m_pTItle				( nullptr )
	, m_pBoss				( nullptr )
	, m_BossInterfase		( nullptr )
	, m_Interfase			( nullptr )
	, m_pSelect				( nullptr )
	, m_pGameOver			( nullptr )
	, m_pEnding				( nullptr )
	, m_pResult				( nullptr )
	, m_pmojiImg2			( nullptr )
	, m_pmojiImg3			( nullptr )
	, m_back_y				( 0 )
	, m_Switch				( 0 )
	, m_SelectCnt			(  )
	, Cool					( 0 )
	, m_pSozaiImg			( nullptr )
	, alppoint				( 255 )
	, GameOverFadeFlag		( false )
	, timeflag(false)
{
}

//デストラクタ.
CGame::~CGame()
{
}

//初期化(リセット)関数.
void CGame::InitializeGame()
{
	m_Switch = enScene::Title;					//シーンをタイトルに設定.	
	m_back_y = WND_H;							//背景y座標初期化.
	m_pPlayer->InitializePlayer();				//プレイヤー初期化.
	m_pPlayerLife->InitializeLife();			//プレイヤーライフ初期化.
	m_pItemEnemy->InitializeItemEnemy();		//アイテムエネミー初期化.
	m_pPhaselist->Initialize();					//フェーズリスト初期化.
	m_pPlayerBullet->InitializePlayerBullet();  //プレイヤー弾初期化.
	m_pPlayerSpecial->Initialize();			//プレイヤー必殺技初期化.
	m_pBoss->Initialize();
	m_pEnemymanager->Initialize();
	m_pBom->Initialize();
	m_pPhaselist->Initialize();
	m_pBoss->Initialize();
	m_pEnemymanager->Initialize();
	m_pBom->Initialize();
	m_pPhaselist->Initialize();
	m_Fade->StartFade();                        //フェードの初期化.
	CScoreManager::GetInstance()->Reset();        //スコアの初期化.
	m_pResult->ResetResult();                    //リザルト関連の初期化.
	//ボスにキャノンBを設定.
	m_pBoss->SetImage(m_pBossImg);
	m_BossInterfase->ResetTime();				//タイムの初期化.	

	if (m_Interfase != nullptr)
	{
		m_Interfase->Initialize();	//UI初期化.
	}
	if (m_BossInterfase != nullptr)
	{
		m_BossInterfase->Initialize();    //BOSSUI初期化.
	}

	if (m_pRanking != nullptr)
	{
		m_pRanking->Initialize();	//ランキング初期化.
	}

	alppoint = 255; //α値初期化

	m_Fade->FadoInitialize();	//各フェードの初期化(ゲームオーバーフェード以外)

	GameOverFadeFlag = false;	//ゲームオーバーフェードの初期化
	timeflag = false;
}

//構築関数.
bool CGame::Create()
{
	//乱数の初期化.
	srand( (unsigned int)time( nullptr ) );

	//メモリDCの作成.
	m_hMemDC = CreateCompatibleDC( nullptr );

	//作業用DCの作成.
	m_hWorkDC = CreateCompatibleDC(m_pGameWnd->hScreenDC);//作業用DCの作成.
	m_hWorkBmp = CreateCompatibleBitmap(m_pGameWnd->hScreenDC, WND_W, WND_H);//作業用BITMAPの作成.
	SelectObject(m_hWorkDC, m_hWorkBmp);	//DCとBITMAPを紐づけ.

	//フォントの作成.
	m_hFont = CreateFont(
		60,	//文字高さ.
		20,	//文字幅.
		0,	//角度.
		0,	//ベースライン角度.
		FW_REGULAR,	//太さ(太字:FW_BOLD,通常:FW_REGULAR).
		FALSE,		//斜体(TRUE:有効).
		FALSE,		//下線(TRUE:有効).
		FALSE,		//打ち消し線(TRUE:有効).
		SHIFTJIS_CHARSET,	//文字セット.
		OUT_DEFAULT_PRECIS,	//出力精度.
		CLIP_DEFAULT_PRECIS,//クリッピング精度.
		DEFAULT_QUALITY,	//出力品質.
		VARIABLE_PITCH | FF_ROMAN,	//可変ピッチとフォントファミリ.
		"HG創英角ﾎﾟｯﾌﾟ体" );		//書体(nullptr:現在使われている書体).

	//背景画像のインスタンス生成.
	m_pBackImg		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//敵画像のインスタンス生成.
	m_pEnemyImg		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//プレイヤー画像のインスタンス生成.
	m_pPlayerImg	= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//ステージ画像のインスタンス生成.
	m_pStageImg		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//ステージ画像のインスタンス生成.
	m_pbg2Img		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//スタートロゴ画像のインスタンス生成.
	m_pmojiImg		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//スタートロゴ画像のインスタンス生成.
	m_pmojiImg2		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//スタートロゴ画像のインスタンス生成.
	m_pmojiImg3		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//タイトル画像のインスタンス生成.
	m_pTItle		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//ゲージの画像のインスタンス生成.
	m_pGauge		= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//BOSS背景画像のインスタンス生成.
	m_pBossBackImg	= new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//BOSS画像のインスタンス生成.
	m_pBossImg = new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//そざい画像のインスタンス生成.
	m_pSozaiImg = new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);
	//そざい画像のインスタンス生成.
	m_pBossFadeImg = new CImage(m_pGameWnd->hScreenDC, m_hMemDC, m_hWorkDC);

	//背景の読み込み.
	if (m_pBackImg->LoadCustomFile("Data\\Image\\background.ABC") == false) return false;

	//敵の読み込み.
	if (m_pEnemyImg->LoadCustomFile("Data\\Image\\enemy_lite.ABC") == false) {
		MessageBox(NULL, "ファイルの読み込みに失敗しました！パスを確認してください。", "Error", MB_OK);
		return false;
	}
	
	//	//画面端の読み込み.
	//if (m_pEnemyImg->LoadBmp("Data\\Image\\enemy_lite.bmp") == false) return false;
	//     //プレイヤーの読み込み.
	if (m_pPlayerImg->LoadCustomFile("Data\\Image\\player_lite.ABC") == false) return false;
	//画面端の読み込み.
	if (m_pbg2Img->LoadBmp("Data\\Image\\bg2.bmp") == false) return false;
	//タイトルの文字画像の読み込み
	if (m_pmojiImg->LoadBmp("Data\\Image\\moji.bmp") == false) return false;
	//タイトルの文字画像の読み込み
	if (m_pmojiImg2->LoadBmp("Data\\Image\\moji2.bmp") == false) return false;
	//タイトルの文字画像の読み込み
	if (m_pmojiImg3->LoadBmp("Data\\Image\\moji3.bmp") == false) return false;
	//タイトル画像のインスタンス生成
	if (m_pTItle->LoadBmp("Data\\Image\\titlebg.bmp") == false) return false;
	//ゲージ画像のインスタンス生成
	if (m_pGauge->LoadBmp("Data\\Image\\gauge.bmp") == false) return false;
	//boss背景の読み込み.
	if (m_pBossBackImg->LoadCustomFile("Data\\Image\\bossbackground.ABC") == false) return false;
	//boss背景の読み込み.
	if (m_pBossImg->LoadCustomFile("Data\\Image\\object_lite.ABC") == false) return false;
	//素材の名前の読み込み.
	if (m_pSozaiImg->LoadBmp("Data\\Image\\sozai.bmp") == false) return false;
	//素材の名前の読み込み.
	if (m_pBossFadeImg->LoadBmp("Data\\Image\\BossFade.bmp") == false) return false;

	//プレイヤーライフクラスのインスタンス生成.
	m_pPlayerLife = new CPlayerLife();
	//プレイヤーライフ作成.
	m_pPlayerLife->Create();


	//プレイヤーのインスタンス生成.
	m_pPlayer = new CPlayer();
	//画像の設定.
	m_pPlayer->SetImage(m_pPlayerImg);

	//プレイヤー弾のインスタンス生成.
	m_pPlayerBullet = new CPlayerBullet();
	//画像の設定.
	m_pPlayerBullet->SetImage(m_pPlayerImg);

	//プレイヤー必殺のインスタンス生成.
	m_pPlayerSpecial = new Cspecialweapon();
	//画像の設定.
	m_pPlayerSpecial->SetImage(m_pPlayerImg);

	//プレイヤーにプレイヤー弾のポジション設定.
	m_pPlayer->SetBulletPosition(m_pPlayerBullet);

	//プレイヤーにプレイヤー必殺のポジション設定.
	m_pPlayer->SetSpecialPosition(m_pPlayerSpecial);

	//エネミーにプレイヤーのポジション設定.
	m_pItemEnemy = new CItemEnemy();
	//画像の設定.
	m_pItemEnemy->SetImage(m_pEnemyImg);
	
	m_pEnemymanager = new CEnemymanager();

	m_pEnemymanager->SetImage(m_pEnemyImg);



	//ボスのインスタンス生成.
	m_pBoss = new CBoss();
	//ボスのキャノンBのインスタンス生成.
	m_pBossb = new CCannonB();
	//ボスにキャノンBを設定.
	m_pBoss->SetImage(m_pBossImg);
	//ボスにキャノンBを設定.
	m_pBoss->cannonBImg(m_pEnemyImg);

	m_pBoss->cannonACreat();

	m_pBoss->EnemyspawnerSet(m_pEnemymanager);

	m_pBoss->CannonCCreat();

	m_pBoss->HPImg(m_pmojiImg3);

	m_pPlayer->SetBossState(m_pBoss);

	//ボムのインスタンス生成.
	m_pBom = new pBom();
	//画像の設定.
	m_pBom->SetImage(m_pEnemyImg);

	//ボムにプレイヤーのポジション設定.
	m_pBom->SEtPlyPosi(m_pPlayer);

	//ステージのインスタンス生成.
	m_pStage = new CStage();
	m_pStage->SetImage(m_pStageImg);

	m_Enemylist = new CEnemylist();


	m_Enemylist->LoadCSV("Data//CSV//enemy_data.csv");

	m_pPhaselist = new CPhaselist();

	m_pPhaselist->InList(m_Enemylist);

	//マップデータの読み込み.
	if (m_pStage->LoadData("Data\\MapData\\Map01.csv") == false) return false;

	//フェードのインスタンス生成
	m_Logo = new CTitleFade();
	m_Logo->SetImage(m_pmojiImg);
	m_Logo->SetImage2(m_pSozaiImg);

	m_Fade = new CFade();
	m_Fade->SetImage(m_pTItle);
	m_Fade->SetImage2(m_pBossFadeImg);

	//UIの画像インスタンス生成と画像の設定
	m_Interfase = new CGameInterface();
	m_Interfase->SetImage(m_pmojiImg3);
	m_Interfase->SetImage2(m_pPlayerImg);
	m_Interfase->SetImage3(m_pGauge);
	//UIにプレイヤーライフの情報を渡す
	m_Interfase->SetPlayerLife(m_pPlayerLife);

	//BossUIの画像インスタンス生成と画像の設定
	m_BossInterfase = new CBossInterface();
	m_BossInterfase->SetImage(m_pmojiImg3);
	m_BossInterfase->SetImage2(m_pPlayerImg);
	m_BossInterfase->SetImage3(m_pGauge);
	m_BossInterfase->SetImage4(m_pmojiImg2);
	//BossUIにプレイヤーライフの情報を渡す
	m_BossInterfase->SetPlayerLife(m_pPlayerLife);

	m_Interfase->SetPlayerBomb(m_pBom);
	m_Interfase->SetSpecialpoint(m_pPlayerSpecial);

	m_BossInterfase->SetPlayerBomb(m_pBom);
	m_BossInterfase->SetSpecialpoint(m_pPlayerSpecial);

	//select画像のインスタンス生成と画像の設定
	m_pSelect = new CSelect();
	m_pSelect->SetImage(m_pTItle);
	m_pSelect->SetImage2(m_pmojiImg);
	//せれくとカウントの情報を渡す
	m_pSelect->SetSelectCnt(&m_SelectCnt);

	//クリア画像のインスタンス生成と画像の設定
	m_pEnding = new CClear();
	m_pEnding->SetImage(m_pTItle);
	m_pEnding->SetImage2(m_pmojiImg2);

	//ゲームオーバー画像のインスタンス生成と画像の設定
	m_pGameOver = new CGameOver();
	m_pGameOver->SetImage(m_pTItle);
	m_pGameOver->SetImage2(m_pmojiImg2);

	//リザルト画像のインスタンス生成と設定
	m_pResult = new CGameResult();
	m_pResult->SetImage(m_pTItle);
	m_pResult->SetImage2(m_pmojiImg2);
	m_pResult->SetImage3(m_pmojiImg3);
	//りざるとにプレイヤーライフの情報を渡す
	m_pResult->SetPlayerLife(m_pPlayerLife);

	//ランキング画像のインスタンス生成と設定
	m_pRanking = new CRanking();
	m_pRanking->SetImage(m_pTItle);
	m_pRanking->SetImage2(m_pmojiImg);
	m_pRanking->SetImage3(m_pmojiImg2);
	m_pRanking->SetImage4(m_pmojiImg3);
	//カメラのインスタンス生成.
	m_pCamera = new CCamera();
	m_pCamera->SetStageWidth(m_pStage->GetWidth());

	//サウンドデータを読み込む.
	if (CSoundManager::GetInstance()->Load(m_pGameWnd->hWnd) == false) return false;

	//当たり判定クラスのインスタンス生成.
	m_pHitJudgment = new CHitJudgment();

	//当たり判定解決クラスのインスタンス生成.
	m_pCollisionResolver = new CCollisionResolver();

	//当たり判定解決クラス作成.
	m_pCollisionResolver->Create();
	//プレイヤー必殺作成.
	m_pPlayerSpecial->Create();

	return true;
}

//破棄関数.
void CGame::Destroy()
{
	SAFE_DELETE(m_pEnemymanager);

	SAFE_DELETE(m_pCollisionResolver);

	SAFE_DELETE(m_pPlayerLife);

	SAFE_DELETE(m_pHitJudgment);

	SAFE_DELETE(m_pCamera);

	SAFE_DELETE(m_pStage);

	SAFE_DELETE(m_pBoss);

	SAFE_DELETE(m_pBossb);

	SAFE_DELETE(m_pBom);

	SAFE_DELETE(m_pItemEnemy);

	SAFE_DELETE(m_pPlayerSpecial);

	SAFE_DELETE(m_pPlayerBullet);

	SAFE_DELETE(m_pPlayer);


	//BITMAPの解放.
	SAFE_DELETE(m_pBossFadeImg);
	SAFE_DELETE(m_pSozaiImg);
	SAFE_DELETE(m_pBossImg);
	SAFE_DELETE(m_pmojiImg3);
	SAFE_DELETE(m_pmojiImg2);
	SAFE_DELETE(m_pmojiImg);
	SAFE_DELETE(m_pTItle);
	SAFE_DELETE(m_pbg2Img);
	SAFE_DELETE(m_pStageImg);
	SAFE_DELETE(m_pPlayerImg);
	SAFE_DELETE(m_pEnemyImg);
	SAFE_DELETE(m_pBackImg);
		
	//フォントの解放.
	DeleteObject( m_hFont );

	//作業用BITMAPの解放.
	DeleteObject(m_hWorkBmp);

	//作業用DCの解放.
	DeleteDC(m_hWorkDC);

	//メモリDCの解放.
	DeleteDC( m_hMemDC );
}

//更新関数(キー入力や動作処理を行う).
void CGame::Update()
{
	//F1キー.
	if (GetAsyncKeyState(VK_F1) & 0x0001)
	{
		//ウィンドウを閉じる通知を送る.
		PostMessage(m_pGameWnd->hWnd, WM_CLOSE, 0, 0);
	}
	switch (m_Switch)
	{
	case CGame::Title:

		//タイトルロゴ更新.
		m_Logo->Update();

		//ゲーム初期化.
		InitializeGame();

		CSoundManager::Stop(CSoundManager::BGM_Boss);

		//BGM_Bonusをループ再生.
		CSoundManager::PlayLoop(CSoundManager::BGM_result);


		if (GetAsyncKeyState(VK_RETURN) & 0x8000)
		{
			m_Switch = CGame::Select;	//ゲームメインへ遷移.

			//当たり判定クラスにプレイヤーのポジション設定.
			m_pCollisionResolver->SetPlayerPosition(m_pPlayer);

			//当たり判定クラスにプレイヤー弾のポジション設定.
			m_pCollisionResolver->SetPlayerBulletPosition(m_pPlayerBullet);

			//当たり判定クラスにプレイヤー無敵設定.
			m_pCollisionResolver->SetPlayerInvincible(m_pPlayerLife);

			//当たり判定クラスにプレイヤーライフ設定.
			m_pCollisionResolver->SetPlayerLife(m_pPlayerLife);

			//プレイヤクラスにプレイヤー無敵設定.
			m_pPlayer->SetPlayerInvincible(m_pPlayerLife);

			//当たり判定クラスにアイテムエネミーのポジション設定.
			m_pCollisionResolver->SetItemEnemyPosition(m_pItemEnemy);

			//当たり判定クラスにプレイヤー必殺設定.
			m_pCollisionResolver->SetSpecialPosition(m_pPlayerSpecial);

			m_pCollisionResolver->SetBossPosi(m_pBoss);

			//当たり判定クラスにアイテム設定.
			m_pCollisionResolver->SetItem(m_pItemEnemy);

			m_pCollisionResolver->Setbomb(m_pBom);

			m_pPhaselist->SetItemEnemy(m_pItemEnemy);
		}
		break;
	//セレクト画面の更新処理.
	case CGame::Select:
	{
		//BGM_Bonusをループ再生.
		CSoundManager::PlayLoop(CSoundManager::BGM_result);

		Sleep(100);//キー入力の反応速度調整.

		//上下動作
		if (GetAsyncKeyState(VK_UP) & 0x0001)//0x0001[遅延連射], 0x8000[即連射].
		{
			CSoundManager::PlaySE(CSoundManager::SE_Select);

			m_SelectCnt--;
			if (m_SelectCnt < 0)
			{
				m_SelectCnt = 2;
			}
		}
		else if (GetAsyncKeyState(VK_DOWN) & 0x0001)//0x0001[遅延連射], 0x8000[即連射].)
		{
			CSoundManager::PlaySE(CSoundManager::SE_Select);

			m_SelectCnt++;

			if (m_SelectCnt >= 3)
			{
				m_SelectCnt = 0;
			}
		}
		if (GetAsyncKeyState(VK_RETURN) & 0x0001)
		{
			if (m_SelectCnt == 0)
			{
				CSoundManager::PlaySE(CSoundManager::SE_StartGame);

				m_Switch = CGame::GameMain;    //ゲームメインへ遷移.
			}
			else if (m_SelectCnt == 1)
			{
				CSoundManager::PlaySE(CSoundManager::SE_Start);
				m_Switch = CGame::Ranking;
			}
			else if (m_SelectCnt == 2)
			{
				CSoundManager::PlaySE(CSoundManager::SE_Start);
				//ウィンドウを閉じる通知を送る.
				PostMessage(m_pGameWnd->hWnd, WM_CLOSE, 0, 0);
			}
		}		break;
	}	//ゲームメイン画面の更新処理.
	case CGame::GameMain:
	{
		if (m_pBoss->status == CBoss::enCharaState::Dead)
		{
			m_pPlayer->GameEndPlayerMove();
		}

		m_Fade->Update();

		CSoundManager::Stop(CSoundManager::BGM_result);
		CSoundManager::PlayLoop(CSoundManager::BGM_Boss);

		if (m_Fade->FadeEnd() == false)
		{
			m_pPlayer->Gamestartmove();
		}

		if (m_Fade->FadeEnd() == true)
		{

			//背景スクロール処理.
			if (m_back_y > -WND_H)
			{
				m_back_y -= 2;    //スクロール値を減らす.
			}
			else
			{
				m_back_y = WND_H;    //初期値に戻す.
			}

			//プレイヤー動作.
			m_pPlayer->Update();

			//アイテムエネミー動作.
			m_pItemEnemy->Update();

			//プレイヤー弾動作.
			m_pPlayerBullet->Update();

			//プレイヤー必殺動作.
			m_pPlayerSpecial->Update();

			//プレイヤーライフ動作.
			m_pPlayerLife->Update();

			m_pPhaselist->Update(m_pEnemymanager);

			m_pEnemymanager->SetPlayerPos(m_pPlayer->GetPosition());

			m_pEnemymanager->Update();

			//ボム動作.
			m_pBom->Update();

			//BOSSを呼び出す処理.
			if (m_pPhaselist->Phase1 == 2)
			{

				if (m_Fade->GetBossFadeStart() == false)
				{
					m_Fade->BossFadeUpdate1();

				}

				if (m_Fade->GetBossFadeStart() == true)
				{
					m_Fade->BossFadeUpdate2();
					m_pBoss->PlayerPos(m_pPlayer->GetPosition());
				}

				if (m_BossInterfase->m_timecnt <= 0)
				{
					if (timeflag == false)
					{
						m_pBoss->BossTimeDead();
						timeflag = true;
					}
				}

				if (m_pBoss->status == CBoss::enCharaState::Living)
				{
					if (m_pBoss->Bosslife <= 0)
					{
						CScoreManager::GetInstance()->AddScore(50000);
					}
				}
				//ボス動作.
				m_pBoss->Update();

				if (alppoint > 0)
				{
					alppoint -= 5;
				}
				else if (alppoint < 0)
				{
					alppoint = 0;
				}

			}

			//ボムヒットフラグをプレイヤーに渡す.
			m_pPlayer->bombend(m_pBom->Getbombendflag());

			//ボム使用回数をプレイヤーに渡す.
			m_pPlayer->bombrdy(m_pBom->GetBombcnt());


			if (m_pBoss->CannnonBflag() == true)
			{
				//ボス弾のポジションを設定.
				m_pCollisionResolver->SetBossBPosition(m_pBoss->GetgoB());
			}

			if (m_pBoss->CannnonAflag() == true)
			{
				//ボス弾のポジションを設定.
				m_pCollisionResolver->SetBossAPosition(m_pBoss->GetgoA());
			}

			m_pCollisionResolver->SetEnemymanager(m_pEnemymanager);

			//当たり判定処理.
			m_pCollisionResolver->Update();

			if (m_pBoss->status == CBoss::enCharaState::Living)
			{
				m_BossInterfase->Update();
			}

			m_pStage->Update();

			if (m_pPlayer->GetPlayerState() == CPlayer::enCharaState::Dead)
			{
				GameOverFadeFlag = true;
			}

			if (GameOverFadeFlag == true)
			{
				m_Fade->GameOverFadeUpdate();
			}


			//プレイヤーが死んだらゲームオーバーへ遷移
			if (m_pPlayer->Getendtime() >= 60 * 2)
			{
				m_Switch = CGame::GameOver;    //ゲームオーバーへ遷移
			}
			//エンディングへ行く動作
			if (m_pPlayer->GetPlyaerGameEndMove() == true)
			{
				m_Fade->EndhingFadeUpdate();

				if (m_Fade->GetFadeFlag() == true)
				{
					ClearKey();
					m_Switch = CGame::Ending;    //エンディングへ遷移
					m_pResult->SetClearFlag(true);
				}
			}
		}
		break;
	}
		//エンディング画面の更新処理.
		case CGame::Ending:
		{
			//ボス戦のBGMを停止.
			CSoundManager::Stop(CSoundManager::BGM_Boss);
			//BGM_Bonusをループ再生.
			CSoundManager::PlayLoop(CSoundManager::BGM_result);

			if (GetAsyncKeyState(VK_RETURN) & 0x0001)
			{
				ClearKey();
				m_Switch = CGame::Result;    //リザルトへ
			}
			break;
		}
		//ゲームオーバー画面の更新処理.
		case CGame::GameOver:
		{
			//BGM_Bonusをループ再生.
			CSoundManager::Stop(CSoundManager::BGM_Boss);
			CSoundManager::PlayLoop(CSoundManager::BGM_result);

			if (GetAsyncKeyState(VK_RETURN) & 0x0001)
			{
				ClearKey();
				m_Switch = CGame::Result;    //リザルトへ
			}
			break;
		}
		//リザルト画面の更新処理
		case CGame::Result:
		{
			//BGM_Bonusをループ再生.
			CSoundManager::Stop(CSoundManager::BGM_Boss);
			CSoundManager::PlayLoop(CSoundManager::BGM_result);

			m_pResult->Update();

			//リザルトにタイムの情報を渡す
			m_pResult->SetTime(m_BossInterfase->GetTime());
			//リザルトにアイテムの情報を渡す
			m_pResult->SetBomb(m_BossInterfase->GetBomb());


			if (m_pResult->GetSumCntSteat() > 120)
			{
				if (GetAsyncKeyState(VK_RETURN) & 0x0001)
				{
					ClearKey();
					if (m_pResult->GetNewRankIndex() != -1)
					{
						ClearKey();
						m_Switch = CGame::Ranking2;
					}
					else
					{
						ClearKey();
						m_Switch = CGame::Title;
					}

					//ランクインしていたら順位をランキングへ渡す
					m_pRanking->Initialize(); // ファイルから最新を読み込む
					m_pRanking->SetNewRecordIndex(m_pResult->GetNewRankIndex());
				}
			}

			break;
		}		
		//ランキング画面の更新処理.
		case CGame::Ranking:
		{
			if (GetAsyncKeyState(VK_RETURN) & 0x0001)
			{
				CSoundManager::PlaySE(CSoundManager::SE_Back);

				ClearKey();
				m_Switch = CGame::Title;    //
			}
			break;
		}		case CGame::Ranking2:
		{
			if (GetAsyncKeyState(VK_RETURN) & 0x0001)
			{
				ClearKey();
				m_Switch = CGame::Title;    //
			}
			break;
		}
	}
}
	



//描画関数(画像の表示処理を行う).
void CGame::Draw()
{
	switch (m_Switch)
	{
		//タイトル画面.
		case CGame::Title:

		//タイトルの背景描画.
		m_pTItle->BBlt(0, 0, WND_W, PWND_H, 0, 0);

		//タイトルロゴ描画.
		m_Logo->Draw();

		break;

		case CGame::GameMain:
		{
			if (m_pPhaselist->Phase1 == 1)
			{
				m_pBackImg->BBlt(
					224, 0,            //表示位置x,y座標.
					PWND_W, WND_H,    //画像幅、高さ.
					0, m_back_y);    //元画像x,y座標.

				//背景の表示(サブスクロール).
				if (m_back_y < 0)
				{
					m_pBackImg->TransBlt(        //デバイスコンテキスト.
						224, 0,            //表示位置x,y座標.
						PWND_W, (-m_back_y),    //画像幅、高さ.
						0,                        //元画像x
						(WND_H * 2 + m_back_y));    // 元y座標.
				}

			}
			else if (m_pPhaselist->Phase1 == 2)
			{

				if (m_Fade->GetBossFadeStart() == true)
				{
					//ボスの背景画像
					m_pBossBackImg->BBlt(
						224, 0,            //表示位置x,y座標.
						PWND_W, WND_H,    //画像幅、高さ.
						0, m_back_y);    //元画像x,y座標.

					//背景の表示(サブスクロール).
					if (m_back_y < 0)
					{
						m_pBossBackImg->TransBlt(        //デバイスコンテキスト.
							224, 0,            //表示位置x,y座標.
							PWND_W, (-m_back_y),    //画像幅、高さ.
							0,                        //元画像x
							(WND_H * 2 + m_back_y));    // 元y座標.
					}
				}
				else
				{
					//ボスの背景画像
					m_pBackImg->BBlt(
						224, 0,            //表示位置x,y座標.
						PWND_W, WND_H,    //画像幅、高さ.
						0, m_back_y);    //元画像x,y座標.

					//背景の表示(サブスクロール).
					if (m_back_y < 0)
					{
						m_pBackImg->TransBlt(        //デバイスコンテキスト.
							224, 0,            //表示位置x,y座標.
							PWND_W, (-m_back_y),    //画像幅、高さ.
							0,                        //元画像x
							(WND_H * 2 + m_back_y));    // 元y座標.
					}
				}

				m_Fade->BossFadeDraw();

			}
			//必殺技描画.
			m_pPlayerSpecial->Draw(m_pCamera);

			//プレイヤー弾描画.
			m_pPlayerBullet->Draw(m_pCamera);

			if (m_pPhaselist->Phase1 >= 2)
			{
				m_pBoss->Draw(m_pCamera);
			}

			m_pEnemymanager->Draw(m_pCamera);

			if (m_pPhaselist->Phase1 >= 2)
			{
				m_pBoss->DrawCover(m_pCamera);
			}



			//ボム描画.
			m_pBom->Draw(m_pCamera);

			//アイテムエネミー描画.
			m_pItemEnemy->Draw(m_pCamera);


			//プレイヤー描画.
			m_pPlayer->Draw(m_pCamera);

			m_pBoss->HPDraw(m_pCamera);

			//画面左端描画.
			m_pbg2Img->BBlt(0, 0, WND_W, PWND_H, 0, 0);

			//画面右端描画.
			m_pbg2Img->BBlt(WND_W - 224, 0, WND_W, PWND_H, 0, 0);

			m_Fade->Draw();

			//UI
			if (m_pPhaselist->Phase1 == 1)
			{
				m_Interfase->Draw();
			}
			else if (m_pPhaselist->Phase1 == 2)
			{
				m_BossInterfase->Draw();
			}

			if (m_pPlayer->GetPlyaerGameEndMove() == true)
			{
				m_Fade->EndhingFadeDraw();
			}

			if (GameOverFadeFlag == true)
			{
				m_Fade->GameOverFadeDraw();
			}

			break;
		}

			//せれくと画面
		case CGame::Select:
		{
			m_pSelect->Draw();

			break;
		}

		//エンディング画面
		case CGame::Ending:
		{
			m_pEnding->Draw();

			break;
		}

		//ゲームオーバー画面    
		case CGame::GameOver:
		{
			m_pGameOver->Draw();

			break;
		}

		//リザルト画面
		case CGame::Result:
		{
			m_pResult->Draw();
			break;
		}

		//ランキング画面
		case CGame::Ranking:
		{
			m_pRanking->Draw();
			break;
		}

		//ランキング画面
		case CGame::Ranking2:
		{
			m_pRanking->Draw2();
			break;
		}
	}
}

//矩形同士の当たり判定.
bool CollisionDetection(
	int Ax, int Ay, int Aw, int Ah,	//矩形Aのx,y座標と幅高さ.
	int Bx, int By, int Bw, int Bh)	//矩形Bのx,y座標と幅高さ.
{
	//自機の弾と敵機の当たり判定.
	if( ( Ax <= Bx + Bw ) && ( Bx <= Ax + Aw ) &&
		( Ay <= By + Bh ) && ( By <= Ay + Ah ) )
	{
		//命中した時.
		return true;
	}
	//外れた時.
	return false;
}
