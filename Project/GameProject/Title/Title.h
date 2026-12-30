#pragma once
#include"Base/Base.h"


class Title: public Base
{
private:

	//Œš•¨‰æ‘œ
    CImage m_rashomon_img;

    // ’n–Ê‰æ‘œ
    CImage m_ground_img;

    // ‰J‚Ì‰æ‘œ
    CImage m_rain_img;

    // ‘è–¼‰æ‘œ
    CImage m_title_img;

public:

    Title();

    void Update();
    void Draw();

    static TexAnimData _anim_data[];

};
