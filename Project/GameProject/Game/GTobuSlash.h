#pragma once
#include "Base/Base.h"

class GTobuSlash : public Base
{
private:
    enum {
        eAnimTobuSlash,
    };

    // 向き
    int m_direction;

    // 反転フラグ
    bool m_flip;

    // 攻撃有効フラグ
    bool m_attack;

    // 移動速度
    float m_speed;

    CImage m_img;

public:
    // 斬撃の向き
    enum
    {
        eDirection_Mae,
        eDirection_Ushiro,
        eDirection_Left,
        eDirection_Right,
    };

    // 斬撃の生存フレーム数
    int m_life_count;

    GTobuSlash(const CVector2D& pos, int direction);

    void Update();
    void Draw();
    void Collision(Base* b);
    void SetGTobuSlashAnimation(int anim);

    // 現在のアニメーション
    int m_anim;

    // 移動方向
    CVector2D m_move_dir;

    static TexAnimData _anim_data[];
};