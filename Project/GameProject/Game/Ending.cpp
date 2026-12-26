#include"Ending.h"


Ending::Ending(int endingType) : Base(eType_Ending)
{
    // エンディングの種類
    m_endingType = endingType;

    // フェードアウト初期値
    m_phase = 0;
    m_fadeAlpha = 0.0f;


    // 背景画像の読み込み
    m_img[0] = COPY_RESOURCE("Ending1", CImage);
    m_img[0].SetSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    m_img[0].SetPos(0, 0);
}



void Ending::Update()
{
    // フェードアウト
    if (m_phase == 0)
    {
        m_fadeAlpha += 0.015f;

        if (m_fadeAlpha >= 1.0f)
        {
            m_fadeAlpha = 1.0f;

            // Ending以外をすべてKill
            for (Base* obj : Base::m_list)
            {
                if (obj != this)
                {
                    obj->SetKill();
                }
            }

            m_phase = 1;
        }
    }

    // エンディング画像をフェードイン
    else if (m_phase == 1)
    {
        m_fadeAlpha -= 0.015f;

        if (m_fadeAlpha <= 0.0f)
        {
            m_fadeAlpha = 0.0f;
            m_phase = 2;
        }
    }
}


void Ending::Draw()
{
    if (m_phase >= 1)
    {
        // 画面全体を不透明な黒にする
        Utility::DrawQuad(
            CVector2D(0, 0),
            CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
            CVector4D(0.0f, 0.0f, 0.0f, 1.0f)
        );

        // エンディング画像
        m_img[m_endingType].Draw();
    }

    // フェード用の黒い幕
    if (m_fadeAlpha > 0.0f)
    {
        Utility::DrawQuad(
            CVector2D(0, 0),
            CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
            CVector4D(0.0f, 0.0f, 0.0f, m_fadeAlpha)
        );
    }
}