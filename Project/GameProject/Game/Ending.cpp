#include"Ending.h"


Ending::Ending(int endingType) : Base(eType_Ending)
{
    // エンディングの種類
    m_endingType = endingType;

    // フェードアウト初期値
    m_phase = 0;
    m_fadeAlpha = 0.0f;

    // 文章表示の初期化
    m_textIndex = 0;
    m_dispLen = 0;
    m_textTimer = 0;
    m_textFinished = false;

    // 背景画像の読み込み
    m_img[0] = COPY_RESOURCE("Ending1", CImage);
    m_img[0].SetSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    m_img[0].SetPos(0, 0);


    if (m_endingType == eEnding_1)
    {
        m_textList =
        {
            "長い旅の果てに、主人公は羅生門へとたどり着いた。\nそこには一人の男が立っていた。",
            "男は静かに主人公を見つめていた。",
            "そして、物語は幕を閉じる。"
        };
    }
    else if (m_endingType == eEnding_2)
    {
        m_textList =
        {
            "エンディング2の文章1",
            "エンディング2の文章2"
        };
    }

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

    // -------------------------
   // 文章表示
   // -------------------------
    else if (m_phase == 2)
    {
        if (m_textFinished) return;

        // Zキーが押された
        if (PUSH(CInput::eButton1))
        {
            // 文章が途中なら全文表示
            if (m_dispLen < (int)m_textList[m_textIndex].length())
            {
                m_dispLen =
                    (int)m_textList[m_textIndex].length();
            }
            // 全文表示済みなら次の文章へ
            else
            {
                m_textIndex++;

                // すべての文章が終了
                if (m_textIndex >= (int)m_textList.size())
                {
                    m_textFinished = true;
                    return;
                }

                // 次の文章を最初から表示
                m_dispLen = 0;
                m_textTimer = 0;
            }
        }

        // 1文字ずつ表示
        if (m_dispLen < (int)m_textList[m_textIndex].length())
        {
            if (++m_textTimer >= 3)
            {
                m_textTimer = 0;

                unsigned char c =
                    (unsigned char)m_textList[m_textIndex][m_dispLen];

                // 改行
                if (c == '\n')
                {
                    m_dispLen++;
                }
                // Shift-JISの日本語
                else if ((c >= 0x81 && c <= 0x9F) ||
                    (c >= 0xE0 && c <= 0xFC))
                {
                    m_dispLen += 2;
                }
                // 半角英数字など
                else
                {
                    m_dispLen++;
                }

                int textSize =
                    (int)m_textList[m_textIndex].length();

                if (m_dispLen > textSize)
                {
                    m_dispLen = textSize;
                }
            }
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


    // -------------------------
    // 文章表示
    // -------------------------
    if (m_phase == 2 &&
        !m_textFinished &&
        !m_textList.empty() &&
        m_textIndex < (int)m_textList.size())
    {
        std::string sub =
            m_textList[m_textIndex].substr(0, m_dispLen);

        int line = 0;
        int start = 0;

        while (start <= (int)sub.length())
        {
            int end = (int)sub.find('\n', start);

            if (end == (int)std::string::npos)
            {
                end = (int)sub.length();
            }

            std::string lineText =
                sub.substr(start, end - start);

            // 黒文字で描画
            FONT("MyFont36")->Draw(
                180,
                780 + line * 55,
                0.0f, 0.0f, 0.0f,
                "%s",
                lineText.c_str()
            );

            if (end == (int)sub.length())
                break;

            start = end + 1;
            line++;
        }

        // 次の文章へ進める合図
        if (m_dispLen >=
            (int)m_textList[m_textIndex].length())
        {
            FONT("MyFont36")->Draw(
                1650,
                1000,
                0.3f, 0.3f, 0.3f,
                "▼[Z]"
            );
        }
    }
}