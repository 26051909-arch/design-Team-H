#pragma once
#include"Base/Base.h"
#include<vector>


// ランキングの1件分のデータ
struct RankingData
{
    int hairCount;      // 手に入れた髪の束の数
    int clearTime;      // クリア時間（フレーム数）
};


class Ranking : public Base
{
private:

    // ランキングの最大表示件数
    static const int MAX_RANKING = 15;

    // ランキングデータ
    std::vector<RankingData> m_rankingList;

    // ランキング画面の背景画像
    CImage* m_img;

    
public:

    // コンストラクタ
    Ranking();

    

    // 更新処理
    void Update() override;

    // 描画処理
    void Draw() override;

    // ランキングデータを追加
    static void AddRanking(int hairCount, int clearTime);

    // ランキングデータの読み込み
    void LoadRanking();

    // ランキングデータの保存
    void SaveRanking();
};