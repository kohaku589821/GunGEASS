#include "CSoundManager.h"
#include "MyMacro.h"		

CSoundManager::CSoundManager()
	: m_pSound	()
	//, secnt		(0)
{
	//インスタンス生成.
	for (int i = 0; i < enList::max; i++)
	{
		m_pSound[i] = new CSound();
	}
}

CSoundManager::~CSoundManager()
{
	Release();

	//インスタンス破棄.
	for (int i = enList::max - 1; i >= 0; i--)
	{
		SAFE_DELETE( m_pSound[i] );
	}
}

//サウンドデータ読込関数.
bool CSoundManager::Load(HWND hWnd)
{
	//switch (secnt)
	//{
	//case 0:
	//	secnt += 1;

	//	return true;
	//default:
	//	break;
	//}

#if 1
	if (m_pSound[enList::BGM_Boss]->Open(
		"Data\\Sound\\BGM\\Boss.mp3",
		"BGM_Boss",
		hWnd) == false)
	{
		return false;
	}
	
	if (m_pSound[enList::BGM_title]->Open(
		"Data\\Sound\\BGM\\title.mp3",
		"BGM_title",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::BGM_zako]->Open(
		"Data\\Sound\\BGM\\zako.mp3",
		"BGM_zako",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::BGM_result]->Open(
		"Data\\Sound\\BGM\\result.mp3",
		"BGM_result",
		hWnd) == false)
	{
		return false;
	}


	if (m_pSound[enList::SE_Special]->Open(
		"Data\\Sound\\SE\\Special.mp3",
		"SE_Special",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_Specialmax]->Open(
		"Data\\Sound\\SE\\Specialmax.mp3",
		"SE_Specialmax",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::SE_shot]->Open(
		"Data\\Sound\\SE\\shot.mp3",
		"SE_shot",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::SE_Getitem]->Open(
		"Data\\Sound\\SE\\Getitem.mp3",
		"SE_Getitem",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::SE_Pexplosion]->Open(
		"Data\\Sound\\SE\\Pexplosion.mp3",
		"SE_Pexplosion",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::SE_Eexplosion]->Open(
		"Data\\Sound\\SE\\Eexplosion.mp3",
		"SE_Eexplosion",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::SE_reflection]->Open(
		"Data\\Sound\\SE\\reflection.mp3",
		"SE_reflection",
		hWnd) == false)
	{
		return false;
	}




	if (m_pSound[enList::SE_BossBshot]->Open(
		"Data\\Sound\\SE\\BossBshot.mp3",
		"SE_BossBshot",
		hWnd) == false)
	{
		return false;
	}

	if (m_pSound[enList::SE_Bomb]->Open(
		"Data\\Sound\\SE\\Bomb.mp3",
		"SE_Bomb",
		hWnd) == false)
	{
		return false;
	}


	if (m_pSound[enList::SE_Pdamage]->Open(
		"Data\\Sound\\SE\\Pdamage.mp3",
		"SE_Pdamage",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_Eshot]->Open(
		"Data\\Sound\\SE\\Eshot.mp3",
		"SE_Eshot",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_Select]->Open(
		"Data\\Sound\\SE\\Select.wav",
		"SE_Select",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_Start]->Open(
		"Data\\Sound\\SE\\Start.wav",
		"SE_Start",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_Back]->Open(
		"Data\\Sound\\SE\\Back.wav",
		"SE_Back",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_BossExs]->Open(
		"Data\\Sound\\SE\\se_gareki02.mp3",
		"SE_BossExs",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_BosslastExs]->Open(
		"Data\\Sound\\SE\\se_taihou.mp3",
		"SE_BosslastExs",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_BossAshot]->Open(
		"Data\\Sound\\SE\\BossAshot.mp3",
		"SE_BossAshot",
		hWnd) == false)
	{
		return false;
	}
	if (m_pSound[enList::SE_StartGame]->Open(
		"Data\\Sound\\SE\\StartGame.wav",
		"SE_StartGame",
		hWnd) == false)
	{
		return false;
	}
#else 
	struct SoundList
	{
		int listNo;		//enList列挙型を設定.
		char path[256];	//ファイルの名前(パス付き).
		char alias[32];	//エイリアス名.
	};
	SoundList SList[] =
	{
		{enList::SE_Jump,		"Data\\Sound\\SE\\Jump.wav",			"SE_Jump"	},
		{enList::BGM_Bonus,		"Data\\Sound\\BGM\\BonusGameHouse.mp3",	"BGM_Bonus"	},
		{enList::SE_Clear,		"Data\\Sound\\SE\\Clear.wav",			"SE_Clear"	},
	};
	//配列の最大要素数を算出 (配列全体のサイズ/配列１つ分のサイズ).
	int list_max = sizeof(SList) / sizeof(SList[0]);
	for (int i = 0; i < list_max; i++)
	{
		if (m_pSound[SList[i].listNo]->Open(
			SList[i].path,
			SList[i].alias,
			hWnd) == false)
		{
			return false;
		}
	}

#endif
	return true;
}

//サウンドデータ解放関数.
void CSoundManager::Release()
{
	//開いた時と逆順で閉じる.
	for (int i = enList::max - 1; i >= 0; i--)
	{
		if (m_pSound[i] != nullptr)
		{
			m_pSound[i]->Close();
		}
	}
}
