#include"Ending.h"
#include"Player.h"
#include"Ranking.h"
#include"Title/Title.h"
#include"Result/GameResult.h"


Ending::Ending(int endingType) : Base(eType_Ending)
{
    // エンディングの種類
    m_endingType = endingType;


    // プレイヤーから髪の束数を取得
    m_hairCount = 0;

    Player* player = (Player*)Base::FindObject(eType_Player);

    if (player != nullptr)
    {
        m_hairCount = player->GetHair();
    }


    // フェードアウト初期値
    m_phase = 0;
    m_fadeAlpha = 0.0f;

    // 文章表示の初期化
    m_textIndex = 0;
    m_dispLen = 0;
    m_textTimer = 0;
    m_textFinished = false;

    m_waitNextLine = false;

    // 背景画像の読み込み
    m_img[0] = COPY_RESOURCE("Ending1", CImage);
    m_img[1] = COPY_RESOURCE("Ending2", CImage);
    m_img[2] = COPY_RESOURCE("Ending3", CImage);
    m_img[3] = COPY_RESOURCE("Ending4", CImage);

    for (int i = 0; i < 4; i++)
    {
        m_img[i].SetSize(SCREEN_WIDTH, SCREEN_HEIGHT);
        m_img[i].SetPos(0, 0);
    }

    // エンディング3・４だけ大きくする
    m_img[2].SetSize(
        SCREEN_WIDTH * 1.2f,
        SCREEN_HEIGHT * 1.2f
    );

    m_img[3].SetSize(
        SCREEN_WIDTH * 1.2f,
        SCREEN_HEIGHT * 1.2f
    );

    // 画面中央に配置する
    m_img[2].SetPos(
        -SCREEN_WIDTH * 0.1f,
        -SCREEN_HEIGHT * 0.1f
    );

    m_img[3].SetPos(
        -SCREEN_WIDTH * 0.1f,
        -SCREEN_HEIGHT * 0.1f
    );


    // リザルト画面の背景画像
    m_resultImg = COPY_RESOURCE("GameResult", CImage);

    m_resultImg.SetSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    m_resultImg.SetPos(0, 0);


    if (m_endingType == eEnding_1)
    {
        m_textList =
        {
            "少女は、それきり何も言わずに、急な梯子を一段ずつ降りて行った。\n\n"
            "門の下へ出ると、あれほど激しく降っていた雨はすっかり上がり、\n"
            "雲の切れ間から、眩しい程澄んだ陽の光が差し込んでいた。\n"
            "雨に洗われた朱塗りの柱も、ぬかるんだ石畳も、\n"
            "まるで何事もなかったかのように明るく照らし出されている。",

            "もっとも、空が晴れたところで、この荒れ果てた京都の町が変わる\nわけではない。\n"
            "明日からの糧一つ持たない少女の行く末に、何の保証もないことは同じだ。\n\n"
            "それでも少女は、眩しそうに一度だけ空を見上げると、もう二度と羅生門を\n"
            "振り返らなかった。",

            "空っぽだったはずの胸の奥に、自ら選んだ小さな意志を抱えたまま、\n"
            "光の差す大路へと歩き出した。",




        };
    }
    else if (m_endingType == eEnding_2)
    {
        m_textList =
        {
            "下人は素早く、少女の着物と髪を剥ぎ取った。\n"
            "それから、足にしがみつこうとした少女を手荒く奥に蹴り飛ばした。\n\n"
            "剥ぎ取った茜色の着物と髪の毛をわきに抱えて、またたく間に\n"
            "急な梯子を夜の底へ駆け下りた。",

            "しばらく死んだように倒れていた少女がカビ臭い床から裸の体を\n"
            "起こしたのは、それから間もなくの事である。\n\n"
            "錫杖のような足を引きずりながら、梯子の口まで這って行った。\n"
            "そうして、そこから門の下を覗き込んだ。",

            "下にはただ、黒洞々たる夜とくすんだ鏡のような水溜まりがある。\n"
            "少女はただ水溜まりに映る髪と服を失った自分を見ていた。",

            "下人の行方は、誰も知らない。",


        };
    }
    else if (m_endingType == eEnding_3)
    {
        m_textList =
        {
            "少女は倒れている下人を一瞥すると、奪い取った刀を胸に抱え、\n"
            "梯子を一段ずつ降りて行った。\n\n",
            "門の外に出ると、雨の後だという事を知らせるような匂いがしていた。",

            "髪と刀。\n"
            "昨日まで空だった少女の手の中には、荒れた都を生き抜くための\n"
            "糧と力が握られていた。\n"
            "罪を重ねてでも生きると決めた彼女の足取りに、もう迷いは無かった。",

            "それから１年が経った頃、京の町には奇妙な噂が流れたという。\n\n"
            "荒れ果てた辻の片隅で、不釣り合いな太刀を抱いたまま息絶えていた\n"
            "身元知れずの娘がいた、と。\n"
            "それがあの少女だったのかどうかは、分からない。",



        };
    }
    else if (m_endingType == eEnding_4)
    {
        m_textList =
        {
            "少女は呆然と頭を抱える下人を横目に、奪い取った髪を抱えて\n"
            "急な梯子を駆け下りて門を後にした。",

            "数年後、大路の一等地に貴族御用達の添え髪専門店が建った。\n"
            "その数カ月後には、その店の店主が巨万の富を築いたとの噂までも流れた。",

            "もっとも、その添え髪の原料がどこから来たのかーー\n"
            "そして誰から来たのかを、気にする者は誰もいなかった。",

        };
    }


    // リザルト画面の初期化
    m_displayHairCount = 0;
    m_displayTime = 0;
    m_resultTimer = 0;

    m_highlightIndex = 0;
    m_highlightTimer = 0;

    m_countFinished = false;
    m_highlightFinished = false;



    // ランキング登録済みか
    m_rankingRegistered = false;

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

                    // クリアタイム計測終了
                    StopGameTimer();

                    // ランキングに登録（1回だけ）
                    if (!m_rankingRegistered)
                    {
                        Ranking::AddRanking(m_hairCount, GetGameTime());
                        m_rankingRegistered = true;
                    }

                    // リザルト画面へ
                    m_phase = 3;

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


    // -------------------------
// リザルト画面
// -------------------------
    else if (m_phase == 3)
    {

        // カウントと強調がすべて終了してからタイトルに戻る
        if (m_countFinished && m_highlightFinished)
        {
            if (PUSH(CInput::eButton1))
            {
                SetKill();
                new Title();
                return;
            }
        }


        // まだカウント中
        if (!m_countFinished)
        {
            m_resultTimer++;

            // 髪の束数をカウント
            if (m_resultTimer % 3 == 0)
            {
                if (m_displayHairCount < m_hairCount)
                {
                    m_displayHairCount++;
                }
            }

            // クリア時間をカウント
            if (m_displayTime < GetGameTime())
            {
                m_displayTime++;
            }

            // 両方のカウントが終了
            if (m_displayHairCount >= m_hairCount &&
                m_displayTime >= GetGameTime())
            {
                m_countFinished = true;
                m_highlightIndex = 0;
                m_highlightTimer = 0;
            }
        }
        // カウント終了後は順番に強調
        else if (!m_highlightFinished)
        {
            m_highlightTimer++;

            // 30フレームごとに次の項目へ
            if (m_highlightTimer >= 30)
            {
                m_highlightTimer = 0;
                m_highlightIndex++;

                // 3項目すべて強調したら終了
                if (m_highlightIndex >= 3)
                {
                    m_highlightIndex = 2;
                    m_highlightFinished = true;
                }
            }
        }

    }
}


void Ending::Draw()
{
    if (m_phase >= 1 && m_phase <= 2)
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


        // 白文字のエンディングだけ黒い背景を表示
        if (m_endingType == eEnding_2 ||
            m_endingType == eEnding_3 ||
            m_endingType == eEnding_4)
        {
            int textY = 780 - 400;

            if (m_endingType == eEnding_2)
                textY -= 250;

            if (m_endingType == eEnding_3)
                textY += 50;

            if (m_endingType == eEnding_4)
                textY -= 50;

            Utility::DrawQuad(
                CVector2D(150, textY - 15),
                CVector2D(1650, 420),
                CVector4D(0.0f, 0.0f, 0.0f, 0.55f)
            );
        }


        while (start <= (int)sub.length())
        {
            int end = (int)sub.find('\n', start);

            if (end == (int)std::string::npos)
            {
                end = (int)sub.length();
            }

            std::string lineText =
                sub.substr(start, end - start);

            
            // エンディングの種類によって文字色を変更
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;

            // エンディング2だけ白色
            if (m_endingType == eEnding_2 || m_endingType == eEnding_3 || m_endingType == eEnding_4)
            {
                r = 1.0f;
                g = 1.0f;
                b = 1.0f;
            }

            // エンディングの種類によって文字の描画位置を変更
            int textY = 780 - 400;

            // エンディング2だけ上に移動
            if (m_endingType == eEnding_2)
            {
                textY -= 150;
            }

            // エンディング3だけ下に移動
            if (m_endingType == eEnding_3)
            {
                textY += 130;
            }


            // 文字を描画
            FONT("MyFont60")->Draw(
                180,
                textY + line * 55,
                r, g, b,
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

            // エンディングの種類によって文字色を変更
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;

            // エンディング2だけ白色
            if (m_endingType == eEnding_2 || m_endingType == eEnding_3 || m_endingType == eEnding_4)
            {
                r = 1.0f;
                g = 1.0f;
                b = 1.0f;
            }


            FONT("MyFont60")->Draw(
                1650,
                1000,
                r, g, b,
                "▼[Z]"
            );
        }
    }


    // -------------------------
 // リザルト画面
 // -------------------------
    if (m_phase == 3)
    {
        // リザルト背景
        m_resultImg.Draw();

        // 黒い半透明の枠
        Utility::DrawQuad(
            CVector2D(550, 330),
            CVector2D(850, 450),
            CVector4D(0.0f, 0.0f, 0.0f, 0.75f)
        );

        // エンド名
        const char* endingName[] =
        {
            "エンド1：飢餓陣営",
            "エンド2：羅生門",
            "エンド3：少女と死",
            "エンド4：ムーン・パレス"
        };

        // 強調中かどうか
        bool isLarge =
            m_countFinished &&
            !m_highlightFinished &&
            m_highlightTimer < 15;


        // ① エンド名
        if (m_countFinished && m_highlightIndex == 0 && isLarge)
        {
            FONT("MyFont72")->Draw(
                700, 450,
                1.0f, 1.0f, 1.0f,
                "%s", endingName[m_endingType]
            );
        }
        else
        {
            FONT("MyFont60")->Draw(
                700, 450,
                1.0f, 1.0f, 1.0f,
                "%s", endingName[m_endingType]
            );
        }

        // ② 髪の束数
        if (m_countFinished && m_highlightIndex == 1 && isLarge)
        {
            FONT("MyFont72")->Draw(
                700, 600,
                1.0f, 1.0f, 1.0f,
                "集めた髪の束：%d束",
                m_displayHairCount
            );
        }
        else
        {
            FONT("MyFont60")->Draw(
                700, 600,
                1.0f, 1.0f, 1.0f,
                "集めた髪の束：%d束",
                m_displayHairCount
            );
        }

        // ③ クリアタイム
        int minutes = m_displayTime / 60;
        int seconds = m_displayTime % 60;

        if (m_countFinished && m_highlightIndex == 2 && isLarge)
        {
            FONT("MyFont72")->Draw(
                700, 700,
                1.0f, 1.0f, 1.0f,
                "クリアタイム：%d分%d秒",
                minutes,
                seconds
            );
        }
        else
        {
            FONT("MyFont60")->Draw(
                700, 700,
                1.0f, 1.0f, 1.0f,
                "クリアタイム：%d分%d秒",
                minutes,
                seconds
            );
        }

        // タイトルに戻る案内
        if (m_countFinished && m_highlightFinished)
        {
            FONT("MyFont60")->Draw(
                750, 1000,
                1.0f, 1.0f, 1.0f,
                "Zを押してタイトルへ戻る"
            );
        }
    }
}