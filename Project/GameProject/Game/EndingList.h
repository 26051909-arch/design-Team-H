#pragma once
#include"Base/Base.h"


class EndingList : public Base
{
private:

    // エンディング一覧のイラスト
    CImage m_ending_img[4];

public:

    // コンストラクタ
    EndingList();

    // 更新
    void Update();

    // 描画
    void Draw();
};
