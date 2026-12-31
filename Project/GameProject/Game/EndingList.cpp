#include"EndingList.h"
#include"Title/Title.h"


// コンストラクタ
EndingList::EndingList() : Base(eType_EndingList)
{
    // 画像の読み込み
    m_ending_img[0] = COPY_RESOURCE("EndingList1", CImage);
    m_ending_img[1] = COPY_RESOURCE("EndingList2", CImage);
    m_ending_img[2] = COPY_RESOURCE("EndingList3", CImage);
    m_ending_img[3] = COPY_RESOURCE("EndingList4", CImage);

    // 画像サイズを統一
    for (int i = 0; i < 4; i++)
    {
        m_ending_img[i].SetSize(240, 280);
        m_ending_img[i].SetCenter(120, 140);
    }

    // 画像の表示位置
    m_ending_img[0].SetPos(CVector2D(1500, 140));
    m_ending_img[1].SetPos(CVector2D(1500, 420));
    m_ending_img[2].SetPos(CVector2D(1500, 700));
    m_ending_img[3].SetPos(CVector2D(1500, 980));
}



// 更新
void EndingList::Update()
{
    // Zキーでタイトルに戻る
    if (PUSH(CInput::eButton1))
    {
        SetKill();
        new Title();
        return;
    }
}


// 描画
void EndingList::Draw()
{
    // 背景
    Utility::DrawQuad(
        CVector2D(0, 0),
        CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
        CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
    );

    // 見出し
    FONT("MyFont60")->Draw(
        760, 50,
        1.0f, 1.0f, 1.0f,
        "エンディング一覧"
    );


    // エンド1のタイトル枠（外側：金色）
    Utility::DrawQuad(
        CVector2D(80, 105),
        CVector2D(650, 85),
        CVector4D(0.85f, 0.68f, 0.35f, 1.0f)
    );

    // 内側（背景色）
    Utility::DrawQuad(
        CVector2D(88, 113),
        CVector2D(634, 69),
        CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
    );

    // エンド1
    FONT("MyFont60")->Draw(
        100, 170,
        1.0f, 1.0f, 1.0f,
        "エンド1：飢餓陣営"
    );

    FONT("MyFont36")->Draw(
        100, 260,
        1.0f, 1.0f, 1.0f,
        "条件：髪の束を1本も持たずに最終ステージへ進む"
    );

    m_ending_img[0].Draw();


    Utility::DrawQuad(
        CVector2D(80, 335),
        CVector2D(650, 85),
        CVector4D(0.85f, 0.68f, 0.35f, 1.0f)
    );

    Utility::DrawQuad(
        CVector2D(88, 343),
        CVector2D(634, 69),
        CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
    );

    // エンド2
    FONT("MyFont60")->Draw(
        100, 400,
        1.0f, 1.0f, 1.0f,
        "エンド2：羅生門"
    );

    FONT("MyFont36")->Draw(
        100, 490,
        1.0f, 1.0f, 1.0f,
        "条件：髪の束を1本以上23本未満持ち、下人との戦いに敗北する"
    );

    m_ending_img[1].Draw();


    Utility::DrawQuad(
        CVector2D(80, 565),
        CVector2D(650, 85),
        CVector4D(0.85f, 0.68f, 0.35f, 1.0f)
    );

    Utility::DrawQuad(
        CVector2D(88, 573),
        CVector2D(634, 69),
        CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
    );

    // エンド3
    FONT("MyFont60")->Draw(
        100, 630,
        1.0f, 1.0f, 1.0f,
        "エンド3：少女と死"
    );

    FONT("MyFont36")->Draw(
        100, 720,
        1.0f, 1.0f, 1.0f,
        "条件：髪の束を1本以上23本未満持ち、下人との戦いに勝利する"
    );

    m_ending_img[2].Draw();


    Utility::DrawQuad(
        CVector2D(80, 795),
        CVector2D(650, 85),
        CVector4D(0.85f, 0.68f, 0.35f, 1.0f)
    );

    Utility::DrawQuad(
        CVector2D(88, 803),
        CVector2D(634, 69),
        CVector4D(0.05f, 0.08f, 0.12f, 1.0f)
    );


    // エンド4
    FONT("MyFont60")->Draw(
        100, 860,
        1.0f, 1.0f, 1.0f,
        "エンド4：ムーン・パレス"
    );

    FONT("MyFont36")->Draw(
        100, 950,
        1.0f, 1.0f, 1.0f,
        "条件：髪の束を23本すべて集め、下人との戦いに勝利する"
    );

    m_ending_img[3].Draw();


    FONT("MyFont60")->Draw(
        760, 1040,
        1.0f, 1.0f, 1.0f,
        "Zでタイトルに戻る"
    );
}