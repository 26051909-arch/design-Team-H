#pragma once
#include "Base/Base.h"
#include <vector>
#include <string>

class Opening : public Base
{
private:

    // オープニング背景画像
    CImage m_img;

    // オープニング文章
    std::vector<std::string> m_textList;

    // 現在の文章番号
    int m_textIndex;

    // 現在表示している文字数
    int m_dispLen;

    // 文字送りタイマー
    int m_textTimer;

    // 最後の文章まで終了したか
    bool m_textFinished;

    // 改行位置で待機しているか
    bool m_waitNextLine;

public:

    Opening();

    void Update();
    void Draw();
};