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

    //–Ø‚Ì‰æ‘œ
    CImage m_tree1;
    CImage m_tree2;

    //l‚Ì‰æ‘œ
    CImage m_human1;
    CImage m_human2;



    // —‹‚Ì‰‰o
    int m_lightningTimer;  // —‹‚ªŒõ‚é‚Ü‚Å‚ÌŠÔ
    int m_lightningCount;  // Œõ‚Á‚Ä‚¢‚éŠÔ
    bool m_lightningFlash; // —‹‚ªŒõ‚Á‚Ä‚¢‚é‚©

public:

    Title();

    void Update();
    void Draw();

    static TexAnimData _anim_data[];

};
