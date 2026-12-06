#pragma once
#include"Base/Base.h"


class UI : public Base {
private:
    CImage m_img_attack; // 「攻撃」画像
    CImage m_img_guard;  // 「守る」画像
    CImage m_img_dash;   // 「ダッシュ」画像
    CImage m_img_item;   // 「持ち物」画像
    CImage m_img_return;   // 「戻る」画像



    CFont* m_font;       // 「マウス左」「マウス右」などのテキスト表示用


public:
    UI();
    void Update(); // UIは更新処理が不要なら空でOK
    void Draw();
};
