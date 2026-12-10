#pragma once
#include <vector>
#include <string>
#include "../Base/Base.h"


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


    CImage m_player_stand;      //主人公の立ち絵
    CImage m_trader_stand;      //商人の立ち絵
    CImage m_geninn_stand;      //下人の立ち絵

    CImage m_fukidashi;         //吹き出し

    CFont* m_font;              //フォント


    int m_partner;      //今回の会話相手


    std::vector<std::string> m_textList; // 複数の文章を入れる配列
    int         m_textIndex;             // 現在何番目の文章か


    std::string m_fullText;   // 現在のセリフ全文
    int         m_dispLen;    // 現在画面に表示している文字の長さ
    int         m_timer;      // 文字を増やすタイミングを測るタイマー

public:

    Talk(const std::vector<TalkData>& list, int partner = ePartner_None);

    void Update();
    void Draw();

    static TexAnimData _player_anim_data[];
    static TexAnimData _trader_anim_data[];
    static TexAnimData _geninn_anim_data[];

};
