#pragma once
#include"Base/Base.h"


class Title: public Base
{
private:

	//建物画像
    CImage m_rashomon_img;

    // 地面画像
    CImage m_ground_img;

    // 雨の画像
    CImage m_rain_img;

    // 題名画像
    CImage m_title_img;

    //木の画像
    CImage m_tree1;
    CImage m_tree2;

    //人の画像
    CImage m_human1;
    CImage m_human2;



    // 雷の演出
    int m_lightningTimer;  // 雷が光るまでの時間
    int m_lightningCount;  // 光っている時間
    bool m_lightningFlash; // 雷が光っているか


    // ゲーム開始案内の点滅
    int m_startTimer;
    float m_startAlpha;


    // 画面の種類
    enum
    {
        ePage_Title,
        ePage_Ranking,
        ePage_EndingList
    };

    int m_page;


    // ランキング・エンディング一覧の枠
    CRect m_rankingRect;
    CRect m_endingRect;



public:

    Title();

    void Update();
    void Draw();

    static TexAnimData _anim_data[];

};
