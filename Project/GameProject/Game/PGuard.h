#pragma once
#include"Base/Base.h"


class PGuard : public Base
{
private:
	//アニメーションの種類
	enum {
		eAnimMae,
		eAnimMigi,
	};

    // 向き
    enum
    {
        eDirection_Mae,
        eDirection_Ushiro,
        eDirection_Left,
        eDirection_Right,
    };

    CImage m_img;

    int m_direction;
    int m_anim;

    bool m_flipH;
    bool m_flipV;

    
    bool m_visible;


public:
    PGuard(const CVector2D& pos, int direction);

    void Update();
    void Draw();

    void SetPGuardAnimation(int anim);
    void SetVisible(bool visible) { m_visible = visible; }
    void SetGuardPosition(const CVector2D& pos, int direction);

    static TexAnimData _anim_data[];

};
