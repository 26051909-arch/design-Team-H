#include"Geninn.h"
#include"Field.h"
#include"Player.h"
#include"GNormalSlash.h"
#include"GTobuSlash.h"
#include"GRotateSlash.h"
#include"Blood.h"
#include"GGuard.h"
#include"Talk.h"

#include<cmath>
#include<cstdlib>
#include<algorithm>

// 攻撃アニメーションのコマ番号
// 後で実際のコマ番号に変更する
static const int ATTACK_FRAME = 2;
static const int ROTATE_ATTACK_FRAME = 2;

// 行動を切り替える距離
static const float DASH_START_DISTANCE = 350.0f;
static const float SPECIAL_ATTACK_DISTANCE = 270.0f;

// ダッシュの最大時間
static const float DASH_MAX_TIME = 3.0f;


Geninn::Geninn(const CVector2D& pos) :Base(eType_Geninn)
{
    m_img = COPY_RESOURCE("Geninn", CImage);

    m_pos_old = m_pos = pos;

    m_img.SetSize(96, 96);
    m_img.SetCenter(48, 94);

    m_rect = CRect(-24, -79, 24, 0);

    //HPの初期化
    //m_max_hp = 270.0f;
    m_max_hp = 200.0f;
    m_hp = m_max_hp;

    // 初期状態
    m_state = eState_BeforeBattle;
    m_direction = eDirection_Mae;
    m_anim = -1;

    m_invincible_timer = 0.0f;

    //現在のステージ
    m_stage = g_currentStage;

    //戦闘開始前
    m_battle_started = false;

    m_battle_finished = false;
    m_player_won = false;

    m_result_talk_started = false;

    //攻撃関連
    m_attack_created = false;
    m_attack_frame = ATTACK_FRAME;

    //時間の初期化
    m_action_timer = 2.0f;
    m_dash_timer = 0.0f;
    m_guard_timer = 0.0f;

    // 移動速度
    m_speed = 9.0f;


    m_damage_effect_created = false;

    // 通常攻撃の距離
    m_attack_distance = 100.0f;

    SetGeninnAnimation(eAnimIdleMae);

    // テスト用：生成時に戦闘開始
   // StartBattle();
}


// 戦闘開始
void Geninn::StartBattle()
{
    if (m_battle_started)
        return;

    m_battle_started = true;

    m_state = eState_Idle;
    m_action_timer = 1.5f;

    m_attack_created = false;
}


// アニメーション変更
void Geninn::SetGeninnAnimation(int anim, bool loop)
{
    if (m_anim == anim)
        return;

    m_anim = anim;
    m_img.ChangeAnimation(anim, loop);
}


// プレイヤーの方向を向く
void Geninn::SetDirectionToPlayer()
{
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    if (fabs(dx) > fabs(dy))
    {
        if (dx < 0)
            m_direction = eDirection_Left;
        else
            m_direction = eDirection_Right;
    }
    else
    {
        if (dy < 0)
            m_direction = eDirection_Ushiro;
        else
            m_direction = eDirection_Mae;
    }
}


// 待機アニメーション取得
int Geninn::GetIdleAnimation()
{
    switch (m_direction)
    {
    case eDirection_Mae:
        return eAnimIdleMae;

    case eDirection_Ushiro:
        return eAnimIdleUshiro;

    case eDirection_Left:
        return eAnimIdleLeft;

    case eDirection_Right:
        return eAnimIdleRight;
    }

    return eAnimIdleMae;
}


// 移動アニメーション取得
int Geninn::GetMoveAnimation()
{
    switch (m_direction)
    {
    case eDirection_Mae:
        return eAnimMoveMae;

    case eDirection_Ushiro:
        return eAnimMoveUshiro;

    case eDirection_Left:
        return eAnimMoveLeft;

    case eDirection_Right:
        return eAnimMoveRight;
    }

    return eAnimMoveMae;
}


// 攻撃アニメーション取得
int Geninn::GetAttackAnimation()
{
    switch (m_direction)
    {
    case eDirection_Mae:
        return eAnimAttackMae;

    case eDirection_Ushiro:
        return eAnimAttackUshiro;

    case eDirection_Left:
        return eAnimAttackLeft;

    case eDirection_Right:
        return eAnimAttackRight;
    }

    return eAnimAttackMae;
}


// 防御アニメーション取得
int Geninn::GetGuardAnimation()
{
    switch (m_direction)
    {
    case eDirection_Mae:
        return eAnimGuardMae;

    case eDirection_Ushiro:
        return eAnimGuardUshiro;

    case eDirection_Left:
        return eAnimGuardLeft;

    case eDirection_Right:
        return eAnimGuardRight;
    }

    return eAnimGuardMae;
}


// ダメージアニメーション取得
int Geninn::GetDamageAnimation()
{
    switch (m_direction)
    {
    case eDirection_Mae:
        return eAnimDamageMae;

    case eDirection_Ushiro:
        return eAnimDamageUshiro;

    case eDirection_Left:
        return eAnimDamageLeft;

    case eDirection_Right:
        return eAnimDamageRight;
    }

    return eAnimDamageMae;
}


// 死亡アニメーション取得
int Geninn::GetDeathAnimation()
{
    switch (m_direction)
    {
    case eDirection_Mae:
        return eAnimDeathMae;

    case eDirection_Ushiro:
        return eAnimDeathUshiro;

    case eDirection_Left:
        return eAnimDeathLeft;

    case eDirection_Right:
        return eAnimDeathRight;
    }

    return eAnimDeathMae;
}


// 戦闘開始前
void Geninn::StateBeforeBattle()
{
    SetGeninnAnimation(GetIdleAnimation());
}


// 待機
void Geninn::StateIdle()
{
    const float delta_time = 1.0f / 60.0f;

    m_vec.x = 0;
    m_vec.y = 0;

    SetDirectionToPlayer();
    SetGeninnAnimation(GetIdleAnimation());

    m_action_timer -= delta_time;

    if (m_action_timer <= 0.0f)
    {
        SelectNextAction();
    }
}



// 次の行動を距離によって決める

void Geninn::SelectNextAction()
{
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);

    m_attack_created = false;

    // 次の行動までの待機時間
    m_action_timer = 0.7f;

    // プレイヤーの方向を向く
    SetDirectionToPlayer();

    // 15%の確率でガード
    if (rand() % 100 < 19)
    {
        m_state = eState_Guard;
        m_guard_timer = 0.7f;
        return;
    }

    // プレイヤーが遠い場合はダッシュ
    if (distance > DASH_START_DISTANCE)
    {
        m_state = eState_Move;
        m_dash_timer = DASH_MAX_TIME;
    }
    // プレイヤーが近い場合は特殊攻撃
    else if (distance <= SPECIAL_ATTACK_DISTANCE)
    {
        int random = rand() % 2;

        if (random == 0)
        {
            m_attack_type = eAttack_Slash;
            m_state = eState_Attack;
        }
        else
        {
            m_state = eState_RotateAttack;
        }
    }
    // 中間距離なら通常攻撃
    else
    {
        m_attack_type = eAttack_Normal;
        m_state = eState_Attack;
    }
}



// ダッシュ移動
void Geninn::StateMove()
{
    const float delta_time = 1.0f / 60.0f;

    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    SetDirectionToPlayer();
    SetGeninnAnimation(GetMoveAnimation());

    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);

    // 通常攻撃の範囲に入った
    if (distance <= m_attack_distance)
    {
        m_vec.x = 0;
        m_vec.y = 0;

        m_attack_type = eAttack_Normal;
        m_attack_created = false;

        m_state = eState_Attack;
        return;
    }

    // ダッシュ時間が終了した
    if (m_dash_timer <= 0.0f)
    {
        m_vec.x = 0;
        m_vec.y = 0;

        m_state = eState_Idle;
        m_action_timer = 0.3f;
        return;
    }

    // プレイヤーに向かって移動
    if (distance > 0.001f)
    {
        m_vec.x = dx / distance;
        m_vec.y = dy / distance;

        m_pos.x += m_vec.x * m_speed;
        m_pos.y += m_vec.y * m_speed;
    }

    m_dash_timer -= delta_time;
}


// 飛ぶ斬撃を生成する
void Geninn::CreateSlash()
{
    
}


// プレイヤーに攻撃する
void Geninn::AttackPlayer(float damage, float distance_limit)
{
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);

    if (distance <= distance_limit)
    {
      //  player->TakeDamage(damage, Player::eDamageType_GSlash);
    }
}


// 通常攻撃・飛ぶ斬撃
void Geninn::StateAttack()
{
    SetDirectionToPlayer();

    // 同じ攻撃アニメーションを使用
    SetGeninnAnimation(GetAttackAnimation(), false);

    // 攻撃が発生するコマ
    if (!m_attack_created &&
        m_img.GetIndex() == m_attack_frame &&
        m_img.GetCount() == 0)
    {
        if (m_attack_type == eAttack_Slash)
        {
            // 飛ぶ斬撃
            

            new GTobuSlash(m_pos, m_direction);
        }
        else
        {
            // 通常攻撃

            int direction = GNormalSlash::eDirection_Mae;

            switch (m_direction)
            {
            case eDirection_Mae:
                direction = GNormalSlash::eDirection_Mae;
                break;

            case eDirection_Ushiro:
                direction = GNormalSlash::eDirection_Ushiro;
                break;

            case eDirection_Left:
                direction = GNormalSlash::eDirection_Left;
                break;

            case eDirection_Right:
                direction = GNormalSlash::eDirection_Right;
                break;
            }

            new GNormalSlash(m_pos, direction);
        }

        m_attack_created = true;
    }

    // アニメーション終了
    if (m_img.CheckAnimationEnd())
    {
        m_state = eState_Idle;
        m_action_timer = 0.8f;
    }
}



// 回転攻撃
void Geninn::StateRotateAttack()
{
    SetDirectionToPlayer();

    // 回転攻撃は前後のアニメーションのみ
    int anim = eAnimRotateMae;

    if (m_direction == eDirection_Ushiro)
        anim = eAnimRotateUshiro;
    else
        m_direction = eDirection_Mae;

    SetGeninnAnimation(anim, false);

    // 攻撃が発生するコマ
    if (!m_attack_created &&
        m_img.GetIndex() == ROTATE_ATTACK_FRAME &&
        m_img.GetCount() == 0)
    {
        // 4方向に斬撃を生成
        new GRotateSlash(m_pos, 0); // 右斜め上
        new GRotateSlash(m_pos, 1); // 右斜め下
        new GRotateSlash(m_pos, 2); // 左斜め上
        new GRotateSlash(m_pos, 3); // 左斜め下

        m_attack_created = true;
    }

    // アニメーション終了
    if (m_img.CheckAnimationEnd())
    {
        m_state = eState_Idle;
        m_action_timer = 1.0f;
    }
}



// 防御
void Geninn::StateGuard()
{
    const float delta_time = 1.0f / 60.0f;

    SetDirectionToPlayer();
    SetGeninnAnimation(GetGuardAnimation());

    // GGuardを取得
    GGuard* guard = dynamic_cast<GGuard*>(
        Base::FindObject(eType_GGuard)
        );

    // GGuardがなければ生成
    if (guard == nullptr)
    {
        guard = new GGuard(m_pos, m_direction);
    }

    // 位置と向きを更新
    guard->SetGuardPosition(m_pos, m_direction);

    // 表示する
    guard->SetVisible(true);

    m_guard_timer -= delta_time;

    if (m_guard_timer <= 0.0f)
    {
        guard->SetVisible(false);

        m_state = eState_Idle;
        m_action_timer = 0.8f;
    }
}



// ダメージ
void Geninn::StateDamage()
{
    // GGuardを非表示にする
    GGuard* guard = dynamic_cast<GGuard*>(
        Base::FindObject(eType_GGuard)
        );

    if (guard != nullptr)
    {
        guard->SetVisible(false);
    }

    SetGeninnAnimation(GetDamageAnimation(), false);

    // Bloodを1回だけ生成
    if (!m_damage_effect_created)
    {
        new Blood(m_pos, m_direction);
        m_damage_effect_created = true;
    }

    // アニメーション終了
    if (m_img.CheckAnimationEnd())
    {
        m_damage_effect_created = false;

        m_state = eState_Idle;
        m_action_timer = 0.3f;
    }
}


// 死亡
void Geninn::StateDeath()
{
    int anim = GetDeathAnimation();

    // 死亡アニメーションを開始
    if (m_anim != anim)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);
    }

    // アニメーション終了確認
    if (m_img.CheckAnimationEnd())
    {
        // ここではSetKill()しない
        // 会話・エンディングへ進むため
    }
}

// 更新
void Geninn::Update()
{
    // 自分のステージ以外では動かさない
    if (g_currentStage != m_stage)
        return;


    // プレイヤー敗北時は下人を待機状態にする
    if (m_battle_finished && !m_player_won)
    {
        m_state = eState_Idle;

        m_vec.x = 0;
        m_vec.y = 0;
    }



    // ボス戦終了後の会話を一度だけ開始
    if (m_battle_finished && !m_result_talk_started)
    {
        m_result_talk_started = true;

        Player* player =
            dynamic_cast<Player*>(Base::FindObject(eType_Player));

        if (player != nullptr)
        {
            std::vector<TalkData> talkList;
            int endingType = -1;

            // プレイヤー敗北
            if (!m_player_won)
            {
                talkList = {
                    
                    { eSpeaker_Player, "やめてっ！" },
                    { eSpeaker_Genin, "悪く思うなよ。俺も生きるのに必死なんだ。" },
                    

                };

                endingType = 1;
            }
            // プレイヤー勝利
            else
            {
                int hairCount = player->GetHair();

                // 髪が23束
                if (hairCount >= 23)
                {
                    talkList = {
                        { eSpeaker_Player, "はぁ…はぁ…甘くみないで。" },
                        { eSpeaker_Genin, "どうして…俺が負けたんだ…。" },
                        { eSpeaker_Player, "私はいつ命を落とすか分からない場所で生きてきた。\nさっき悪人になることを決めたあなたとは生き抜く力が違うの。" },
                        { eSpeaker_Genin, "ははは…。どうする？俺を殺すか…？" },
                        { eSpeaker_Player, "命は奪わない。\nだけど、あなたの髪は貰っていく。"},
                        { eSpeaker_Genin, "やめろっ…！\n俺は死人じゃない！" },
                        { eSpeaker_Player, "死人と同じようなものでしょ。\nあなたみたいな碌でも無い人間が傷つこうが、人は気にしな\nいし。" },
                        { eSpeaker_Player, "私からしたら好都合なの。" },




                    };

                    endingType = 3;
                }
                // 髪が1～22束
                else
                {
                    talkList = {
                        { eSpeaker_Player, "はぁ…はぁ…甘くみないで。" },
                        { eSpeaker_Genin, "どうして…俺が負けたんだ…。" },
                        { eSpeaker_Player, "私はいつ命を落とすか分からない場所で生きてきた。\nさっき悪人になることを決めたあなたとは生き抜く力が違うの。" },
                        { eSpeaker_Genin, "ははは…。どうする？俺を殺すか…？" },
                        { eSpeaker_Player, "命は奪わない。\nだけど、刀は貰っていくから。"},
                        { eSpeaker_Player, "売れば少しはお金になるし、これからの護身にもなるでしょ？" },
                        { eSpeaker_Genin, "くそっ…待て…！" },


                    };

                    endingType = 2;
                }
            }

            // 会話終了後に対応するエンディングへ
            new Talk(talkList, ePartner_Genin, false, endingType);
        }
    }

    if (m_invincible_timer > 0.0f)
    {
        m_invincible_timer -= 1.0f / 60.0f;

        if (m_invincible_timer < 0.0f)
            m_invincible_timer = 0.0f;
    }

    m_pos_old = m_pos;


    // 勝敗が決まった後は通常の行動を止める
    if (m_battle_finished)
    {
        if (m_player_won)
        {
            // プレイヤー勝利：死亡アニメーションを再生
            if (m_state == eState_Death)
            {
                StateDeath();
            }
        }
        else
        {
            // プレイヤー敗北：待機アニメーションで停止
            SetGeninnAnimation(GetIdleAnimation());
        }

        m_img.UpdateAnimation();
        return;
    }


    switch (m_state)
    {
    case eState_BeforeBattle:
        StateBeforeBattle();
        break;

    case eState_Idle:
        if (m_battle_started)
            StateIdle();
        break;

    case eState_Move:
        StateMove();
        break;

    case eState_Attack:
        StateAttack();
        break;

    case eState_RotateAttack:
        StateRotateAttack();
        break;

    case eState_Guard:
        StateGuard();
        break;

    case eState_Damage:
        StateDamage();
        break;

    case eState_Death:
        StateDeath();
        break;
    }

    m_img.UpdateAnimation();
}

// 描画
void Geninn::Draw()
{
    if (g_currentStage != m_stage)
        return;

    m_img.SetPos(m_pos);
    m_img.Draw();

    // 戦闘開始前はHPを表示しない
    if (!m_battle_started)
        return;

    // HPバーの位置とサイズ
    CVector2D hpPos(440, 850);
    CVector2D hpSize(1040, 20);

    // HPの割合
    float hpRate = m_hp / m_max_hp;

    if (hpRate < 0.0f)
        hpRate = 0.0f;

    if (hpRate > 1.0f)
        hpRate = 1.0f;

    // 外枠
    Utility::DrawQuad(
        hpPos - CVector2D(4, 4),
        hpSize + CVector2D(8, 8),
        CVector4D(0.75f, 0.65f, 0.45f, 1.0f)
    );

    // 背景
    Utility::DrawQuad(
        hpPos,
        hpSize,
        CVector4D(0.12f, 0.08f, 0.08f, 1.0f)
    );

    // HPゲージ
    Utility::DrawQuad(
        hpPos,
        CVector2D(hpSize.x * hpRate, hpSize.y),
        CVector4D(0.75f, 0.08f, 0.08f, 1.0f)
    );

    // HPの数字
    if (FONT_T())
    {
        FONT_T()->Draw(
            440, 825,       //位置
            1.0f, 1.0f, 1.0f,
            "下人  %d / %d",
            (int)m_hp,
            (int)m_max_hp
        );
    }
}


// 当たり判定
void Geninn::Collision(Base* b)
{
    if (g_currentStage != m_stage)
        return;

    switch (b->m_type)
    {
    case eType_Field:
    {
        Field* field = dynamic_cast<Field*>(b);

        if (field == nullptr)
            break;

        // X方向の壁判定
        int t = field->CollisionRect(
            CVector2D(m_pos.x, m_pos_old.y),
            m_rect
        );

        if (t != 0)
        {
            m_pos.x = m_pos_old.x;
        }

        // Y方向の壁判定
        t = field->CollisionRect(
            CVector2D(m_pos_old.x, m_pos.y),
            m_rect
        );

        if (t != 0)
        {
            m_pos.y = m_pos_old.y;
            m_vec.y = 0;
        }

        break;
    }

    case eType_Player:
        // プレイヤーと重なった場合は押し戻す
        if (Base::CollisionRect(this, b))
        {
            m_pos = m_pos_old;
        }
        break;
    }
}



// ダメージを受ける
void Geninn::TakeDamage(int damage, int type, int direction)
{
    // すでに死亡していたら何もしない
    if (m_state == eState_Death)
        return;


    // 無敵時間中ならダメージを受けない
    if (m_invincible_timer > 0.0f)
        return;


    // ガード中ならガード判定
    if (m_state == eState_Guard)
    {
        bool guardSuccess = false;

        switch (m_direction)
        {
        case eDirection_Mae:
            guardSuccess = (direction == eDirection_Ushiro);
            break;

        case eDirection_Ushiro:
            guardSuccess = (direction == eDirection_Mae);
            break;

        case eDirection_Left:
            guardSuccess = (direction == eDirection_Right);
            break;

        case eDirection_Right:
            guardSuccess = (direction == eDirection_Left);
            break;
        }

        // ガード成功
        if (guardSuccess)
        {
            if (type == eDamageType_PSlash)
            {
                m_hp = max(m_hp - 4, 0);
            }
            else if (type == eDamageType_Arow)
            {
                m_hp = max(m_hp - 6, 0);
            }
           

            // HPが0になった場合
            if (m_hp <= 0.0f)
            {
                m_hp = 0.0f;

                // 下人が倒されたのでプレイヤーの勝利
                m_battle_finished = true;
                m_player_won = true;

                m_state = eState_Death;
            }

            // ガード状態を維持
            return;
        }
    }

    // GGuardを非表示にする
    GGuard* guard = dynamic_cast<GGuard*>(
        Base::FindObject(eType_GGuard)
        );

    if (guard != nullptr)
    {
        guard->SetVisible(false);
    }


   
   // 通常ダメージ
    m_hp = (std::max)(0.0f, m_hp - damage);

    if (m_hp <= 0.0f)
    {
        m_hp = 0.0f;

        // 下人が倒されたのでプレイヤーの勝利
        m_battle_finished = true;
        m_player_won = true;

        m_state = eState_Death;
    }
    else
    {
        // 無敵時間を設定
        m_invincible_timer = 0.8f;

        // 回転攻撃中なら攻撃を中断しない
        if (m_state == eState_RotateAttack)
        {
            return;
        }

        // それ以外は通常のダメージ状態へ
        m_state = eState_Damage;

        m_damage_effect_created = false;
        m_attack_created = false;
    }
}


// ----------------------------------------
// アニメーションデータ
// ----------------------------------------

static TexAnim _idleMae[] =
{
    {0,12},
    {1,12},
};

static TexAnim _idleUshiro[] =
{
    {12,12},
    {13,12},
};

static TexAnim _idleRight[] =
{
    {24,12},
    {25,12},
};

static TexAnim _idleLeft[] =
{
    {36,12},
    {37,12},
};


static TexAnim _moveMae[] =
{
    {48,4},
    {49,4},
};

static TexAnim _moveUshiro[] =
{
    {60,4},
    {61,4},
};

static TexAnim _moveRight[] =
{
    {72,4},
    {73,4},
    {74,4},
};

static TexAnim _moveLeft[] =
{
    {84,4},
    {85,4},
    {86,4},
};


static TexAnim _attackMae[] =
{
    {96,3},
    {97,3},
    {98,3},
    {99,3},
};

static TexAnim _attackUshiro[] =
{
    {108,3},
    {109,3},
    {110,3},
};

static TexAnim _attackRight[] =
{
    {120,3},
    {121,3},
    {122,3},
};

static TexAnim _attackLeft[] =
{
    {132,3},
    {133,3},
    {134,3},
 
};


static TexAnim _rotateMae[] =
{
    {144,30},
    {145,3},
    {146,3},
    {147,3},
    {148,3},
    {149,3},
    {150,3},
    {151,3},
    {152,3},
    {153,3},

};

static TexAnim _rotateUshiro[] =
{
    {156,30},
    {157,3},
    {158,3},
    {159,3},
    {160,3},
    {161,3},
    {162,3},
   

};


static TexAnim _guardMae[] =
{
    {168,1},
};

static TexAnim _guardUshiro[] =
{
    {180,1},
};

static TexAnim _guardRight[] =
{
    {192,1},
};

static TexAnim _guardLeft[] =
{
    {204,1},
};


static TexAnim _damageMae[] =
{
    {0,4},
    {2,4},
    {1,4},
    {2,4},
    {0,4},
    {2,4},
};

static TexAnim _damageUshiro[] =
{
    {12,4},
    {2, 4},
    {13,4},
    {2, 4},
    {12,4},
    {2, 4},

};

static TexAnim _damageRight[] =
{
    {24,4},
    {2, 4},
    {25,4},
    {2, 4},
    {24,4},
    {2, 4},

};

static TexAnim _damageLeft[] =
{
    {36,4},
    {2, 4},
    {37,4},
    {2, 4},
    {36,4},
    {2, 4},
};


static TexAnim _deathMae[] =
{
    {216, 3},
    {217, 3},
    {218, 3},
    {219, 3},

};

static TexAnim _deathUshiro[] =
{
    {0, 1},
};

static TexAnim _deathRight[] =
{
    {240, 3},
    {241, 3},
    {242, 3},
    {243, 3},

};

static TexAnim _deathLeft[] =
{
    {252, 3},
    {253, 3},
    {254, 3},
    {255, 3},

};


// アニメーションの登録順はGeninn.hのenumと合わせる
TexAnimData Geninn::_anim_data[] =
{
    ANIMDATA(_idleMae),
    ANIMDATA(_idleUshiro),
    ANIMDATA(_idleRight),
    ANIMDATA(_idleLeft),

    ANIMDATA(_moveMae),
    ANIMDATA(_moveUshiro),
    ANIMDATA(_moveRight),
    ANIMDATA(_moveLeft),

    ANIMDATA(_attackMae),
    ANIMDATA(_attackUshiro),
    ANIMDATA(_attackRight),
    ANIMDATA(_attackLeft),

    ANIMDATA(_rotateMae),
    ANIMDATA(_rotateUshiro),

    ANIMDATA(_guardMae),
    ANIMDATA(_guardUshiro),
    ANIMDATA(_guardRight),
    ANIMDATA(_guardLeft),

    ANIMDATA(_damageMae),
    ANIMDATA(_damageUshiro),
    ANIMDATA(_damageRight),
    ANIMDATA(_damageLeft),

    ANIMDATA(_deathMae),
    ANIMDATA(_deathUshiro),
    ANIMDATA(_deathRight),
    ANIMDATA(_deathLeft),
};