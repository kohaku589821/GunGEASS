#include "CPlayer.h"
#include"Global.h"
#include "CSoundManager.h"	//サウンドマネージャークラス.

CPlayer::CPlayer()
	: m_GroundPos	( PWND_H - 64 )
	, m_OldPosition	()
	, m_pRightflag	( false )		//右移動フラグ.
	, m_pLeftflag	( false )		//左移動フラグ.
	, m_pUpflag		( false )		//上移動フラグ.
	, m_pDownflag	( false )		//下移動フラグ.
	, m_ps_shotflag ()				//プレイヤーショットフラグ.		
	, Po			(nullptr)
	, specialposi	(nullptr)
	, Invinci		(nullptr)
	, m_bombhflag	( false )
	, m_GameEndMoveflag(false)
	, m_ps_cnt		()
	, m_pspe_cnt	()
	, m_Action		()
	, ExpAnimCnt	()
	, Gameendtime	()
	, m_invisibleokflag()
{	
	m_Position = VECTOR2(WND_W / 2 - 32, WND_H );
	m_MoveSpeed = 6;
	m_State = enCharaState::Living;
	m_LookingRight = true;
	m_FrameSplit.w = 64;
	m_FrameSplit.h = 64;
	m_FrameSplit.y = 0;
	m_GameEndMoveflag = false;
	m_invisibleokflag = false;
}

CPlayer::~CPlayer()
{
}

void CPlayer::InitializePlayer()
{
	m_Position  = VECTOR2(WND_W / 2 - 32, WND_H);
	m_State		= enCharaState::Living;
	m_bombhflag = false;
	m_FrameSplit.w = 64;
	m_FrameSplit.h = 64;
	m_FrameSplit.y = 0;
	Gameendtime = 0;
	ExpAnimCnt = 0;
	m_GameEndMoveflag = false;
	m_invisibleokflag = false;
}

//動作関数.
void CPlayer::Update()
{


	//ボスが撤退する又はボスが死亡している.
	if (Boss->status == CBoss::enCharaState::Dead)
	{
		//キャラクターを画面外へ移動.
		GameEndPlayerMove();
	}


	//登場時演出.
	if (m_State == enCharaState::Ready)
	{
		//画面内に入るまで移動.
		if (m_Position.y > WND_H - 128)
		{
			//キャラクターを一定の場所まであげる.
			m_Position.y -= 3;
		}
		else
		{
			//画面内に入ったら生存状態へ.
			m_State = enCharaState::Living;
		}
	}

	//死亡している.
	if (m_State == enCharaState::Dying)
	{
		++ExpAnimCnt;
		//アニメーション終了したら.
		if (ExpAnimCnt > 11 * 3)
		{
			//ライフが残っているか確認.
			if (Invinci->GetLife() > 0)
			{
				//リスポーン位置に移動.
				m_Position.x = WND_W / 2 - 32;
				m_Position.y = PWND_H + 64;
				//準備状態へ戻す.
				m_State = enCharaState::Ready;	//準備状態へ.
				ExpAnimCnt = 0;	//爆発アニメーションカウントを初期化.
			}
			//ライフが無ければ.
			if (Invinci->GetLife() == 0)
			{
				m_State = enCharaState::Dead;	//死亡状態へ.
			}
		}
	}
	//死亡状態だと.
	if (m_State == enCharaState::Dead)
	{
		Gameendtime++;
	}

	//プレイヤーが生きているかつボスが死んでいない.
	if (m_State == enCharaState::Living && Boss->status != CBoss::enCharaState::Dead)
	{
		m_ps_cnt -= 1;
		m_pspe_cnt -= 1;
		//移動処理.
		KeyInput();
	}

	//上移動処理.
	if (m_pUpflag == true)
	{
		if (m_pDownflag == false)
		{
			//斜め移動補正.
			if (m_pRightflag == true || m_pLeftflag == true)
			{
				m_Position.y -= m_MoveSpeed - 3;
			}
			//直線移動.
			else
			{
				if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
				{
					m_Position.y -= m_MoveSpeed - 3;
				}
				else
				m_Position.y -= m_MoveSpeed;
			}
		}
	}
	//下移動処理.
	if (m_pDownflag == true)
	{
		if (m_pUpflag == false)
		{
			if (m_pRightflag == true || m_pLeftflag == true)
			{
				m_Position.y += m_MoveSpeed - 3;
			}
			else
			{
				if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
				{
					m_Position.y += m_MoveSpeed - 3;
				}
				else
				m_Position.y += m_MoveSpeed;
			}
		}
	}
	//右移動処理.
	if (m_pRightflag == true)
	{ 
		//左移動していない場合.
		if (m_pLeftflag == false)
		{
			//斜め移動補正.
			if (m_pUpflag == true || m_pDownflag == true)
			{
				m_Position.x += m_MoveSpeed - 3;
			}
			//直線移動.
			else
			{
				if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
				{
					m_Position.x += m_MoveSpeed - 3;
				}
				else
				m_Position.x += m_MoveSpeed;
			}
		}
	}
	//左移動処理.
	if (m_pLeftflag == true)
	{
		if (m_pRightflag == false)
		{
			//斜め移動補正.
			if (m_pUpflag == true || m_pDownflag == true)
			{
				m_Position.x -= m_MoveSpeed - 3;
			}
			//直線移動.
			else
			{
				if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
				{
					m_Position.x -= m_MoveSpeed - 3;
				}
				else
				m_Position.x -= m_MoveSpeed;
			}
		}
	}
	//移動フラグリセット.
	m_pUpflag = false;
	m_pDownflag = false;
	m_pRightflag = false;
	m_pLeftflag = false;

}



void CPlayer::bombend(bool bomb)
{
	if (bomb == true)
	{
		m_bombhflag = false;
	}
}

void CPlayer::bombrdy(int bombcnt)
{
	//プレイヤーが死亡中でない.
	if (m_State != enCharaState::Dying )
	{
		//プレイヤーが死んではない
		if(m_State != enCharaState::Dead)
		{ 
			//爆弾所持数がある.
			if (bombcnt > 0)
			{
				if (GetAsyncKeyState('X') & 0x8000)
				{
					if (m_bombhflag == false)
					{
						m_bombhflag = true;
					}

				}
			}
		}
	}
}
//描画関数.
void CPlayer::Draw(CCamera* pCamera)

{
	m_FrameSplit.w = 64;
	m_FrameSplit.h = 64;
	m_FrameSplit.y = 0;

	//無敵状態の描画.
	if (Invinci->GetInvincible() == true )
	{
		if (Invinci->GetLife() != 0)
		{
			m_FrameCounter++;
			if (m_FrameCounter >= 7)
			{
				m_FrameSplit.y += m_FrameSplit.h;
				m_FrameCounter = 0;
			}
		}
	}
	//無敵状態の描画.
	if ( specialposi->GetSpecialInvincible() == true)
	{
		if (Invinci->GetLife() != 0)
		{
			m_FrameCounter++;
			if (m_FrameCounter >= 10)
			{
				m_FrameSplit.y += 400;
				m_FrameCounter = 0;
			}
		}
	}

	if (m_FrameSplit.y / m_FrameSplit.h < 1)
	{
		m_FrameSplit.y = 0;	//アニメーション開始位置(0コマ目)に戻す.
	}

	if (m_State == enCharaState::Living || m_State == enCharaState::Ready)
	{
		m_pImg->TransBlt(
			m_Position.x,		//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			m_FrameSplit.w,		//画像幅
			m_FrameSplit.h,		//画像高さ.
			0,					//元画像x座標.
			m_FrameSplit.y);	//元画像y座標.
	}
	if (m_State == enCharaState::Dying)
	{
		m_pImg->TransBlt(
			m_Position.x,		//表示位置x座標.
			m_Position.y,		//表示位置y座標.
			m_FrameSplit.w,		//画像幅
			m_FrameSplit.h,		//画像高さ.
			(ExpAnimCnt / 3) * 64, 2048);
	}
}



//動作処理.
void CPlayer::KeyInput()
{
	//必殺技使用.
	if (specialposi->GetSpecialpoint() >= 100)
	{
		if (GetAsyncKeyState(VK_SPACE) & 0x8000)
		{
			CSoundManager::PlaySE(CSoundManager::SE_Special);
			specialposi->Start(m_Position);

		}
	}
	//必殺技使用中でない場合.
	if (specialposi->GetSpecialflag() == false)
	{
		//Z.
		if (m_ps_cnt <= 0)
		{
			//弾を発射する.
			if (GetAsyncKeyState('Z') & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
			{

				Po->Start(m_Position);
				m_ps_cnt = 10;
			}
		}
		if (GetAsyncKeyState(VK_DOWN) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
		{
			//逆キーストッピング用.
		}
		else
		{
			//↑.
			if (GetAsyncKeyState(VK_UP) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
			{
				if (m_Position.y > 4)
				{
					m_pUpflag = true;		//移動可能に.
				}
			}
		}
		//↑.
		if (GetAsyncKeyState(VK_UP) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
		{
			//逆キーストッピング用.
		}
		else
		{
			//↓.
			if (GetAsyncKeyState(VK_DOWN) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
			{

				if (m_Position.y < PWND_H - 70)
				{
					m_pDownflag = true;		//移動可能に.
				}

			}
		}
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
		{
			//逆キーストッピング用.
		}
		else
		{
			//←.
			if (GetAsyncKeyState(VK_LEFT) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
			{

				if (m_Position.x > 230)
				{
					m_pLeftflag = true;	//移動可能に.
				}
			}
		}
		if (GetAsyncKeyState(VK_LEFT) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
		{
			//逆キーストッピング用.
		}
		else
		{
			//→.
			if (GetAsyncKeyState(VK_RIGHT) & 0x8000)//0x0001[遅延連射], 0x8000[即連射].
			{

				if (m_Position.x < PWND_W + 154)
				{
					m_pRightflag = true;	//移動可能に.
				}
			}
		}
	}
}

void CPlayer::GetPlayerHit()
{
	CSoundManager::PlaySE(CSoundManager::SE_Pexplosion);
	m_State = enCharaState::Dying;
	m_invisibleokflag = true;
}

void CPlayer::GameEndPlayerMove()
{
	if (m_Position.y > -96)
	{
		m_Position.y -= 1.5;
	}
	else
	{
		m_GameEndMoveflag = true;
	}
}

void CPlayer::Playerinvisibleokfalse()
{
	m_GameEndMoveflag = false;
}

void CPlayer::Gamestartmove()
{
	m_Position.y -= 1.5;
}

void CPlayer::Bombdead()
{
	m_bombhflag = false;
}

