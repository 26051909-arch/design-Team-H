
#include "Game/DorobouT.h"
#include "Game/Field.h"
#include "Game/Player.h"
#include "Game/Inventory.h"
#include "DSlash.h"
#include"Blood.h"


DorobouT::DorobouT(const CVector2D& pos, int direction) : Base(eType_DorobouT)
{
    m_img = COPY_RESOURCE("Dorobou", CImage);

    // 上下方向以外が指定された場合は下向きにする
    if (direction != eDirection_Mae &&
        direction != eDirection_Ushiro)
    {
        direction = eDirection_Mae;
    }

    // 座標設定
    m_pos_old = m_pos = pos;

    // 生成時の座標と向きを保存
    m_startPos = pos;
    m_startDirection = direction;

    // サイズ設定
    m_img.SetSize(96, 96);

    // 中心位置設定
    m_img.SetCenter(48, 94);

    m_rect = CRect(-35, -85, 35, -10);

    // 体力の初期化
    m_hp = 60.0f;

    // 生成されたステージを記録
    m_stage = g_currentStage;

    // 通常状態へ
    m_state = eState_Idle;

    // 向きの初期化
    m_direction = direction;

    m_attack_started = false;
    m_attack_created = false;
    m_attack_cooldown = 0;

    // 視界の設定
    m_sight_len = 190.0f;
    m_sight_height = 80.0f;

    // 反転フラグの初期化
    m_flip = false;

    m_anim = -1;

    // 向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetPlayerAnimation(eAnimWarkMae);
        break;

    case eDirection_Ushiro:
        SetPlayerAnimation(eAnimWarkUshiro);
        break;
    }
}


// --------------------------------------------------
// 通常状態（上下徘徊）
// --------------------------------------------------
void DorobouT::StateIdle()
{
    // 上下の歩行アニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        SetPlayerAnimation(eAnimWarkMae);
        break;

    case eDirection_Ushiro:
        SetPlayerAnimation(eAnimWarkUshiro);
        break;
    }

    m_flip = false;

    // 視界にプレイヤーが入った場合
    if (CheckSight())
    {
        m_state = eState_Chase;
        return;
    }

    // 歩きの移動速度
    const float walk_speed = 6.0f;

    // 向きによって上下に移動
    if (m_direction == eDirection_Mae)
    {
        m_vec.y = walk_speed;
    }
    else if (m_direction == eDirection_Ushiro)
    {
        m_vec.y = -walk_speed;
    }

    m_vec.x = 0.0f;

    // 移動
    m_pos.y += m_vec.y;
}


// --------------------------------------------------
// 追跡状態
// --------------------------------------------------
void DorobouT::StateChase()
{
    // プレイヤーを取得
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    // プレイヤーとの距離を計算
    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);

    // 攻撃を開始する距離
    const float attack_distance = 140.0f;

    // 一定距離まで近づいたら攻撃状態へ
    if (distance <= attack_distance)
    {
        m_state = eState_Attack;
        m_attack_started = false;
        return;
    }

    // 距離がほぼ0なら移動しない
    if (distance < 0.001f)
        return;

    // プレイヤーと保ちたい距離
    const float keep_distance = 140.0f;

    // 移動速度
    const float chase_speed = 7.0f;

    // 移動方向を決める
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

    // 向きに応じてチェイスアニメーションを変更
    switch (m_direction)
    {
    case eDirection_Mae:
        SetPlayerAnimation(eAnimChaseMae);
        m_flip = false;
        break;

    case eDirection_Ushiro:
        SetPlayerAnimation(eAnimChaseUshiro);
        m_flip = false;
        break;

    case eDirection_Left:
        SetPlayerAnimation(eAnimChaseYoko);
        m_flip = false;
        break;

    case eDirection_Right:
        SetPlayerAnimation(eAnimChaseYoko);
        m_flip = true;
        break;
    }

    // 保ちたい距離より離れている場合だけ近づく
    if (distance > keep_distance)
    {
        float move_distance = distance - keep_distance;

        // 1フレームで移動しすぎないようにする
        if (move_distance > chase_speed)
            move_distance = chase_speed;

        // 移動方向を正規化して移動
        m_vec.x = dx / distance;
        m_vec.y = dy / distance;

        m_pos.x += m_vec.x * move_distance;
        m_pos.y += m_vec.y * move_distance;
    }
    else
    {
        // 距離を保つために停止
        m_vec.x = 0;
        m_vec.y = 0;
    }
}


// --------------------------------------------------
// 攻撃状態
// --------------------------------------------------
void DorobouT::StateAttack()
{
    // プレイヤーを取得
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
    {
        m_state = eState_Idle;
        m_attack_started = false;
        return;
    }

    // プレイヤーとの距離を計算
    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);

    // 攻撃を続ける距離
    const float attack_distance = 141.0f;

    // 距離が離れたら追跡状態へ
    if (distance > attack_distance)
    {
        m_state = eState_Chase;
        m_attack_started = false;
        m_attack_cooldown = 0;
        return;
    }

    // プレイヤーの方向を向く
    if (fabs(dx) > fabs(dy))
    {
        m_direction = (dx < 0) ? eDirection_Left : eDirection_Right;
    }
    else
    {
        m_direction = (dy < 0) ? eDirection_Ushiro : eDirection_Mae;
    }

    // 向きに応じて反転
    m_flip = (m_direction == eDirection_Right);

    // 攻撃中でなければ待機時間を減らす
    if (!m_attack_started)
    {
        if (m_attack_cooldown > 0)
        {
            m_attack_cooldown -= 1.0f / 60.0f;
            return;
        }
    }

    int anim = -1;

    // 向きに応じた攻撃アニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimAttackMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimAttackUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimAttackYoko;
        break;
    }

    // 攻撃アニメーションの開始
    if (!m_attack_started && anim != -1)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);

        m_attack_started = true;
        m_attack_created = false;
    }

    // 攻撃アニメーションの終了
    if (m_attack_started && m_img.CheckAnimationEnd())
    {
        // Slashをまだ生成していなければ生成
        if (!m_attack_created)
        {
            new DSlash(m_pos, m_direction);
            m_attack_created = true;
        }

        m_attack_started = false;

        // 次の攻撃までの時間
        m_attack_cooldown = 0.3f;

        // 追跡アニメーションに戻す
        switch (m_direction)
        {
        case eDirection_Mae:
            SetPlayerAnimation(eAnimChaseMae);
            break;

        case eDirection_Ushiro:
            SetPlayerAnimation(eAnimChaseUshiro);
            break;

        case eDirection_Left:
            SetPlayerAnimation(eAnimChaseYoko);
            break;

        case eDirection_Right:
            SetPlayerAnimation(eAnimChaseYoko);
            break;
        }
    }
}


// --------------------------------------------------
// ダメージ状態
// --------------------------------------------------
void DorobouT::StateDamage()
{
    int anim = -1;

    // 向きに応じたダメージアニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimDamageMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimDamageUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimDamageYoko;
        break;
    }

    // アニメーションの開始
    if (m_anim != anim && anim != -1)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);


        // Slashもしくは矢から受けたダメージならBloodを生成
        if (m_damageType == eDamageType_PSlash || m_damageType == eDamageType_Arow)
        {
            new Blood(m_pos, m_direction);
        }
    }

    // アニメーションが終了したら追跡状態へ
    if (m_img.CheckAnimationEnd())
    {
        m_state = eState_Chase;
    }
}


// --------------------------------------------------
// 死亡状態
// --------------------------------------------------
void DorobouT::StateDeath()
{
    int anim = -1;

    // 向きに応じた死亡アニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimDeathMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimDeathUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimDeathYoko;
        break;
    }

    // 死亡アニメーションの開始
    if (m_anim != anim && anim != -1)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);
    }

    // アニメーション終了確認
    if (m_img.CheckAnimationEnd())
    {
        SetKill();
    }
}


// --------------------------------------------------
// 視界判定（上下方向）
// --------------------------------------------------
// --------------------------------------------------
// 視界判定（上下方向）
// --------------------------------------------------
bool DorobouT::CheckSight()
{
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return false;

    float sight_length = GetSightLength();

    // プレイヤーのRectのワールド座標
    float playerLeft = player->m_pos.x + player->m_rect.m_left;
    float playerRight = player->m_pos.x + player->m_rect.m_right;
    float playerTop = player->m_pos.y + player->m_rect.m_top;
    float playerBottom = player->m_pos.y + player->m_rect.m_bottom;

    // 視界の範囲
    float sightLeft = m_pos.x - 40.0f;
    float sightRight = m_pos.x + 40.0f;

    float sightTop;
    float sightBottom;

    if (m_direction == eDirection_Mae)
    {
        sightTop = m_pos.y;
        sightBottom = m_pos.y + sight_length;
    }
    else if (m_direction == eDirection_Ushiro)
    {
        sightTop = m_pos.y - 108.0f - sight_length;
        sightBottom = m_pos.y - 108.0f;
    }
    else
    {
        return false;
    }

    // Rect同士の重なり判定
    if (playerRight < sightLeft ||
        playerLeft > sightRight ||
        playerBottom < sightTop ||
        playerTop > sightBottom)
    {
        return false;
    }

    return true;
}


// --------------------------------------------------
// 壁で視界を止める処理
// --------------------------------------------------
float DorobouT::GetSightLength()
{
    Field* field = dynamic_cast<Field*>(
        Base::FindObject(eType_Field)
        );

    if (field == nullptr)
        return m_sight_len;

    const float check_interval = 4.0f;
    float max_length = m_sight_len;

    for (float length = 0.0f;
        length <= m_sight_len;
        length += check_interval)
    {
        CVector2D checkPos;

        // 下向きの場合
        if (m_direction == eDirection_Mae)
        {
            checkPos = m_pos + CVector2D(0.0f, length);
        }
        // 上向きの場合
        else if (m_direction == eDirection_Ushiro)
        {
            checkPos = m_pos + CVector2D(0.0f, -108.0f - length);
        }
        else
        {
            return m_sight_len;
        }

        int tip = field->GetTip(checkPos);

        // 1以外なら壁として扱う
        if (tip != 1)
        {
            max_length = length;
            break;
        }
    }

    return max_length;
}




// --------------------------------------------------
// 視界描画（上下方向）
// --------------------------------------------------
// --------------------------------------------------
// 視界描画（上下方向）
// --------------------------------------------------
void DorobouT::DrawSight()
{
    float left = m_pos.x - 40.0f;
    float top;

    float sight_length = GetSightLength();

    // 下向きの場合
    if (m_direction == eDirection_Mae)
    {
        top = m_pos.y;
    }
    // 上向きの場合
    else if (m_direction == eDirection_Ushiro)
    {
        top = m_pos.y - 108.0f - sight_length;
    }
    else
    {
        return;
    }

    Utility::DrawQuad(
        CVector2D(left, top) - m_scroll,
        CVector2D(80.0f, sight_length),
        CVector4D(1, 0, 0, 0.25f)
    );
}


// --------------------------------------------------
// 更新処理
// --------------------------------------------------
void DorobouT::Update()
{
    // 自分の所属ステージではない場合
    if (g_currentStage != m_stage)
    {
        // 元の座標に戻す
        m_pos = m_startPos;
        m_pos_old = m_startPos;

        // 元の向きに戻す
        m_direction = m_startDirection;
        m_flip = false;

        // 通常状態に戻す
        m_state = eState_Idle;

        // 移動速度をリセット
        m_vec.x = 0;
        m_vec.y = 0;

        m_attack_started = false;
        m_attack_created = false;
        m_attack_cooldown = 0;

        return;
    }

    // 持ち物一覧が開いている間は停止
    for (auto& b : Base::FindObjects(eType_UI))
    {
        if (Inventory* inv = dynamic_cast<Inventory*>(b))
        {
            if (inv->IsOpen())
                return;
        }
    }

    m_pos_old = m_pos;

    switch (m_state)
    {
    case eState_Idle:
        StateIdle();
        break;

    case eState_Chase:
        StateChase();
        break;

    case eState_Attack:
        StateAttack();
        break;

    case eState_Damage:
        StateDamage();
        break;

    case eState_Death:
        StateDeath();
        break;
    }

    // アニメーション更新
    m_img.UpdateAnimation();
}


// --------------------------------------------------
// 描画処理
// --------------------------------------------------
void DorobouT::Draw()
{
    // 自分の所属ステージではない場合は描画しない
    if (g_currentStage != m_stage)
        return;

    // 通常状態の時だけ視界を描画
    if (m_state == eState_Idle)
    {
        DrawSight();
    }

    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);

    m_img.Draw();

    // DrawRect();
}


// --------------------------------------------------
// 当たり判定処理
// --------------------------------------------------
void DorobouT::Collision(Base* b)
{
    if (g_currentStage != m_stage)
        return;

    switch (b->m_type)
    {
    case eType_Field:
        if (Field* f = dynamic_cast<Field*>(b))
        {
            int t;

            // X軸（横壁）
            t = f->CollisionRect(
                CVector2D(m_pos.x, m_pos_old.y), m_rect
            );

            if (t != 0)
            {
                m_pos.x = m_pos_old.x;
            }

            // Y軸（床・天井）
            t = f->CollisionRect(
                CVector2D(m_pos_old.x, m_pos.y), m_rect
            );

            if (t != 0)
            {
                // 元の位置に戻す
                m_pos.y = m_pos_old.y;

                // 上下の移動方向を反転
                if (m_direction == eDirection_Mae)
                {
                    m_direction = eDirection_Ushiro;
                }
                else if (m_direction == eDirection_Ushiro)
                {
                    m_direction = eDirection_Mae;
                }

                m_vec.y = 0.0f;
            }
        }
        break;

    case eType_Player:
        if (Base::CollisionRect(this, b))
        {
            m_pos = m_pos_old;
        }
        break;
    }
}


// --------------------------------------------------
// ダメージ処理
// --------------------------------------------------
void DorobouT::TakeDamage(int damage, int type)
{
    // HP減少
    m_hp = max(m_hp - damage, 0);

    // ダメージの種類を保存
    m_damageType = (eDamageType)type;

    if (m_hp <= 0)
    {
        m_state = eState_Death;
    }
    else
    {
        m_state = eState_Damage;
    }
}


// --------------------------------------------------
// アニメーション変更
// --------------------------------------------------
void DorobouT::SetPlayerAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    m_anim = anim;

    // 攻撃アニメーションかどうか
    if (anim == eAnimAttackMae ||
        anim == eAnimAttackUshiro ||
        anim == eAnimAttackYoko)
    {
        // 攻撃アニメーションはループさせない
        m_img.ChangeAnimation(anim, false);
    }
    else
    {
        // それ以外はループさせる
        m_img.ChangeAnimation(anim, true);
    }
}


// --------------------------------------------------
// アニメーションデータ
// --------------------------------------------------

static TexAnim _warkMae[] =
{
    {0,7},
    {1,7},
    {2,7},
};

static TexAnim _chaseMae[] =
{
    {0,5},
    {1,5},
    {2,5},
};

static TexAnim _warkUshiro[] =
{
    {6,7},
    {7,7},
    {8,7},
};

static TexAnim _chaseUshiro[] =
{
    {6,5},
    {7,5},
    {8,5},
};

static TexAnim _warkYoko[] =
{
    {12,7},
    {14,7},
    {15,7},
};

static TexAnim _chaseYoko[] =
{
    {12,5},
    {14,5},
    {15,5},
};

static TexAnim _attackMae[] =
{
    {18,6},
    {19,6},
    {20,6},
};

static TexAnim _attackUshiro[] =
{
    {24,6},
    {25,6},
    {26,6},
};

static TexAnim _attackYoko[] =
{
    {30,6},
    {31,6},
    {32,6},
};

static TexAnim _damageMae[] =
{
    {1,4},
    {3,4},
    {1,4},
    {3,4},
    {1,4},
    {3,4},
};

static TexAnim _damageUshiro[] =
{
    {7,4},
    {3,4},
    {7,4},
    {3,4},
    {7,4},
    {3,4},
};

static TexAnim _damageYoko[] =
{
    {14,5},
    {16,5},
    {14,5},
    {16,5},
    {14,5},
};

static TexAnim _deathMae[] =
{
    {36,4},
    {37,4},
    {38,4},
    {39,4},
};

static TexAnim _deathUshiro[] =
{
    {42,4},
    {43,4},
    {44,4},
    {45,4},
};

static TexAnim _deathYoko[] =
{
    {48,4},
    {49,4},
    {50,4},
    {51,4},
};


TexAnimData DorobouT::_anim_data[] =
{
    ANIMDATA(_warkMae),
    ANIMDATA(_chaseMae),
    ANIMDATA(_warkUshiro),
    ANIMDATA(_chaseUshiro),
    ANIMDATA(_warkYoko),
    ANIMDATA(_chaseYoko),
    ANIMDATA(_attackMae),
    ANIMDATA(_attackUshiro),
    ANIMDATA(_attackYoko),
    ANIMDATA(_damageMae),
    ANIMDATA(_damageUshiro),
    ANIMDATA(_damageYoko),
    ANIMDATA(_deathMae),
    ANIMDATA(_deathUshiro),
    ANIMDATA(_deathYoko),
};
