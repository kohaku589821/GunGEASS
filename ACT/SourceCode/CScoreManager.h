#pragma once

class CScoreManager
{
public:

	//インスタンス取得.
	static CScoreManager* GetInstance()
	{
		static CScoreManager s_Instance;
		return &s_Instance;
	}

	~CScoreManager(){}

	//スコア加算関数
	void AddScore(int value) {
		m_Score += value;
	}

	//スコア取得関数
	int GetScore() { return m_Score; }

	//スコアリセット関数
	void Reset() { m_Score = 0; }

private:
	CScoreManager() : m_Score(0){}	//コンストラクタで0に初期化

	//もしなんかでコピーされたら困るので禁止する.
	CScoreManager(const CScoreManager&) = delete;
	CScoreManager& operator=(const CScoreManager) = delete;

	int m_Score;

};