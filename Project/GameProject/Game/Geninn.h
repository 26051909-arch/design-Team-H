
#pragma once
#include "Base/Base.h"

class Geninn : public Base
{
private:

    // 行動状態
    enum
    {
        eState_BeforeBattle, // 戦闘開始前
        eState_Idle,         // 待機
        eState_Move,         // ダッシュ移動
        eState_Attack,       // 通常攻撃・飛ぶ斬撃
        eState_RotateAttack, // 回転攻撃
        eState_Guard,        // 防御
        eState_Damage,       // ダメージ
        eState_Death,        // 死亡
    };

    // 向き
    enum
    {
        eDirection_Mae,
        eDirection_Ushiro,
        eDirection_Left,
        eDirection_Right,
    };

    // 攻撃の種類
    enum
    {
        eAttack_Normal,
        eAttack_Slash,
    };

    // アニメーション番号
    enum
    {
        eAnimIdleMae,
        eAnimIdleUshiro,
        eAnimIdleRight,
        eAnimIdleLeft,

        eAnimMoveMae,
        eAnimMoveUshiro,
        eAnimMoveRight,
        eAnimMoveLeft,

        eAnimAttackMae,
        eAnimAttackUshiro,
        eAnimAttackRight,
        eAnimAttackLeft,

        eAnimRotateMae,
        eAnimRotateUshiro,

        eAnimGuardMae,
        eAnimGuardUshiro,
        eAnimGuardRight,
        eAnimGuardLeft,

        eAnimDamageMae,
        eAnimDamageUshiro,
        eAnimDamageRight,
        eAnimDamageLeft,

        eAnimDeathMae,
        eAnimDeathUshiro,
        eAnimDeathRight,
        eAnimDeathLeft,
    };

private:

    CImage m_img;

    float m_hp;
    float m_max_hp;

    int m_state;
    int m_direction;
    int m_anim;
    int m_attack_type;

    int m_stage;

    // 戦闘開始フラグ
    bool m_battle_started;

    // 攻撃を一度だけ発生させるためのフラグ
    bool m_attack_created;

    // 行動・攻撃の時間管理
    float m_action_timer;
    float m_dash_timer;
    float m_guard_timer;

    // 移動速度
    float m_speed;

    // 攻撃判定の距離
    float m_attack_distance;

    // アニメーションの攻撃発生コマ
    int m_attack_frame;

    // 各状態
    void StateBeforeBattle();
    void StateIdle();
    void StateMove();
    void StateAttack();
    void StateRotateAttack();
    void StateGuard();
    void StateDamage();
    void StateDeath();

    // 共通処理
    void SetGeninnAnimation(int anim, bool loop = true);
    void SetDirectionToPlayer();
    int GetIdleAnimation();
    int GetMoveAnimation();
    int GetAttackAnimation();
    int GetGuardAnimation();
    int GetDamageAnimation();
    int GetDeathAnimation();

    // 攻撃処理
    void CreateSlash();
    void AttackPlayer(float damage, float distance);

    // 次の行動を決める
    void SelectNextAction();

    bool m_damage_effect_created;

public:

    enum eDamageType
    {
        eDamageType_PSlash,
        eDamageType_Arow,
    };
    eDamageType m_damageType;

    Geninn(const CVector2D& pos);

    void Update();
    void Draw();
    void Collision(Base* b);

    // 会話終了後に呼び出す
    void StartBattle();

    // プレイヤーから攻撃を受けたとき
    void TakeDamage(int damage, int type, int direction);
    

    float m_invincible_timer; // 無敵時間

    // アニメーションデータ
    static TexAnimData _anim_data[];
};
