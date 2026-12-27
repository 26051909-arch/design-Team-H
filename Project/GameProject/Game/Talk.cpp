#include"Talk.h"
#include"Trader.h"
#include"Ending.h"
#include "Geninn.h"

extern int g_trader_talk_count;
extern bool g_trader_left_room_after_talk;

// 【主人公】口閉じ・口パク
static TexAnim _player_idle[] = {
    { 0, 10 }, // 0番: 口を閉じた絵
};
static TexAnim _player_talk[] = {
    { 0, 4 },  // 0番: 口閉じ（4フレーム）
    { 1, 4 },  // 1番: 口開き（4フレーム）
};
TexAnimData Talk::_player_anim_data[] = {
    ANIMDATA(_player_idle), // eAnimIdle (0)
    ANIMDATA(_player_talk), // eAnimTalk (1)
};


// 【商人】口閉じ・口パク
static TexAnim _trader_idle[] = {
    { 0, 10 },
};
static TexAnim _trader_talk[] = {
    { 0, 6 },
    { 1, 6 },
};
TexAnimData Talk::_trader_anim_data[] = {
    ANIMDATA(_trader_idle),
    ANIMDATA(_trader_talk),
};


// 【下人】口閉じ・口パク
static TexAnim _genin_idle[] = {
    { 0, 10 },
};
static TexAnim _genin_talk[] = {
    { 0, 6 },
    { 1, 6 },
};
TexAnimData Talk::_genin_anim_data[] = {
    ANIMDATA(_genin_idle),
    ANIMDATA(_genin_talk),
};


//コンストラクタ
Talk::Talk(const std::vector<TalkData>& list, int partner, bool openShopAfter, int endingType, bool startGeninnBattle)
    : Base(eType_Talk)
{
    m_open_shop_after = openShopAfter;
    m_ending_type = endingType;
    m_start_geninn_battle = startGeninnBattle;

    m_font = GET_RESOURCE("MyFont36", CFont);
    m_player_stand = COPY_RESOURCE("Stand_Player", CImage);
    m_trader_stand = COPY_RESOURCE("Stand_Trader", CImage);
    m_genin_stand = COPY_RESOURCE("Stand_Genin", CImage);
    m_fukidashi = COPY_RESOURCE("Fukidashi", CImage);


    // 初期アニメーションは「口閉じ(eAnimIdle)」にしておく
    m_player_stand.ChangeAnimation(eAnimIdle, true);
    m_trader_stand.ChangeAnimation(eAnimIdle, true);
    m_genin_stand.ChangeAnimation(eAnimIdle, true);


    // 立ち絵のサイズ設定（実際の画像サイズに合わせて調整してください）
    m_player_stand.SetSize(400, 800);
    m_trader_stand.SetSize(400, 800);
    m_genin_stand.SetSize(400, 800);

    // 吹き出しのサイズ設定
    m_fukidashi.SetSize(900, 260);

    m_partner = partner;
    m_talk_list = list;
    m_index = 0;
    m_disp_len = 0;
    m_timer = 0;


    // 最初のセリフをセット
    if (!m_talk_list.empty()) {
        m_full_text = m_talk_list[0].text;
    }
    else {
        SetKill();
    }
}




void Talk::Update()
{
    if (m_talk_list.empty()) return;


    // Zキー（eButton1）が押されたとき
    if (PUSH(CInput::eButton1)) {
        // 1. 文字がまだ途中なら一気に最後まで表示（スキップ）
        if (m_disp_len < (int)m_full_text.length()) {
            m_disp_len = (int)m_full_text.length();
        }
        // 2. 最後まで出ていれば次のセリフへ
        else {
            m_index++;
            if (m_index < (int)m_talk_list.size()) {
                m_full_text = m_talk_list[m_index].text;
                m_disp_len = 0;
                m_timer = 0;
            }
            // 全ての会話が終わったらこのオブジェクトを削除
            else {

                // 商人との会話を最後まで終えた
                if (m_partner == ePartner_Trader) {

                    // 次の会話段階へ進める
                    if (g_trader_talk_count == 0 || g_trader_left_room_after_talk) {
                        g_trader_talk_count++;
                    }

                    // 次回の入室に備えてリセット
                    g_trader_left_room_after_talk = false;
                }

                // 商人との会話が終わったらショップを開く
                if (m_open_shop_after) {
                    Trader* trader =
                        dynamic_cast<Trader*>(Base::FindObject(eType_Trader));

                    if (trader) {
                        trader->OpenShop();
                    }
                }

                // 会話終了後に下人との戦闘を開始
                if (m_start_geninn_battle)
                {
                    Geninn* geninn =
                        dynamic_cast<Geninn*>(Base::FindObject(eType_Geninn));

                    if (geninn != nullptr)
                    {
                        geninn->StartBattle();
                    }
                }

                // 指定されたエンディングへ移行する
                if (m_ending_type >= 0)
                {
                    new Ending(m_ending_type);

                }

                SetKill();
                return;
            }
        }
    }


    // 1文字ずつ流す処理
    if (m_disp_len < (int)m_full_text.length())
    {
        if (++m_timer >= 3)
        {
            m_timer = 0;

            // 次の文字へ進める
            unsigned char c = (unsigned char)m_full_text[m_disp_len];

            if (c == '\n')
            {
                // 改行は1バイト
                m_disp_len += 1;
            }
            else
            {
                // 日本語（Shift-JIS）は2バイト
                m_disp_len += 2;
            }

            if (m_disp_len > (int)m_full_text.length())
            {
                m_disp_len = (int)m_full_text.length();
            }
        }
    }

    // ★「文字が流れている最中」かつ「自分が話者」のときだけ口パクさせる
    bool is_talking = (m_disp_len < (int)m_full_text.length());
    int  speaker = m_talk_list[m_index].speaker;


    // 主人公の口パク判定・更新
    if (speaker == eSpeaker_Player && is_talking) {
        m_player_stand.ChangeAnimation(eAnimTalk, true);
    }
    else {
        m_player_stand.ChangeAnimation(eAnimIdle, true);
    }
    m_player_stand.UpdateAnimation();


    // 商人の口パク判定・更新
    if (m_partner == ePartner_Trader) {
        if (speaker == eSpeaker_Trader && is_talking) {
            m_trader_stand.ChangeAnimation(eAnimTalk, true);
        }
        else {
            m_trader_stand.ChangeAnimation(eAnimIdle, true);
        }
        m_trader_stand.UpdateAnimation();
    }


    // 下人の口パク判定・更新
    if (m_partner == ePartner_Genin) {
        if (speaker == eSpeaker_Genin && is_talking) {
            m_genin_stand.ChangeAnimation(eAnimTalk, true);
        }
        else {
            m_genin_stand.ChangeAnimation(eAnimIdle, true);
        }
        m_genin_stand.UpdateAnimation();
    }

}


void Talk::Draw()
{
    if (m_talk_list.empty() || m_index >= (int)m_talk_list.size()) return;

    TalkData cur = m_talk_list[m_index];

    // 1. 立ち絵の描画（喋っている側を明るく、相手を少し暗く）
    float p_col = (cur.speaker == eSpeaker_Player) ? 1.0f : 0.5f;
    m_player_stand.SetPos(100, 550);
    m_player_stand.SetColor(p_col, p_col, p_col, 1.0f);
    m_player_stand.Draw();


    if (m_partner == ePartner_Trader) {
        float t_col = (cur.speaker == eSpeaker_Trader) ? 1.0f : 0.5f;
        m_trader_stand.SetPos(1420, 550);
        m_trader_stand.SetColor(t_col, t_col, t_col, 1.0f);
        m_trader_stand.Draw();
    }
    else if (m_partner == ePartner_Genin) {
        float g_col = (cur.speaker == eSpeaker_Genin) ? 1.0f : 0.5f;
        m_genin_stand.SetPos(1420, 550);
        m_genin_stand.SetColor(g_col, g_col, g_col, 1.0f);
        m_genin_stand.Draw();
    }


    // 2. 吹き出しの描画（主人公は右向き、相手は左右反転）
    bool flip = (cur.speaker != eSpeaker_Player);
    float fukidashi_x = flip ? 540.0f : 480.0f;
    float fukidashi_y = 750.0f;

    m_fukidashi.SetPos(fukidashi_x, fukidashi_y);
    m_fukidashi.SetFlipH(flip);
    m_fukidashi.Draw();


    // 3. 吹き出しの上の名前 ＆ 吹き出し内のセリフ描画
    if (FONT("MyFont36")) {
        const char* name = "少女";
        if (cur.speaker == eSpeaker_Trader) name = "商人";
        if (cur.speaker == eSpeaker_Genin)  name = "下人";

        FONT("MyFont36")->Draw((int)fukidashi_x + 60, (int)fukidashi_y - 10, 1.0f, 1.0f, 0.2f, "%s", name);

        // 表示する文字を取得
        std::string sub = m_full_text.substr(0, m_disp_len);

        // 改行ごとに分割して描画
        int line = 0;
        int start = 0;

        while (start <= (int)sub.length())
        {
            // 次の改行位置を探す
            int end = (int)sub.find('\n', start);

            // 改行が見つからなければ最後まで
            if (end == (int)std::string::npos)
            {
                end = (int)sub.length();
            }

            // 1行分の文字を取り出す
            std::string lineText = sub.substr(start, end - start);

            // 1行ずつ描画（行ごとに下へ移動）
            FONT("MyFont36")->Draw(
                (int)fukidashi_x + 80,
                (int)fukidashi_y + 70 + line * 45,
                0.0f, 0.0f, 0.0f,
                "%s", lineText.c_str()
            );

            // 最後まで来たら終了
            if (end == (int)sub.length())
                break;

            start = end + 1;
            line++;
        }

        if (m_disp_len >= (int)m_full_text.length()) {
            FONT("MyFont36")->Draw((int)fukidashi_x + 700, (int)fukidashi_y + 200, 0.3f, 0.3f, 0.3f, "▼[Z]");
        }
    }

}