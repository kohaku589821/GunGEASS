#pragma once
#include <vector>   // リスト管理用
#include <string>   // 文字列操作用

class CEnemylist
{
public:
	CEnemylist();
	~CEnemylist();

	struct EnemyData
	{
		int id;				//ID
		int spawnFrame;		//出現時間（フレーム単位）
		int type;			//敵機の種類
		float x;			//出現ｘ座標
		float y;			//出現ｙ座標
		int hp;				//体力
		float speed;		//スピード
	};

	int Maxsize = 0;

	// CSVを読み込む関数
	bool LoadCSV(const std::string& filename);

	// 読み込んだデータリストを取得するための関数
	const std::vector<EnemyData>& GetEnemyDataList() const;

private:

	// 読み込んだ敵データをすべて保存しておく変数
	std::vector<EnemyData> m_enemyList;

};
