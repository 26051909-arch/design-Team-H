
#pragma once
#include"Base/Base.h"

class GRotateSlash : public Base {

private:
    // アニメーションの種類
    enum {
        eAnimRightUp,
        eAnimLeftDown,
    };

    // 斬撃の方向
    enum {
        eDirRightUp,
        eDirRightDown,
        eDirLeftUp,
        eDirLeftDown,
    };

    int m_dir;

    // 向き
    int m_direction;

    // 消滅までのタイマー
    int m_timer;

    // 移動方向
    CVector2D m_move_dir;

    // 移動速度
    float m_speed;

    // 攻撃有効フラグ
    bool m_attack;

    // 反転フラグ
    bool m_flipH;
    bool m_flipV;

    CImage m_img;

public:
    GRotateSlash(const CVector2D& pos, int direction);

    void Update();
    void Draw();
    void Collision(Base* b);
    void SetGRotateSlashAnimation(int anim);

    int m_anim;

    static TexAnimData _anim_data[];
};
