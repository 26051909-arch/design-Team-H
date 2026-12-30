#include "Opening.h"

#include "Player.h"
#include "UI.h"
#include "Field.h"
#include "Inventory.h"


Opening::Opening() : Base(eType_Opening)
{
    // 背景画像の読み込み
    m_img = COPY_RESOURCE("Opening", CImage);

    // 画面全体に表示
    m_img.SetSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    m_img.SetPos(0, 0);

    // 文章表示の初期化
    m_textIndex = 0;
    m_dispLen = 0;
    m_textTimer = 0;

    m_textFinished = false;
    m_waitNextLine = false;


    // オープニング文章
    // ここは仮の文章なので、あとで本番の文章に変更してね
    m_textList =
    {
        //仮の文章
        "これは、荒れ果てた京の都で生きる一人の少女の物語である。\n"
        "かつて栄華を誇った都は、今や荒廃し、人々は生きるために\n"
        "それぞれの道を探していた。",

        "少女もまた、生きていくために羅生門へと向かう。\n"
        "そこで彼女を待ち受けているものとは……。",

        "これは、少女が自らの生き方を選ぶ物語である。"
    };
}


void Opening::Update()
{
    // すべての文章が終了していたらゲーム開始
    if (m_textFinished)
    {
        // Openingを終了
        SetKill();

        // ゲーム本編のオブジェクトを生成
        new Player(CVector2D(960, 600), Player::eDirection_Mae);
        new UI();
        new Field();
        new Inventory();

        return;
    }

    // 現在の文章の文字数
    int textSize =
        (int)m_textList[m_textIndex].length();


    // Zキーが押された
    if (PUSH(CInput::eButton1))
    {
        // 改行位置で待機している場合
        if (m_waitNextLine)
        {
            // 連続している改行をまとめて飛ばす
            while (m_dispLen < (int)m_textList[m_textIndex].length() &&
                m_textList[m_textIndex][m_dispLen] == '\n')
            {
                m_dispLen++;
            }

            m_waitNextLine = false;
            m_textTimer = 0;
        }

        // 文章が最後まで表示されている場合
        else if (m_dispLen >= textSize)
        {
            m_textIndex++;

            // すべての文章が終了
            if (m_textIndex >= (int)m_textList.size())
            {
                m_textFinished = true;
                return;
            }

            m_dispLen = 0;
            m_textTimer = 0;
        }

        // 文字が途中なら現在の行を一気に表示
        else
        {
            size_t nextLine =
                m_textList[m_textIndex].find('\n', m_dispLen);

            if (nextLine != std::string::npos)
            {
                m_dispLen = (int)nextLine;
                m_waitNextLine = true;
            }
            else
            {
                m_dispLen = textSize;
            }
        }
    }


    // 改行待機中でなければ文字を流す
    if (!m_waitNextLine && m_dispLen < textSize)
    {
        if (++m_textTimer >= 3)
        {
            m_textTimer = 0;

            unsigned char c =
                (unsigned char)m_textList[m_textIndex][m_dispLen];

            // 改行に到達したら停止
            if (c == '\n')
            {
                m_waitNextLine = true;
            }

            // 日本語（Shift-JIS）
            else if ((c >= 0x81 && c <= 0x9F) ||
                (c >= 0xE0 && c <= 0xFC))
            {
                m_dispLen += 2;
            }

            // 半角英数字
            else
            {
                m_dispLen++;
            }

            if (m_dispLen > textSize)
            {
                m_dispLen = textSize;
            }
        }
    }
}


void Opening::Draw()
{
    // 背景画像
    m_img.Draw();


    // 文章表示
    if (!m_textFinished &&
        !m_textList.empty() &&
        m_textIndex < (int)m_textList.size())
    {
        std::string sub =
            m_textList[m_textIndex].substr(0, m_dispLen);


        // 文章の後ろに黒い半透明の背景を表示
        Utility::DrawQuad(
            CVector2D(150, 380),
            CVector2D(1650, 420),
            CVector4D(0.0f, 0.0f, 0.0f, 0.55f)
        );


        int line = 0;
        int start = 0;

        // 改行ごとに文章を描画
        while (start <= (int)sub.length())
        {
            int end = (int)sub.find('\n', start);

            if (end == (int)std::string::npos)
            {
                end = (int)sub.length();
            }

            std::string lineText =
                sub.substr(start, end - start);


            // 文字を描画
            FONT("MyFont60")->Draw(
                180,
                400 + line * 65,
                1.0f, 1.0f, 1.0f,
                "%s",
                lineText.c_str()
            );


            if (end == (int)sub.length())
                break;

            start = end + 1;
            line++;
        }


        // 次の文章へ進める合図
        if (m_waitNextLine ||
            m_dispLen >= (int)m_textList[m_textIndex].length())
        {
            FONT("MyFont60")->Draw(
                1650,
                1000,
                1.0f, 1.0f, 1.0f,
                "▼[Z]"
            );
        }
    }
}