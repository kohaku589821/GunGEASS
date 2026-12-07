#include "CEnemylist.h"
#include <fstream>  // ファイル読み込み用
#include <sstream>  // 文字列分割用


//コンストラクタ.
CEnemylist::CEnemylist()
{
	m_enemyList.clear();	// 初期化時はリストをクリア
}

//デストラクタ.
CEnemylist::~CEnemylist()
{
}

// CSV読み込みの実装
bool CEnemylist::LoadCSV(const std::string& filename)
{
	// ファイルを開く
	std::ifstream file(filename);

	//ファイルが開けない時の処理
	if (!file.is_open())
	{
		return false;
	}

	std::string line;

	//最初の2行は説明なので読み飛ばす
	std::getline(file, line); // 1行目:敵機の種類
	std::getline(file, line); // 2行目:リストの情報

	// 3行目以降のデータをループで読み込む
	while (std::getline(file, line))
	{
		std::stringstream ss(line);
		std::string segment;
		EnemyData data;

	// カンマ区切りでデータを順番に取得して変換する
		// 1. ID
		std::getline(ss, segment, ',');
		data.id = std::stoi(segment);

		// 2. SpawnFrame(出現時間)
		std::getline(ss, segment, ',');
		data.spawnFrame = std::stoi(segment);

		// 3. Type(敵機の種類)
		std::getline(ss, segment, ',');
		data.type = std::stoi(segment);

		// 4. X座標
		std::getline(ss, segment, ',');
		data.x = std::stof(segment);

		// 5. Y座標
		std::getline(ss, segment, ',');
		data.y = std::stof(segment);

		// 6. HP
		std::getline(ss, segment, ',');
		data.hp = std::stoi(segment);

		// 7. Speed
		std::getline(ss, segment, ',');
		data.speed = std::stof(segment);

		// リストに追加
		m_enemyList.push_back(data);

		Maxsize++;
	}

	file.close();
	return true;
}

// データリストを渡す関数
const std::vector<CEnemylist::EnemyData>& CEnemylist::GetEnemyDataList() const
{
	return m_enemyList;
}
