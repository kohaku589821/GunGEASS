#include "CCollisionResolver.h"
#include "CScoreManager.h"

CCollisionResolver::CCollisionResolver()
	:	m_pPlayer		(nullptr)
	,	m_pEnemy2		()
	,	m_pBoss			(nullptr)
	,	m_pHitJudgment	(nullptr)
	,	PPosi			(nullptr)
	,	PBulletPosi		(nullptr)
	,	m_pPlayerBullet	(nullptr)
	,	 PLife			(nullptr)
	,	PInvincible		(nullptr)
	,	specialposi		(nullptr)
	,	ItemEnemy		(nullptr)
	,	m_pBossBPosition(nullptr)
	,	m_pEnemymanager(nullptr)
	,	m_pbomb			()
	,	Item			()

{

}

CCollisionResolver::~CCollisionResolver()
{

}

void CCollisionResolver::SetBossBPosition(CCannonB* Position)
{
	if (PPosi->GetPlayerState() == CPlayer::enCharaState::Living)
	{
		for (int i = 0; i < 20; i++)
		{
			if (specialposi->GetSpecialInvincicnt() == false)
			{
				if (m_pbomb->Bombnow() == false)
				{
					//プレイヤーとボス弾Bの当たり判定.
					if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
						{ Position->GetBulletPosi(i).x,Position->GetBulletPosi(i).y,
						Position->GetSize(i).x,Position->GetSize(i).y }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();
								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
			}
		}
	}
}

void CCollisionResolver::SetBossAPosition(CCannonA* Position)
{
	if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
	{

		for (int i = 0; i < 300; i++)
		{
			if (specialposi->GetSpecialInvincicnt() == false)
			{
				if (m_pbomb->Bombnow() == false)
				{

					//プレイヤーとボス弾Aの当たり判定.
					if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
						{ Position->GetBulletPosi(i).x,Position->GetBulletPosi(i).y,16,16 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();

								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
			}
		}
	}
}

void CCollisionResolver::Create()
{
	
}

void CCollisionResolver::Update()
{
	//アイテムエネミー関連の当たり判定.
	itemEnemyCollision();

	//ボス関連の当たり判定.
	BossCollision();
	
	//エネミー関連の当たり判定.
	EnemyCollision();
	
	//ボムの当たり判定
	BombCollision(m_pBoss->GetgoA(), m_pBoss->GetgoB());

	//必殺技の当たり判定
	SpecialCollision();

}

void CCollisionResolver::itemEnemyCollision()
{
	if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
	{
		//アイテムエネミーが生存中なら.
		if (ItemEnemy->GetItemEnemyState() == CItemEnemy::enCharaState::Living)
		{
			if (specialposi->GetSpecialInvincicnt() == false)
			{
				if (m_pbomb->Bombnow() == false)
				{
					//プレイヤーとアイテムエネミーの当たり判定.
					if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
						{ ItemEnemy->GetItemEnemyPosi().x,ItemEnemy->GetItemEnemyPosi().y,38,38 }))
					{
						//アイテムエネミーとプレイヤーの当たり判定発生処理.
						ItemEnemy->GetItemEnemyHit();
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();

								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}

				//自機の弾のMax分処理.
				for (int i = 0; i < PS_MAX; i++)
				{
					//プレイヤーの弾が発射中.
					if (PBulletPosi->GetPBulletstartflag(i) == true)
					{
						//プレイヤー弾とアイテムエネミーの当たり判定.
						if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y,16,16 },
							{ ItemEnemy->GetItemEnemyPosi().x,ItemEnemy->GetItemEnemyPosi().y,38,38 }))
						{
							//アイテムエネミーとプレイヤー弾の当たり判定発生処理.
							ItemEnemy->GetItemEnemyHit();
							PBulletPosi->GetEnemyHit(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->ItemEnemyDead();
							}
						}
					}
				}
				//自機の弾のMax分処理.
				for (int i = 0; i < PS_MAX2; i++)
				{
					//プレイヤーの弾2が発射中.
					if (PBulletPosi->GetPBulletstartflag2(i) == true)
					{

						//プレイヤー弾2とアイテムエネミーの当たり判定.
						if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y,16,16 },
							{ ItemEnemy->GetItemEnemyPosi().x,ItemEnemy->GetItemEnemyPosi().y,38,38 }))
						{
							//アイテムエネミーとプレイヤー弾2の当たり判定発生処理.
							ItemEnemy->GetItemEnemyHit();
							PBulletPosi->GetEnemyHit2(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->ItemEnemyDead();
							}
						}
					}
				}
			}
		}
		//アイテムが出現中なら.
		if (Item->GetItemState() == CItemEnemy::enCharaState::itemLiving)
		{
			//プレイヤーとアイテムの当たり判定.
			if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
				{ Item->GetItemPos().x,Item->GetItemPos().y,32,32 }))
			{
				//アイテムエネミーとプレイヤーの当たり判定発生処理.

				ItemEnemy->ItemHit();
				m_pbomb->Bomblife();
			}
		}
	}
}

void CCollisionResolver::BossCollision()
{
	if (m_pBoss->status == CBoss::enCharaState::Living)
	{
		if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
		{

			for (int i = 0; i < PS_MAX; i++)
			{
				if (PBulletPosi->GetPBulletstartflag(i) == true)
				{
					//プレイヤー弾とボス下の当たり判定.
					if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y,16,16 },
						{ WND_W / 2 - 52 * 2.5 , 0 , 104 * 2.5 , 90 * 2.5 }))
					{
						////エネミーとプレイヤー弾の当たり判定発生処理.

						//ボスにダメージを与える.
						m_pBoss->BossDamage(1.5);
						CScoreManager::GetInstance()->AddScore(30);

						PBulletPosi->GetEnemyHit(i);

						if (specialposi->GetSpecialpoint() <= 100)
						{
							specialposi->EnemyHitspecialup();
						}
					}
				}
			}
			for (int i = 0; i < PS_MAX2; i++)
			{
				if (PBulletPosi->GetPBulletstartflag2(i) == true)
				{
					//プレイヤー弾2とボス下の当たり判定.
					if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 },
						{ WND_W / 2 - 52 * 2.5, 0 ,104 * 2.5,90 * 2.5 }))
					{
						//ボスにダメージを与える.
						m_pBoss->BossDamage(1.5);
						CScoreManager::GetInstance()->AddScore(30);

						//プレイヤー弾の当たり判定発生処理.
						PBulletPosi->GetEnemyHit2(i);

						if (specialposi->GetSpecialpoint() <= 100)
						{
							specialposi->EnemyHitspecialup();
						}
					}
				}
			}
			for (int i = 0; i < PS_MAX; i++)
			{
				//プレイヤーの弾が発射中.
				if (PBulletPosi->GetPBulletstartflag(i) == true)
				{
					//プレイヤー弾とボス上の当たり判定.
					if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y,16,16 },
						{ WND_W / 2 - 84 * 2.5 , 0 ,168 * 2.5,46 * 2.5 }))
					{

						//ボスにダメージを与える.
						m_pBoss->BossDamage(1.5);
						CScoreManager::GetInstance()->AddScore(30);

						PBulletPosi->GetEnemyHit(i);

						if (specialposi->GetSpecialpoint() <= 100)
						{
							specialposi->EnemyHitspecialup();
						}
					}
				}
			}

			for (int i = 0; i < PS_MAX2; i++)
			{
				if (PBulletPosi->GetPBulletstartflag2(i) == true)
				{
					//プレイヤー弾2とボス上の当たり判定.
					if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 },
						{ WND_W / 2 - 84 * 2.5 , 0 ,168 * 2.5,46 * 2.5 }))
					{


						//ボスにダメージを与える.
						m_pBoss->BossDamage(1.5);
						CScoreManager::GetInstance()->AddScore(30);

						PBulletPosi->GetEnemyHit2(i);

						if (specialposi->GetSpecialpoint() <= 100)
						{
							specialposi->EnemyHitspecialup();
						}
					}
				}
			}
			if (specialposi->GetSpecialInvincicnt() == false)
			{
				if (m_pbomb->Bombnow() == false)
				{
					//プレイヤーとボス上の当たり判定.
					if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
						{ WND_W / 2 - 84 * 2.5 , 0 ,168 * 2.5,46 * 2.5 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();

								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				
				//プレイヤーとボス下の当たり判定.
				if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
					{ WND_W / 2 - 52 * 2.5, 0 ,104 * 2.5,90 * 2.5 }))
				{

					//プレイヤーが無敵中でなければ.
					if (PInvincible->GetInvincible() == false)
					{
						//Lifeが残っている.
						if (PLife->GetLife() > 0)
						{
							//プレイヤーのライフを減らす
							PPosi->GetPlayerHit();

							if (PPosi->Getinvisibleokflag() == true)
							{
								PLife->PlayerLiving();
								PPosi->Playerinvisibleokfalse();

							}
						}
						//Lifeが残っていない.
						if (PLife->GetLife() == 0)
						{
							//プレイヤーを死亡状態に
							PPosi->GetPlayerHit();
						}
					}
				}
			}
				//ボスキャノンCが出現中なら.
				if (m_pBoss->CannnonCLeftflag() == true)
				{
					//プレイヤーとボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCLeftpos().x + 20,m_pBoss->GetCannonCLeftpos().y,30 * 2.5,55 * 2.5 },
						{ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();

								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
				for (int i = 0; i < PS_MAX; i++)
				{
					//プレイヤーの弾が発射中.
					if (PBulletPosi->GetPBulletstartflag(i) == true)
					{
						//プレイヤー弾とボスキャノンCの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCLeftpos().x + 20,m_pBoss->GetCannonCLeftpos().y,30 * 2.5,55 * 2.5 },
							{ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonCLeftLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}

				for (int i = 0; i < PS_MAX2; i++)
				{
					if (PBulletPosi->GetPBulletstartflag2(i) == true)
					{
						//プレイヤー弾2とボスキャノンCの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCLeftpos().x + 20,m_pBoss->GetCannonCLeftpos().y,30 * 2.5,55 * 2.5 },
							{ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonCLeftLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit2(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}
			}


			//ボスキャノンBが出現中なら.
			if (m_pBoss->CannnonBflag() == true)
			{
				if (m_pbomb->Bombnow() == false)
				{

					//プレイヤーとボスキャノンBの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonBpos().x + 20,m_pBoss->GetCannonBpos().y,30 * 2.5,55 * 2.5 },
						{ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();

								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
				for (int i = 0; i < PS_MAX; i++)
				{
					//プレイヤーの弾が発射中.
					if (PBulletPosi->GetPBulletstartflag(i) == true)
					{
						//プレイヤー弾とボスキャノンBの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonBpos().x + 20,m_pBoss->GetCannonBpos().y,30 * 2.5,55 * 2.5 },
							{ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonBLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}

				for (int i = 0; i < PS_MAX2; i++)
				{
					if (PBulletPosi->GetPBulletstartflag2(i) == true)
					{
						//プレイヤー弾2とボスキャノンBの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonBpos().x + 20,m_pBoss->GetCannonBpos().y,30 * 2.5,55 * 2.5 },
							{ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonBLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit2(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}
			}


			//ボスキャノンCが出現中なら.
			if (m_pBoss->CannnonCRightflag() == true)
			{
				if (m_pbomb->Bombnow() == false)
				{
					//プレイヤーとボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCRightpos().x + 20,m_pBoss->GetCannonCRightpos().y,30 * 2.5,55 * 2.5 },
						{ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();
								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
				for (int i = 0; i < PS_MAX; i++)
				{
					//プレイヤーの弾が発射中.
					if (PBulletPosi->GetPBulletstartflag(i) == true)
					{
						//プレイヤー弾とボスキャノンCの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCRightpos().x + 20,m_pBoss->GetCannonCRightpos().y,30 * 2.5,55 * 2.5 },
							{ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y ,16,16 }))
						{
							CScoreManager::GetInstance()->AddScore(30);

							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonCRightLife(1.5);
							PBulletPosi->GetEnemyHit(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}

				for (int i = 0; i < PS_MAX2; i++)
				{
					if (PBulletPosi->GetPBulletstartflag2(i) == true)
					{
						//プレイヤー弾2とボスキャノンCの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCRightpos().x + 20,m_pBoss->GetCannonCRightpos().y,30 * 2.5,55 * 2.5 },
							{ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonCRightLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit2(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}
			}
			//ボスキャノンAが出現中なら.
			if (m_pBoss->CannnonAflag() == true)
			{
				if (m_pbomb->Bombnow() == false)
				{
					//プレイヤーとボスキャノンAの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposLeft().x + 10,m_pBoss->GetCannonAposLeft().y,10 * 2.5,60 * 2.5 },
						{ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();
								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
				for (int i = 0; i < PS_MAX; i++)
				{
					//プレイヤーの弾が発射中.
					if (PBulletPosi->GetPBulletstartflag(i) == true)
					{
						//プレイヤー弾とボスキャノンAの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposLeft().x + 10,m_pBoss->GetCannonAposLeft().y,10 * 2.5,60 * 2.5 },
							{ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonALeftLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}

				for (int i = 0; i < PS_MAX2; i++)
				{
					if (PBulletPosi->GetPBulletstartflag2(i) == true)
					{
						//プレイヤー弾2とボスキャノンAの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposLeft().x + 10,m_pBoss->GetCannonAposLeft().y,10 * 2.5,60 * 2.5 },
							{ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonALeftLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit2(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}
				if (m_pbomb->Bombnow() == false)
				{
					//プレイヤーとボスキャノンAの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposRight().x + 10,m_pBoss->GetCannonAposRight().y,8 * 2.5,60 * 2.5 },
						{ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 }))
					{
						//プレイヤーが無敵中でなければ.
						if (PInvincible->GetInvincible() == false)
						{
							//Lifeが残っている.
							if (PLife->GetLife() > 0)
							{
								//プレイヤーのライフを減らす
								PPosi->GetPlayerHit();

								if (PPosi->Getinvisibleokflag() == true)
								{
									PLife->PlayerLiving();
									PPosi->Playerinvisibleokfalse();

								}
							}
							//Lifeが残っていない.
							if (PLife->GetLife() == 0)
							{
								//プレイヤーを死亡状態に
								PPosi->GetPlayerHit();
							}
						}
					}
				}
				for (int i = 0; i < PS_MAX; i++)
				{
					//プレイヤーの弾が発射中.
					if (PBulletPosi->GetPBulletstartflag(i) == true)
					{
						//プレイヤー弾とボスキャノンAの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposRight().x + 10,m_pBoss->GetCannonAposRight().y,8 * 2.5,60 * 2.5 },
							{ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonARightLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}
				for (int i = 0; i < PS_MAX2; i++)
				{
					if (PBulletPosi->GetPBulletstartflag2(i) == true)
					{
						//プレイヤー弾2とボスキャノンAの当たり判定.
						if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposRight().x + 10,m_pBoss->GetCannonAposRight().y,8 * 2.5,60 * 2.5 },
							{ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y ,16,16 }))
						{
							//ボスにダメージを与える.
							m_pBoss->BossDamage(1.5);
							m_pBoss->DawnCannonARightLife(1.5);
							CScoreManager::GetInstance()->AddScore(30);

							PBulletPosi->GetEnemyHit2(i);

							if (specialposi->GetSpecialpoint() <= 100)
							{
								specialposi->EnemyHitspecialup();
							}
						}
					}
				}

			}
		}
	}
}

void CCollisionResolver::EnemyCollision()
{
	if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
	{
		if (m_pBoss->status == CBoss::enCharaState::Living || m_pBoss->status == CBoss::enCharaState::Ready)
		{
			for (int E = 0; E < m_pEnemymanager->EnemyMax; E++)
			{
				if (m_pEnemymanager->nullEnmeyA(E) == true)
				{
					if (specialposi->GetSpecialInvincicnt() == false)
					{
						if (m_pbomb->Bombnow() == false)
						{
							if (m_pEnemymanager->EnemyAState(E) == Enemy1::enCharaState::Living)
							{

								//プレイヤーとエネミー1の当たり判定.
								if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
									{ m_pEnemymanager->EnmeyApos(E).x,m_pEnemymanager->EnmeyApos(E).y,48,48 }))
								{
									//プレイヤーが無敵中でなければ.
									if (PInvincible->GetInvincible() == false)
									{
										//Lifeが残っている.
										if (PLife->GetLife() > 0)
										{
											//プレイヤーのライフを減らす
											PPosi->GetPlayerHit();

											if (PPosi->Getinvisibleokflag() == true)
											{
												PLife->PlayerLiving();
												PPosi->Playerinvisibleokfalse();

											}
										}
										//Lifeが残っていない.
										if (PLife->GetLife() == 0)
										{
											//プレイヤーを死亡状態に
											PPosi->GetPlayerHit();
										}
									}
								}
							}
						}
					}

					if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
					{
						if (specialposi->GetSpecialInvincicnt() == false)
						{
							if (m_pbomb->Bombnow() == false)
							{
								for (int B = 0; B < 20; B++)
								{
									//プレイヤーとエネミー1弾の当たり判定.
									if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 21,PPosi->GetPosition().y + 25,22,22 },
										{ m_pEnemymanager->EnemyAShotpos(E,B).x,m_pEnemymanager->EnemyAShotpos(E,B).y,16,16 }))
									{
										//プレイヤーが無敵中でなければ.
										if (PInvincible->GetInvincible() == false)
										{
											//Lifeが残っている.
											if (PLife->GetLife() > 0)
											{
												//プレイヤーのライフを減らす
												PPosi->GetPlayerHit();

												if (PPosi->Getinvisibleokflag() == true)
												{
													PLife->PlayerLiving();
													PPosi->Playerinvisibleokfalse();

												}
											}
											//Lifeが残っていない.
											if (PLife->GetLife() == 0)
											{
												//プレイヤーを死亡状態に
												PPosi->GetPlayerHit();
											}
										}
									}
								}
							}
						}
					}
				}
				if (m_pEnemymanager->nullEnmeyAShot(E) == true) {
					//自機の弾のMax分処理.
					for (int i = 0; i < PS_MAX; i++)
					{
						//プレイヤーの弾が発射中.
						if (PBulletPosi->GetPBulletstartflag(i) == true)
						{
							//プレイヤー弾とエネミー1の当たり判定.
							if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y,16,16 },
								{ m_pEnemymanager->EnmeyApos(E).x,m_pEnemymanager->EnmeyApos(E).y,48,48 }))
							{
								//アイテムエネミーとプレイヤー弾の当たり判定発生処理.
								PBulletPosi->GetEnemyHit(i);
								CScoreManager::GetInstance()->AddScore(30);

								//ダメージを与える.
								m_pEnemymanager->EnemyADamage(E, 1);

								if (specialposi->GetSpecialpoint() <= 100)
								{
									specialposi->EnemyHitspecialup();
								}
							}
						}
					}
					//自機の弾のMax分処理.
					for (int i = 0; i < PS_MAX2; i++)
					{
						//プレイヤーの弾2が発射中.
						if (PBulletPosi->GetPBulletstartflag2(i) == true)
						{
							//プレイヤー弾2とアイテムエネミーの当たり判定.
							if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y,16,16 },
								{ m_pEnemymanager->EnmeyApos(E).x,m_pEnemymanager->EnmeyApos(E).y,48,48 }))
							{
								//アイテムエネミーとプレイヤー弾2の当たり判定発生処理.
								PBulletPosi->GetEnemyHit2(i);

								CScoreManager::GetInstance()->AddScore(30);

								//ダメージを与える.
								m_pEnemymanager->EnemyADamage(E, 1);

								if (specialposi->GetSpecialpoint() <= 100)
								{
									specialposi->EnemyHitspecialup();
								}
							}
						}
					}
				}
				//エネミーBが存在していれば.
				if (m_pEnemymanager->nullEnemyB(E) == true)
				{
					//無敵時間中でなければ.
					if (specialposi->GetSpecialInvincicnt() == false)
					{
						if (m_pbomb->Bombnow() == false)
						{
							if (m_pEnemymanager->EnemyBState(E) == Enemy2::enCharaState::Living)
							{
								//プレイヤーとエネミー2の当たり判定.
								if (m_pHitJudgment->SquareSquare({ PPosi->GetPosition().x + 23,PPosi->GetPosition().y + 25,22,22 },
									{ m_pEnemymanager->EnmeyBpos(E).x,m_pEnemymanager->EnmeyBpos(E).y,32,32 }))
								{
									//プレイヤーが無敵中でなければ.
									if (PInvincible->GetInvincible() == false)
									{
										//Lifeが残っている.
										if (PLife->GetLife() > 0)
										{
											//プレイヤーのライフを減らす
											PPosi->GetPlayerHit();

											if (PPosi->Getinvisibleokflag() == true)
											{
												PLife->PlayerLiving();
												PPosi->Playerinvisibleokfalse();

											}
										}
										//Lifeが残っていない.
										if (PLife->GetLife() == 0)
										{
											//プレイヤーを死亡状態に
											PPosi->GetPlayerHit();
										}
									}
								}
							}
						}
						//自機の弾のMax分処理.
						for (int i = 0; i < PS_MAX; i++)
						{
							//プレイヤーの弾が発射中.
							if (PBulletPosi->GetPBulletstartflag(i) == true)
							{
								//プレイヤー弾とエネミー1の当たり判定.
								if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi(i).x,PBulletPosi->GetPBulletPosi(i).y,16,16 },
									{ m_pEnemymanager->EnmeyBpos(E).x,m_pEnemymanager->EnmeyBpos(E).y,32,32 }))
								{
									//アイテムエネミーとプレイヤー弾の当たり判定発生処理.
									PBulletPosi->GetEnemyHit(i);

									CScoreManager::GetInstance()->AddScore(30);

									//ダメージを与える.
									m_pEnemymanager->EnemyBDamage(E, 1);

									if (specialposi->GetSpecialpoint() <= 100)
									{
										specialposi->EnemyHitspecialup();
									}
								}
							}
						}
						//自機の弾のMax分処理.
						for (int i = 0; i < PS_MAX2; i++)
						{
							//プレイヤーの弾2が発射中.
							if (PBulletPosi->GetPBulletstartflag2(i) == true)
							{
								//プレイヤー弾2とアイテムエネミーの当たり判定.
								if (m_pHitJudgment->SquareSquare({ PBulletPosi->GetPBulletPosi2(i).x,PBulletPosi->GetPBulletPosi2(i).y,16,16 },
									{ m_pEnemymanager->EnmeyBpos(E).x,m_pEnemymanager->EnmeyBpos(E).y,32,32 }))
								{
									//アイテムエネミーとプレイヤー弾2の当たり判定発生処理.
									PBulletPosi->GetEnemyHit2(i);
									CScoreManager::GetInstance()->AddScore(30);
									//ダメージを与える.
									m_pEnemymanager->EnemyBDamage(E, 1);

									if (specialposi->GetSpecialpoint() <= 100)
									{
										specialposi->EnemyHitspecialup();
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

void CCollisionResolver::SpecialCollision()
{
	//アイテムエネミーの必殺技判定.
	if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
	{
		//アイテムエネミーが生存中なら.
		if (ItemEnemy->GetItemEnemyState() == CItemEnemy::enCharaState::Living)
		{
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//プレイヤー必殺とアイテムエネミーの当たり判定.
				if (m_pHitJudgment->SquareSquare({ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 },
					{ ItemEnemy->GetItemEnemyPosi().x,ItemEnemy->GetItemEnemyPosi().y,38,38 }))
				{
					//エネミーとプレイヤー弾の当たり判定発生処理.
					ItemEnemy->GetItemEnemyHit();
				}
			}
		}

		//ボスの必殺技判定.
		if (m_pBoss->status == CBoss::enCharaState::Living)
		{
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ.
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボス上の当たり判定.
					if (m_pHitJudgment->SquareSquare({ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 },
						{ WND_W / 2 - 84 * 2.5 , 0 ,168 * 2.5,46 * 2.5 }))
					{
						CScoreManager::GetInstance()->AddScore(100);
						m_pBoss->BossDamage(150);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).
						specialposi->SpecialHitjudge();
					}
				}
			}
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボス下の当たり判定.
					if (m_pHitJudgment->SquareSquare({ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 },
						{ WND_W / 2 - 52 * 2.5, 0 ,104 * 2.5,90 * 2.5 }))
					{
						CScoreManager::GetInstance()->AddScore(100);
						m_pBoss->BossDamage(150);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).
						specialposi->SpecialHitjudge();
					}
				}
			}


		}
		//ボスキャノンAが出現中なら.
		if (m_pBoss->CannnonAflag() == true)
		{
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ.
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposLeft().x + 10,m_pBoss->GetCannonAposLeft().y,10 * 2.5,55 * 2.5 },
						{ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 }))
					{
						CScoreManager::GetInstance()->AddScore(150);
						m_pBoss->BossDamage(150);
						m_pBoss->DawnCannonALeftLife(100);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).
						specialposi->SpecialHitjudge();
					}
				}
			}
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ.
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonAposRight().x + 10,m_pBoss->GetCannonAposRight().y,8 * 2.5,55 * 2.5 },
						{ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 }))
					{
						CScoreManager::GetInstance()->AddScore(150);
						m_pBoss->BossDamage(150);
						m_pBoss->DawnCannonARightLife(100);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).
						specialposi->SpecialHitjudge();
					}
				}
			}
		}

		//ボスキャノンCが出現中なら.
		if (m_pBoss->CannnonCLeftflag() == true)
		{
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ.
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCLeftpos().x + 20,m_pBoss->GetCannonCLeftpos().y,30 * 2.5,55 * 2.5 },
						{ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 }))
					{
						CScoreManager::GetInstance()->AddScore(150);
						m_pBoss->BossDamage(150);
						m_pBoss->DawnCannonCLeftLife(100);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).
						specialposi->SpecialHitjudge();
					}
				}
			}

		}
		//ボスキャノンBが出現中なら.
		if (m_pBoss->CannnonBflag() == true)
		{
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ.
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonBpos().x + 20,m_pBoss->GetCannonBpos().y,30 * 2.5,55 * 2.5 },
						{ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 }))
					{
						CScoreManager::GetInstance()->AddScore(150);

						m_pBoss->BossDamage(150);
						m_pBoss->DawnCannonBLife(150);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).
						specialposi->SpecialHitjudge();
					}
				}
			}
		}
		//ボスキャノンCが出現中なら.
		if (m_pBoss->CannnonCRightflag() == true)
		{
			//プレイヤーが必殺技発動中.
			if (specialposi->GetSpecialflag() == true)
			{
				//必殺技がまだ命中していなければ.
				if (specialposi->GetSpecialHitflag() == false)
				{
					//プレイヤー必殺技とボスキャノンCの当たり判定.
					if (m_pHitJudgment->SquareSquare({ m_pBoss->GetCannonCRightpos().x + 20,m_pBoss->GetCannonCRightpos().y,30 * 2.5,55 * 2.5 },
						{ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 }))
					{
						CScoreManager::GetInstance()->AddScore(150);

						m_pBoss->BossDamage(150);
						m_pBoss->DawnCannonCRightLife(100);
						//エネミーとプレイヤー弾の当たり判定発生処理(お試し処理中).

						specialposi->SpecialHitjudge();
					}
				}
			}

		}
		for (int E = 0; E < m_pEnemymanager->EnemyMax; E++)
		{
			if (m_pEnemymanager->nullEnmeyA(E) == true)
			{
				//プレイヤーが必殺技発動中.
				if (specialposi->GetSpecialflag() == true)
				{
					if (m_pEnemymanager->HitEnemyA(E) == false)
					{
						//プレイヤー必殺とエネミー1の当たり判定.
						if (m_pHitJudgment->SquareSquare({ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 },
							{ m_pEnemymanager->EnmeyApos(E).x,m_pEnemymanager->EnmeyApos(E).y,48,48 }))
						{
							CScoreManager::GetInstance()->AddScore(150);
							//エネミーとプレイヤー弾の当たり判定発生処理.
							m_pEnemymanager->EnemyADamage(E, 10);
							m_pEnemymanager->AtacckHitA(E);
						}
					}
				}
			}

			//エネミーBが存在していれば.
			if (m_pEnemymanager->nullEnemyB(E) == true)
			{
				//プレイヤーが必殺技発動中.
				if (specialposi->GetSpecialflag() == true)
				{
					//必殺技がまだ命中していなければ.
					if (m_pEnemymanager->HitEnemyB(E) == false)
					{
						//プレイヤー必殺とエネミー1の当たり判定.
						if (m_pHitJudgment->SquareSquare({ specialposi->GetSpecialpos().x + 6,specialposi->GetSpecialpos().y,150,2000 },
							{ m_pEnemymanager->EnmeyBpos(E).x,m_pEnemymanager->EnmeyBpos(E).y,48,48 }))
						{
							//エネミーとプレイヤー弾の当たり判定発生処理.
							m_pEnemymanager->EnemyBDamage(E, 10);
							m_pEnemymanager->AtacckHitB(E);
							specialposi->SpecialHitjudge();
							CScoreManager::GetInstance()->AddScore(150);
						}
					}
				}
			}
		}
	}
}




void CCollisionResolver::BombCollision(CCannonA* CannonAPosition, CCannonB* CannonBPosition)
{
	if (CPlayer::enCharaState::Living == PPosi->GetPlayerState())
	{
		if (m_pbomb->Resetsizeflag() == true)
		{

			for (int E = 0; E < m_pEnemymanager->EnemyMax; E++)
			{
				if (m_pEnemymanager->nullEnmeyA(E) == true)
				{
					if (m_pbomb->CIRCLESCAN(m_pbomb->GetPosition(), VECTOR2(m_pEnemymanager->EnmeyApos(E).x + 24, m_pEnemymanager->EnmeyApos(E).y + 24), m_pbomb->MyCircleSize(), VECTOR2(24, 24)))
					{
						m_pEnemymanager->BombDeadA(E);
					}
					for (int B = 0; B < 20; B++)
					{
						if (m_pbomb->CIRCLESCAN(m_pbomb->GetPosition(), VECTOR2(m_pEnemymanager->EnemyAShotpos(E, B).x, m_pEnemymanager->EnemyAShotpos(E, B).y), m_pbomb->MyCircleSize(), VECTOR2(16, 16)))
						{
							m_pEnemymanager->EnemyAShotDelete(E, B);
						}
					}
				}
				if (m_pEnemymanager->nullEnemyB(E) == true)
				{
					if (m_pbomb->CIRCLESCAN(m_pbomb->GetPosition(), VECTOR2(m_pEnemymanager->EnmeyBpos(E).x + 24, m_pEnemymanager->EnmeyBpos(E).y + 24), m_pbomb->MyCircleSize(), VECTOR2(24, 24)))
					{
						m_pEnemymanager->BombDeadB(E);
					}
				}


				if (m_pBoss->CannnonAflag() == true)
				{
					for (int i = 0; i < 300; i++)
					{
						if (m_pbomb->CIRCLESCAN(m_pbomb->GetPosition(), VECTOR2(CannonAPosition->GetBulletPosi(i).x, CannonAPosition->GetBulletPosi(i).y), m_pbomb->MyCircleSize(), VECTOR2(16, 16)))
						{
							m_pBoss->DeadBulletA(i);
						}
					}
				}
				if (m_pBoss->CannnonBflag() == true)
				{
					for (int i = 0; i < 20; i++)
					{
						if (m_pbomb->CIRCLESCAN(m_pbomb->GetPosition(), VECTOR2(CannonBPosition->GetBulletPosi(i).x, CannonBPosition->GetBulletPosi(i).y), m_pbomb->MyCircleSize(), CannonBPosition->GetSize(i)))
						{
							m_pBoss->DeadBulletB(i);
						}
					}
				}
			}
		}
	}

}



