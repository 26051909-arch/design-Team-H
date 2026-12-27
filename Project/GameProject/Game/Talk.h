#pragma once
#include <vector>
#include <string>
#include "Base/Base.h"

// 話者（誰が喋っているか）の種類
enum {
    eSpeaker_Player, // 主人公（左側の立ち絵・吹き出しは右向きそのまま）
    eSpeaker_Trader, // 商人（右側の立ち絵・吹き出しを左右反転）
    eSpeaker_Genin,  // 下人（右側の立ち絵・吹き出しを左右反転）
};

// 会話の相手（右側に誰を立たせるか）
enum {
    ePartner_None,   // 相手なし（主人公のひとりごと用）
    ePartner_Trader, // 商人
    ePartner_Genin,  // 下人
};

// 会話1回分のデータ
struct TalkData {
    int         speaker; // 誰が喋るか（eSpeaker_〇〇）
    std::string text;    // セリフ本文
};

class Talk : public Base {
private:
    // ★立ち絵のアニメーション種類
    enum {
        eAnimIdle = 0, // 待機（口を閉じている）
        eAnimTalk,     // 口パク（喋っている）
    };

    CImage m_player_stand; // 主人公の立ち絵
    CImage m_trader_stand; // 商人の絵
    CImage m_genin_stand;  // 下人の絵
    CImage m_fukidashi;    // 吹き出し画像（元画像は右向き）
    CFont* m_font;         // フォント

    int m_partner;         // 今回の会話相手（ePartner_〇〇）

    std::vector<TalkData> m_talk_list; // セリフのリスト
    int         m_index;               // 現在何番目のセリフか
    std::string m_full_text;           // 現在のセリフ全文
    int         m_disp_len;            // 現在表示している文字の長さ
    int         m_timer;               // 文字送りのタイマー


    bool m_open_shop_after;

    // 会話終了後に移行するエンディング
    // -1 = エンディングなし
    //  0 = Ending1
    //  1 = Ending2
    //  2 = Ending3
    //  3 = Ending4
    int m_ending_type;


    // 会話終了後に下人との戦闘を開始するか
    bool m_start_geninn_battle;

public:
    /// <summary>
    /// コンストラクタ
    /// </summary>
    /// <param name="list">流したい会話データのリスト</param>
    /// <param name="partner">右側に立たせる相手（省略するとひとりごと）</param>
    Talk(const std::vector<TalkData>& list, int partner = ePartner_None, bool openShopAfter = false, int endingType = -1, bool startGeninnBattle = false);

    void Update();
    void Draw();

    // ★立ち絵ごとのアニメーションデータ（main.cppの読み込み時に使用）
    static TexAnimData _player_anim_data[];
    static TexAnimData _trader_anim_data[];
    static TexAnimData _genin_anim_data[];
};