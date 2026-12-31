#include "Title.h"
#include"Game/Opening.h"

// 雨のアニメーション
static TexAnim _rain[] =
{
    { 0, 2 },
    { 1, 2 },
    { 2, 2 },
    { 3, 2 },
    { 4, 2 },
    { 5, 2 },
    { 6, 2 },
    { 7, 2 },
    { 8, 2 },
    { 9, 2 },
    {10, 2 },
    {11, 2 },
    {12, 2 },
    {13, 2 },
    {14, 2 },
    {15, 2 },
    {16, 2 },
    {17, 2 },
   

};

TexAnimData Title::_anim_data[] = {
    ANIMDATA(_rain),
};

// コンストラクタ
Title::Title() : Base(eType_Title)
{
    // 画像の読み込み
    m_rashomon_img = COPY_RESOURCE("Rashomon", CImage);
    m_ground_img = COPY_RESOURCE("TitleGround", CImage);
    m_rain_img = COPY_RESOURCE("TitleRain", CImage);
    m_title_img = COPY_RESOURCE("TitleName", CImage);
    m_tree1 = COPY_RESOURCE("Tree1", CImage);
    m_tree2 = COPY_RESOURCE("Tree1", CImage);
    m_human1 = COPY_RESOURCE("Human1", CImage);
    m_human2 = COPY_RESOURCE("Human2", CImage);



    // 画面サイズに合わせる
    m_rashomon_img.SetSize(1920, 1080);
    m_ground_img.SetSize(1920, 1080);
    m_rain_img.SetSize(1920, 1080);
    m_title_img.SetSize(1200, 400);
    m_tree1.SetSize(600, 490);
    m_tree2.SetSize(600, 490);
    m_human1.SetSize(200, 200);
    m_human2.SetSize(240, 240);


    // 画像の中心
    m_tree1.SetCenter(280, 240);
    m_tree2.SetCenter(280, 240);
    m_rashomon_img.SetCenter(960, 540);
    m_human1.SetCenter(100, 100);
    m_human2.SetCenter(120, 120);

    m_ground_img.SetCenter(960, 540);
    m_rain_img.SetCenter(960, 540);
    m_title_img.SetCenter(600, 150);
    


    // 画像の表示位置
    m_tree1.SetPos(CVector2D(200, 850));
    m_tree2.SetPos(CVector2D(1720, 850));
    m_rashomon_img.SetPos(CVector2D(960, 600));
    m_human1.SetPos(CVector2D(1170, 920));
    m_human2.SetPos(CVector2D(280, 890));

    m_ground_img.SetPos(CVector2D(960, 540));
    m_rain_img.SetPos(CVector2D(960, 540));
    m_title_img.SetPos(CVector2D(960, 250));
   


    // 雨のアニメーション設定
    m_rain_img.ChangeAnimation(0, true);


    // 雷の初期化
    m_lightningTimer = 0;
    m_lightningCount = 0;
    m_lightningFlash = false;


    // 開始案内の点滅
    m_startTimer = 0;
    m_startAlpha = 1.0f;


    // ボタンの位置
    m_rankingRect = CRect(750, 680, 1170, 770);
    m_endingRect = CRect(750, 800, 1170, 890);


    // 最初はタイトル画面
    m_page = ePage_Title;
}



// 更新
void Title::Update()
{
    //タイトル画面
    if (m_page == ePage_Title)
    {
        // 雨のアニメーション更新
        m_rain_img.UpdateAnimation();


        // -------------------------
       // 雷の演出
       // -------------------------

        if (m_lightningFlash)
        {
            m_lightningCount++;

            // 約6フレーム光らせる
            if (m_lightningCount >= 6)
            {
                m_lightningFlash = false;
                m_lightningCount = 0;
            }
        }
        else
        {
            m_lightningTimer++;

            // 約240フレームごとに雷を光らせる
            if (m_lightningTimer >= 240)
            {
                m_lightningTimer = 0;
                m_lightningFlash = true;
                m_lightningCount = 0;
            }
        }

        // 開始案内の点滅
        m_startTimer++;

        int phase = m_startTimer % 120;

        if (phase < 60)
        {
            m_startAlpha = 0.3f + (phase / 60.0f) * 0.7f;
        }
        else
        {
            m_startAlpha = 1.0f - ((phase - 60) / 60.0f) * 0.7f;
        }


        // Enterキーを押したらオープニングへ
        if (PUSH(CInput::eButton10))
        {
            // タイトル画面を終了
            SetKill();

            // オープニング画面を生成
            new Opening();
            return;
        }


        // マウス位置取得
        CVector2D mousePos = CInput::GetMousePoint();

        // ランキングボタン
        if (CCollision::CollisionRectPoint(m_rankingRect, mousePos))
        {
            if (PUSH(CInput::eMouseL))
            {
                m_page = ePage_Ranking;
                return;
            }
        }

        // エンディング一覧ボタン
        if (CCollision::CollisionRectPoint(m_endingRect, mousePos))
        {
            if (PUSH(CInput::eMouseL))
            {
                m_page = ePage_EndingList;
                return;
            }
        }
    }
    // 仮のランキング画面・エンディング一覧画面
    else
    {
        // Enterキーでタイトルに戻る
        if (PUSH(CInput::eButton1))
        {
            m_page = ePage_Title;
            return;
        }
    }
}



// 描画
void Title::Draw()
{
   
    // タイトル画面
    if (m_page == ePage_Title)
    {

        // 地面
        m_ground_img.Draw();

        // 雷の光
        if (m_lightningFlash)
        {
            Utility::DrawQuad(
                CVector2D(0, 0),
                CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
                CVector4D(1.0f, 1.0f, 1.0f, 0.65f)
            );
        }

        //左の木の表示
        m_tree1.Draw();
        //右の木の表示
        m_tree2.Draw();


        // 背景
        m_rashomon_img.Draw();


        //人
        m_human1.Draw();
        m_human2.Draw();


        // 雨
        m_rain_img.Draw();

        // 題名
        m_title_img.Draw();


        // ゲーム開始案内の背景（半透明の黒い枠）
        Utility::DrawQuad(
            CVector2D(520, 470),  // 左上の位置
            CVector2D(880, 80),   // 幅と高さ
            CVector4D(0.0f, 0.0f, 0.0f, 0.65f)
        );

        // ゲーム開始案内
        FONT("MyFont60")->Draw(
            650, 540,
            m_startAlpha,
            m_startAlpha,
            m_startAlpha,
            "Enterを押してゲームを始める"
        );


        // ランキングボタン
        Utility::DrawQuad(
            CVector2D(790, 620),
            CVector2D(350, 100),
            CVector4D(1.0f, 1.0f, 1.0f, 0.95f)
        );

        FONT("MyFont60")->Draw(
            850, 695,
            0.0f, 0.0f, 0.0f,
            "ランキング"
        );


        // エンディング一覧ボタン
        Utility::DrawQuad(
            CVector2D(776, 740),
            CVector2D(380, 100),
            CVector4D(1.0f, 1.0f, 1.0f, 0.95f)
        );

        FONT("MyFont60")->Draw(
            790, 815,
            0.0f, 0.0f, 0.0f,
            "エンディング一覧"
        );
    }

    // 仮のランキング画面
    else if (m_page == ePage_Ranking)
    {
        Utility::DrawQuad(
            CVector2D(0, 0),
            CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
            CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
        );

        FONT("MyFont60")->Draw(
            780, 300,
            1.0f, 1.0f, 1.0f,
            "ランキング"
        );

        FONT("MyFont60")->Draw(
            760, 900,
            1.0f, 1.0f, 1.0f,
            "Zでタイトルに戻る"
        );
    }


    // 仮のエンディング一覧画面
    else if (m_page == ePage_EndingList)
    {
        Utility::DrawQuad(
            CVector2D(0, 0),
            CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
            CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
        );

        FONT("MyFont60")->Draw(
            700, 250,
            1.0f, 1.0f, 1.0f,
            "エンディング一覧"
        );

        FONT("MyFont60")->Draw(
            760, 900,
            1.0f, 1.0f, 1.0f,
            "Zでタイトルに戻る"
        );
    }
}