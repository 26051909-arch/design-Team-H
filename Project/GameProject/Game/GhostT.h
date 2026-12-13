#pragma once
#include "Base/Base.h"

class GhostT : public Base
{
private:
    // アニメーションの種類
    enum {
        eAnimWarkMae = 0,
        eAnimChaseMae,
        eAnimWarkUshiro,
        eAnimChaseUshiro,
        eAnimWarkYoko,
        eAnimChaseYoko,
        eAnimAttackMae,
        eAnimAttackUshiro,
        eAnimAttackYoko,
        eAnimDeathMae,
        eAnimDeathMaeC,
        eAnimDeathUshiro,
        eAnimDeathUshiroC,
        eAnimDeathYoko,
        eAnimDeathYokoC,
    };

    // 状態
    enum {
        eState_Idle,
        eState_Chase,
        eState_Attack,
        eState_Death,
    };

    void StateIdle();
    void StateChase();
    void StateAttack();
    void StateDeath();

    int m_state;
    int m_direction;
    bool m_flip;

    float m_sight_len;
    float m_sight_height;

    float m_hp;

    CImage m_img;

public:

    // 亡霊の向き
    enum {
        eDirection_Mae,
        eDirection_Ushiro,
        eDirection_Left,
        eDirection_Right,
    };

    GhostT(const CVector2D& pos, int direction);

    bool CheckSight();
    void DrawSight();

    void Update();
    void Draw();
    void Collision(Base* b);

    // 死亡処理
    void SetDeath();

    void SetPlayerAnimation(int anim);
    //void TakeDamage(float damage);

    int m_anim;
    int m_stage;


    bool m_attack_started;

    // 攻撃後の待機時間
    float m_attack_cooldown;

    float GetSightLength();


    // 生成時の座標と向き
    CVector2D m_startPos;
    int m_startDirection;

    static TexAnimData _anim_data[];
};