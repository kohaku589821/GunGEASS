#include "CRankingSave.h"
#include <fstream>
#include <iostream>

// コンストラクタ
CRankingSave::CRankingSave() 
{
    //インスタンスが作られたら即座にロード
    LoadRanking();
}

CRankingSave::~CRankingSave() 
{

}

// ファイルから記憶を呼び戻す
void CRankingSave::LoadRanking() 
{
    std::ifstream ifs(m_saveFileName);

    if (ifs) {
        for (int i = 0; i < RANKING_COUNT; i++)
        {
            ifs >> m_topScores[i]; // 数字として読み込む
        }
        ifs.close();
    }
    else {
        // ファイルがないなら0で初期化
        for (int i = 0; i < RANKING_COUNT; i++)
        {
            m_topScores[i] = 0;
        }
    }
}

//メモリの内容をファイルに彫る
void CRankingSave::SaveRanking() {
    std::ofstream ofs(m_saveFileName);

    if (ofs) {
        for (int i = 0; i < RANKING_COUNT; i++) 
        {
            ofs << m_topScores[i] << std::endl; // 数字として書き込み、改行する
        }

        ofs.close();
    }
}

// ランクインしたらその順位(0～2)を返し、ランク外なら-1を返す関数
int CRankingSave::UpdateRanking(int newScore) {

    for (int i = 0; i < RANKING_COUNT; i++)
    {
        // もしランクインしていたら
        if (newScore > m_topScores[i])
        {
            // 下の順位をずらす（例：2位が3位になる）
            for (int j = RANKING_COUNT - 1; j > i; j--)
            {
                m_topScores[j] = m_topScores[j - 1];
            }

            // 新しいスコアを挿入
            m_topScores[i] = newScore;

            // 何位に入ったか（0, 1, 2）を返す
            return i;
        }
    }

    // ランク外
    return -1;
}
