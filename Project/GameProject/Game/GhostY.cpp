#include"GhostY.h"
#include"Field.h"
#include"Player.h"
#include"Fire.h"
#include"Game/Inventory.h"
#include<cmath>


GhostY::GhostY(const CVector2D& pos, int direction) : Base(eType_GhostY)
{
    m_img = COPY_RESOURCE("Ghost", CImage);
    //座標設定
    m_pos_old = m_pos = pos;

    // 生成時の座標と向きを保存
    m_startPos = pos;
    m_startDirection = direction;

    //サイズ設定
    m_img.SetSize(128, 128);
    //中心位置設定
    m_img.SetCenter(64, 123);
   m_rect = CRect(-32, -90, 32, -10);


    //体力の初期化(最大20)
    m_hp = 20.0f;

    // 生成されたステージを記録
    m_stage = g_currentStage;

    //通常状態へ
    m_state = eState_Idle;
    //向きの初期化
    m_direction = direction;


    m_attack_started = false;
    m_attack_cooldown = 0;

    //視界の設定
    m_sight_len = 270.0f;
    m_sight_height = 80.0f;


    //反転フラグの初期化
    m_flip = (m_direction == eDirection_Left);

    m_anim = -1;

    //向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetPlayerAnimation(eAnimWarkMae);
        break;

    case eDirection_Ushiro:
        SetPlayerAnimation(eAnimWarkUshiro);
        break;

    case eDirection_Left:
    case eDirection_Right:
        SetPlayerAnimation(eAnimWarkYoko);
        break;
    }
}


void GhostY::StateIdle()
{

    // 通常歩行アニメーションに戻す
    switch (m_direction)
    {
    case eDirection_Mae:
        SetPlayerAnimation(eAnimWarkMae);
        m_flip = false;
        break;

    case eDirection_Ushiro:
        SetPlayerAnimation(eAnimWarkUshiro);
        m_flip = false;
        break;

    case eDirection_Left:
        SetPlayerAnimation(eAnimWarkYoko);
        m_flip = true;
        break;

    case eDirection_Right:
        SetPlayerAnimation(eAnimWarkYoko);
        m_flip = false;
        break;
    }


    //視界にプレイヤーが入った場合
    if (CheckSight())
    {
        m_state = eState_Chase;
        return;
    }


    //歩きの移動速度
    const float walk_speed = 3.7f;

    //移動方向によって速度を変更
    if (m_direction == eDirection_Left)
    {
        m_vec.x = -walk_speed;
    }
    else if (m_direction == eDirection_Right)
    {
        m_vec.x = walk_speed;
    }
    else
    {
        // 前後を向いている場合は右向きにする
        m_direction = eDirection_Right;
        m_vec.x = walk_speed;
        m_flip = false;
    }

    //移動
    m_pos.x += m_vec.x;

}


void GhostY::StateChase()
{

    //追跡処理
    //プレイヤーを取得
    Player* player = dynamic_cast<Player*>
        (
            Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    //プレイヤーとの距離を計算
    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);


    // 攻撃後の待機時間を減らす
    if (m_attack_cooldown > 0)
    {
        m_attack_cooldown -= 1.0f / 60.0f;
    }

    // 一定距離まで近づいたら攻撃状態へ
    if (distance <= 260.0f && m_attack_cooldown <= 0)
    {
        m_state = eState_Attack;
        return;
    }


    // 距離がほぼ0なら移動しない
    if (distance < 0.001f)
        return;

    // プレイヤーと保ちたい距離（ここを調整）
    const float keep_distance = 250.0f;


    //移動速度
    const float chase_speed = 4.5f;

    // 移動方向を決める
    if (fabs(dx) > fabs(dy))
    {
        // 左右方向
        if (dx < 0)
            m_direction = eDirection_Left;
        else
            m_direction = eDirection_Right;
    }
    else
    {
        // 上下方向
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
        m_flip = true;
        break;

    case eDirection_Right:
        SetPlayerAnimation(eAnimChaseYoko);
        m_flip = false;
        break;
    }


    // 保ちたい距離より離れている場合だけ近づく
    if (distance > keep_distance)
    {
        float move_distance = distance - keep_distance;

        // 1フレームで移動しすぎないようにする
        if (move_distance > chase_speed)
            move_distance = chase_speed;

        // プレイヤーに向かう移動量
        float moveX = (dx / distance) * move_distance;
        float moveY = (dy / distance) * move_distance;

        // Fieldを取得
        Field* field = dynamic_cast<Field*>(
            Base::FindObject(eType_Field)
            );

        // 移動できた量
        float movedX = 0.0f;
        float movedY = 0.0f;

        // X方向とY方向のどちらを優先するか決める
        if (fabs(dx) > fabs(dy))
        {
            // X方向を優先
            if (field == nullptr ||
                field->CollisionRect(
                    CVector2D(m_pos.x + moveX, m_pos.y), m_rect
                ) == 0)
            {
                m_pos.x += moveX;
                movedX = moveX;
            }

            // Y方向も確認
            if (field == nullptr ||
                field->CollisionRect(
                    CVector2D(m_pos.x, m_pos.y + moveY), m_rect
                ) == 0)
            {
                m_pos.y += moveY;
                movedY = moveY;
            }
        }
        else
        {
            // Y方向を優先
            if (field == nullptr ||
                field->CollisionRect(
                    CVector2D(m_pos.x, m_pos.y + moveY), m_rect
                ) == 0)
            {
                m_pos.y += moveY;
                movedY = moveY;
            }

            // X方向も確認
            if (field == nullptr ||
                field->CollisionRect(
                    CVector2D(m_pos.x + moveX, m_pos.y), m_rect
                ) == 0)
            {
                m_pos.x += moveX;
                movedX = moveX;
            }
        }

        m_vec.x = movedX;
        m_vec.y = movedY;
    }
    else
    {
        // 距離を保つために停止
        m_vec.x = 0;
        m_vec.y = 0;
    }


}


void GhostY::StateAttack()
{

    //攻撃開始時の処理
    if (!m_attack_started)
    {
        m_attack_started = true;


        //移動を停止
        m_vec.x = 0;
        m_vec.y = 0;


        // 攻撃アニメーションを設定
        switch (m_direction)
        {
        case eDirection_Mae:
            SetPlayerAnimation(eAnimAttackMae);
            m_flip = false;
            break;

        case eDirection_Ushiro:
            SetPlayerAnimation(eAnimAttackUshiro);
            m_flip = false;
            break;

        case eDirection_Left:
            SetPlayerAnimation(eAnimAttackYoko);
            m_flip = true;
            break;

        case eDirection_Right:
            SetPlayerAnimation(eAnimAttackYoko);
            m_flip = false;
            break;
        }

        // m_attack_timer = 0;
        return;

    }

    //アニメーションの終了を確認
    if (m_img.CheckAnimationEnd())
    {
        // プレイヤーを取得
        Player* player = dynamic_cast<Player*>(
            Base::FindObject(eType_Player)
            );

        if (player != nullptr)
        {
            // プレイヤーの方向を計算
            float dx = player->m_pos.x - m_pos.x;
            float dy = player->m_pos.y - m_pos.y;

            // 火の玉の向きを決定
            int direction;

            if (fabs(dx) > fabs(dy))
            {
                if (dx < 0)
                    direction = Fire::eDirection_Left;
                else
                    direction = Fire::eDirection_Right;
            }
            else
            {
                if (dy < 0)
                    direction = Fire::eDirection_Ushiro;
                else
                    direction = Fire::eDirection_Mae;
            }

            // 火の玉を生成
            new Fire(m_pos, direction);
        }


        // 攻撃状態をリセット
        m_attack_started = false;

        // 次の攻撃まで5秒待つ
        m_attack_cooldown = 2.5f;

        // 追跡状態に戻す
        m_state = eState_Chase;

    }
}


void GhostY::StateDeath()
{
    // 死亡アニメーションが終了したら削除
    if (m_img.CheckAnimationEnd())
    {
        SetKill();
    }
}



void GhostY::SetDeath()
{
    // すでに死亡していたら何もしない
    if (m_state == eState_Death)
        return;

    // 被弾したときにチェイス状態だったか記録
    bool wasChasing = (m_state == eState_Chase);

    // 死亡状態に変更
    m_state = eState_Death;

    // 移動を停止
    m_vec.x = 0;
    m_vec.y = 0;

    // 向きとチェイス状態に応じて死亡アニメーションを設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetPlayerAnimation(wasChasing ? eAnimDeathMaeC : eAnimDeathMae);
        m_flip = false;
        break;

    case eDirection_Ushiro:
        SetPlayerAnimation(wasChasing ? eAnimDeathUshiroC : eAnimDeathUshiro);
        m_flip = false;
        break;

    case eDirection_Left:
        SetPlayerAnimation(wasChasing ? eAnimDeathYokoC : eAnimDeathYoko);
        m_flip = true;
        break;

    case eDirection_Right:
        SetPlayerAnimation(wasChasing ? eAnimDeathYokoC : eAnimDeathYoko);
        m_flip = false;
        break;
    }
}


bool GhostY::CheckSight()
{
    // プレイヤーを取得
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return false;

    // プレイヤーのRectをワールド座標に変換
    float playerLeft =
        player->m_pos.x + player->m_rect.m_left;

    float playerRight =
        player->m_pos.x + player->m_rect.m_right;

    float playerTop =
        player->m_pos.y + player->m_rect.m_top;

    float playerBottom =
        player->m_pos.y + player->m_rect.m_bottom;

    // 視界の上下範囲
    float sightTop = m_pos.y - 108.0f;
    float sightBottom = sightTop + m_sight_height;

    // プレイヤーのRectが上下方向で重なっているか
    if (playerBottom < sightTop ||
        playerTop > sightBottom)
    {
        return false;
    }

    // 壁で遮られた分を考慮した視界の長さ
    float sight_length = GetSightLength();

    // 右向きの場合
    if (m_direction == eDirection_Right)
    {
        float sightLeft = m_pos.x + 32.0f;
        float sightRight = sightLeft + sight_length;

        return playerRight >= sightLeft &&
            playerLeft <= sightRight;
    }

    // 左向きの場合
    if (m_direction == eDirection_Left)
    {
        float sightRight = m_pos.x - 32.0f;
        float sightLeft = sightRight - sight_length;

        return playerRight >= sightLeft &&
            playerLeft <= sightRight;
    }

    return false;
}


void GhostY::DrawSight()
{
    float left;
    float top = m_pos.y - 90.0f;

    float sight_length = GetSightLength();

    //右向きの場合
    if (m_direction == eDirection_Right)
    {
        left = m_pos.x + 32.0f;
    }
    //左向きの場合
    else if (m_direction == eDirection_Left)
    {
        left = m_pos.x - 32.0f - sight_length;
    }
    else
    {
        return;
    }


    //赤い視界を描画
    Utility::DrawQuad(
        CVector2D(left, top) - m_scroll,
        CVector2D(sight_length, m_sight_height),
        CVector4D(1, 0, 0, 0.25f)
    );

}


float GhostY::GetSightLength()
{
    Field* field = dynamic_cast<Field*>(
        Base::FindObject(eType_Field)
        );

    if (field == nullptr)
        return m_sight_len;

    const float check_interval = 4.0f;

    float max_length = m_sight_len;

    for (float length = 0; length <= m_sight_len; length += check_interval)
    {
        CVector2D checkPos;

        if (m_direction == eDirection_Right)
        {
            checkPos = m_pos + CVector2D(32.0f + length, -54.0f);
        }
        else if (m_direction == eDirection_Left)
        {
            checkPos = m_pos + CVector2D(-32.0f - length, -54.0f);
        }
        else
        {
            return m_sight_len;
        }

        int tip = field->GetTip(checkPos);

        // 壁に当たったら視界を止める
        if (tip != 1)
        {
            max_length = length;
            break;
        }
    }

    return max_length;
}


void GhostY::Update()
{

    // 自分の所属ステージではない場合
    if (g_currentStage != m_stage)
    {
        // 元の座標に戻す
        m_pos = m_startPos;
        m_pos_old = m_startPos;

        // 元の向きに戻す
        m_direction = m_startDirection;
        m_flip = (m_direction == eDirection_Left);

        // 通常状態に戻す
        m_state = eState_Idle;

        // 移動速度をリセット
        m_vec.x = 0;
        m_vec.y = 0;

        return;
    }

    for (auto& b : Base::FindObjects(eType_UI)) {
        if (Inventory* inv = dynamic_cast<Inventory*>(b)) {
            if (inv->IsOpen()) return;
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

    case eState_Death:
        StateDeath();
        break;
    }


    //アニメーション更新
    m_img.UpdateAnimation();

}


void GhostY::Draw()
{

    // 自分の所属ステージではない場合は描画しない
    if (g_currentStage != m_stage)
        return;

    
     //通常状態の時だけ視界を描画
    if (m_state == eState_Idle)
    {
        DrawSight();
    }

    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);

    m_img.Draw();

  // DrawRect();

}


void GhostY::Collision(Base* b)
{

    if (g_currentStage != m_stage)
        return;

    switch (b->m_type) {
    case eType_Field:
        if (Field* f = dynamic_cast<Field*>(b)) {

            // 足元から体の中央あたりのマップ数字を取得
            int tip = f->GetTip(m_pos + CVector2D(0, -32));
            int t;
            // X軸（横壁）
            t = f->CollisionRect(CVector2D(m_pos.x, m_pos_old.y), m_rect);
            if (t != 0) {

                //元の位置に戻す
                m_pos.x = m_pos_old.x;

                //移動方向を反転
                if (m_direction == eDirection_Right)
                {
                    m_direction = eDirection_Left;
                }
                else if(m_direction == eDirection_Left) 
                {
                    m_direction = eDirection_Right;
                }
              
                // 画像の向き変更
                m_flip = (m_direction == eDirection_Left);

            }

            // Y軸（床・天井）
            t = f->CollisionRect(CVector2D(m_pos_old.x, m_pos.y), m_rect);
            if (t != 0) {
                m_pos.y = m_pos_old.y;
                m_vec.y = 0;

            }
           
        } 
        break;
    }

}




/*void GhostY::TakeDamage(float damage)
{

    if (m_state == eState_Death)
        return;

    //HP減少
    m_hp = max(m_hp - damage, 0);
    if (m_hp <= 0) {
        m_state = eState_Death;
    }

}*/



void GhostY::SetPlayerAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    m_anim = anim;

    // 攻撃・死亡アニメーションかどうか
    if (anim == eAnimAttackMae ||
        anim == eAnimAttackUshiro ||
        anim == eAnimAttackYoko ||
        anim == eAnimDeathMae ||
        anim == eAnimDeathMaeC ||
        anim == eAnimDeathUshiro ||
        anim == eAnimDeathUshiroC ||
        anim == eAnimDeathYoko ||
        anim == eAnimDeathYokoC)
    {
        // 一度だけ再生
        m_img.ChangeAnimation(anim, false);
    }
    else
    {
        // それ以外はループ再生
        m_img.ChangeAnimation(anim, true);
    }
}




static TexAnim _warkMae[] = {
    {0,10},
    {1,10},
    {2,10},
    {3,10},
};


static TexAnim _chaseMae[] = {
    {7,6},
    {8,6},
    {9,6},
    {10,6},
};

static TexAnim _warkUshiro[] = {
    {14,10},
    {15,10},
    {16,10},
    {17,10},
};

static TexAnim _chaseUshiro[] = {
    {21,6},
    {22,6},
    {23,6},
    {24,6},
};


static TexAnim _warkYoko[] = {
    {28,6},
    {29,6},
    {30,6},
    {31,6},
};


static TexAnim _chaseYoko[] = {
    {35,6},
    {36,6},
    {37,6},
    {38,6},
};


static TexAnim _attackMae[] = {
    {42,4},
    {43,4},
    {44,4},
    {45,4},
    {46,4},
    {47,4},
    {48,4},
};


static TexAnim _attackUshiro[] = {
    {49,4},
    {50,4},
    {51,4},
    {52,4},
    {53,4},
    {54,4},
    {55,4},
};


static TexAnim _attackYoko[] = {
    {56,4},
    {57,4},
    {58,4},
    {59,4},
    {60,4},
    {61,4},
    {62,4},
};


static TexAnim _deathMae[] = {
    {63,5},
    {64,5},
    {65,5},
    {66,5},
    {67,5},
    {68,5},
    {69,5},
};


static TexAnim _deathMaeC[] = {
    {70,5},
    {71,5},
    {72,5},
    {73,5},
    {74,5},
    {75,5},
    {76,5},
};


static TexAnim _deathUshiro[] = {
    {77,5},
    {78,5},
    {79,5},
    {80,5},
    {81,5},
    {82,5},
    {83,5},
};


static TexAnim _deathUshiroC[] = {
    {84,5},
    {85,5},
    {86,5},
    {87,5},
    {88,5},
    {89,5},
    {90,5},
};


static TexAnim _deathYoko[] = {
    {91,5},
    {92,5},
    {93,5},
    {94,5},
    {95,5},
    {96,5},
    {97,5},
};


static TexAnim _deathYokoC[] = {
    {98,5},
    {99,5},
    {100,5},
    {101,5},
    {102,5},
    {103,5},
    {104,5},
};


TexAnimData GhostY::_anim_data[] = {
    ANIMDATA(_warkMae),
    ANIMDATA(_chaseMae),
    ANIMDATA(_warkUshiro),
    ANIMDATA(_chaseUshiro),
    ANIMDATA(_warkYoko),
    ANIMDATA(_chaseYoko),
    ANIMDATA(_attackMae),
    ANIMDATA(_attackUshiro),
    ANIMDATA(_attackYoko),
    ANIMDATA(_deathMae),
    ANIMDATA(_deathMaeC),
    ANIMDATA(_deathUshiro),
    ANIMDATA(_deathUshiroC),
    ANIMDATA(_deathYoko),
    ANIMDATA(_deathYokoC),

};
