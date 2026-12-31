#include "Ranking.h"
#include"Title/Title.h"
#include <algorithm>
#include <fstream>
#include <string>


Ranking::Ranking() : Base(eType_UI)
{
    // 背景画像の読み込み
   // m_img = COPY_RESOURCE("Ranking", CImage);

    // 保存されているランキングを読み込む
    LoadRanking();
}






void Ranking::Update()
{
    // Zキーでタイトルに戻る
    if (PUSH(CInput::eButton1))
    {
        SetKill();
        new Title();
        return;
    }
}



// 描画処理
void Ranking::Draw()
{
    // 背景を黒くする
    Utility::DrawQuad(
        CVector2D(0, 0),
        CVector2D(1920, 1080),
        CVector4D(0.0f, 0.0f, 0.0f, 1.0f)
    );

    // タイトル
    FONT("MyFont72")->Draw(
        830, 110,
        1.0f, 1.0f, 1.0f,
        "ランキング"
    );

    // ランキング表示
    for (int i = 0; i < m_rankingList.size(); i++)
    {
        int y = 180 + i * 55;

        // 順位
        std::string rank = std::to_string(i + 1) + "位";

        // 髪の束の数
        std::string hair =
            "髪の束：" +
            std::to_string(m_rankingList[i].hairCount) +
            "束";

        // クリア時間
        int totalSeconds = m_rankingList[i].clearTime;

        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;

        char timeText[64];

        sprintf_s(
            timeText,
            "クリア時間：%02d:%02d",
            minutes,
            seconds
        );

        // 順位
        FONT("MyFont36")->Draw(
            400, y,
            1.0f, 1.0f, 1.0f,
            rank.c_str()   
        );

        // 髪の束
        FONT("MyFont36")->Draw(
            650, y,
            1.0f, 1.0f, 1.0f,
            hair.c_str() 
        );

        // クリア時間
        FONT("MyFont36")->Draw(
            1100, y,
            1.0f, 1.0f, 1.0f,
            timeText         
        );
    }

    // 操作説明
    FONT("MyFont36")->Draw(
        760, 1000,
        1.0f, 1.0f, 1.0f,
        "Z　を押してタイトルへ戻る"
    );
}


// ランキングデータの読み込み
void Ranking::LoadRanking()
{
    std::ifstream file("Ranking.dat");

    if (!file.is_open())
    {
        return;
    }

    m_rankingList.clear();

    int hairCount;
    int clearTime;

    while (file >> hairCount >> clearTime)
    {
        RankingData data;
        data.hairCount = hairCount;
        data.clearTime = clearTime;

        m_rankingList.push_back(data);
    }

    file.close();

    std::sort(
        m_rankingList.begin(),
        m_rankingList.end(),
        [](const RankingData& a, const RankingData& b)
        {
            if (a.hairCount != b.hairCount)
            {
                return a.hairCount > b.hairCount;
            }

            return a.clearTime < b.clearTime;
        }
    );

    if (m_rankingList.size() > MAX_RANKING)
    {
        m_rankingList.resize(MAX_RANKING);
    }
}


// ランキングデータを追加
void Ranking::AddRanking(int hairCount, int clearTime)
{
    std::vector<RankingData> rankingList;

    // 保存済みデータを読み込む
    std::ifstream file("Ranking.dat");

    int oldHair;
    int oldTime;

    while (file >> oldHair >> oldTime)
    {
        rankingList.push_back({ oldHair, oldTime });
    }

    file.close();

    // 新しい記録を追加
    rankingList.push_back({ hairCount, clearTime });

    // 髪の束が多い順、同じなら時間が短い順
    std::stable_sort(
        rankingList.begin(),
        rankingList.end(),
        [](const RankingData& a, const RankingData& b)
        {
            if (a.hairCount != b.hairCount)
                return a.hairCount > b.hairCount;

            return a.clearTime < b.clearTime;
        }
    );

    // 上位15件だけ残す
    if (rankingList.size() > MAX_RANKING)
    {
        rankingList.resize(MAX_RANKING);
    }

    // 保存
    std::ofstream outFile("Ranking.dat");

    for (const auto& data : rankingList)
    {
        outFile << data.hairCount << " "
            << data.clearTime << "\n";
    }

    outFile.close();
}