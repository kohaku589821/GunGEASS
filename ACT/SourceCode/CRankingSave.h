#pragma once
#include <string>

class CRankingSave
{
public:
    CRankingSave();
    ~CRankingSave();

    // 読み込む
    void LoadRanking();
    
    // 書き込む
    void SaveRanking();         

    // 処理（新記録が入ったら更新）
	int UpdateRanking(int newScore);  

   

    //1位のスコアを取得する関数
    int GetHighScore() { return m_topScores[0]; }
    //2位のスコアを取得する関数
    int GetSecondScore() { return m_topScores[1]; }
    //3位のスコアを取得する関数
    int GetThirdScore() { return m_topScores[2]; }


private:
    static const int RANKING_COUNT = 3;    // 上位3名の場所
    const std::string m_saveFileName = "ranking.txt"; // 記録の場所

    int m_topScores[RANKING_COUNT];

};