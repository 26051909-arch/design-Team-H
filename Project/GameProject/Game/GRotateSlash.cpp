
#include"GRotateSlash.h"
#include"Player.h"

GRotateSlash::GRotateSlash(const CVector2D& pos, int direction)
    : Base(eType_GRotateSlash)
{
    m_img = COPY_RESOURCE("GRotateSlash", CImage);

    m_img.SetSize(96, 96);
    m_img.SetCenter(48, 48);

    m_rect = CRect(-48, -48, 48, 48);

    m_pos_old = m_pos = pos;

    m_dir = direction;
    m_direction = direction;

    //斬撃のスピード
    m_speed = 6.0f;

    //斬撃消滅までのタイマー
    m_timer = 120;

    m_attack = true;

    m_flipH = false;
    m_flipV = false;

    // 方向ごとの移動とアニメーション設定
    switch (m_dir)
    {
    case eDirRightUp:
        m_move_dir = CVector2D(0.7071f, -0.7071f);
        m_anim = eAnimRightUp;
        break;

    case eDirRightDown:
        m_move_dir = CVector2D(0.7071f, 0.7071f);
        m_anim = eAnimLeftDown;
        m_flipH = true;
        m_flipV = true;
        break;

    case eDirLeftUp:
        m_move_dir = CVector2D(-0.7071f, -0.7071f);
        m_anim = eAnimLeftDown;
        m_flipV = true;
        break;

    case eDirLeftDown:
        m_move_dir = CVector2D(-0.7071f, 0.7071f);
        m_anim = eAnimLeftDown;
        break;
    }

    SetGRotateSlashAnimation(m_anim);
}



void GRotateSlash::Update()
{
    m_pos_old = m_pos;

    // 斬撃を移動させる
    m_pos += m_move_dir * m_speed;

    // アニメーション更新
    m_img.UpdateAnimation();

    // タイマー更新
    m_timer--;

    if (m_timer <= 0)
    {
        m_attack = false;
        SetKill();
    }
}



void GRotateSlash::Draw()
{
    m_img.SetPos(m_pos);

    m_img.SetFlipH(m_flipH);
    m_img.SetFlipV(m_flipV);

    m_img.Draw();
}



void GRotateSlash::Collision(Base* b)
{
    if (!m_attack)
        return;

    if (b->m_type == eType_Player)
    {
        Player* player = dynamic_cast<Player*>(b);

        if (player && Base::CollisionRect(this, b))
        {
            player->TakeDamage(6, Player::eDamageType_GRotateSlash, m_direction);

            m_attack = false;
            SetKill();
        }
    }
}

void GRotateSlash::SetGRotateSlashAnimation(int anim)
{
    m_img.ChangeAnimation(anim, true);
}


// アニメーション
static TexAnim _RotateRightUp[] = {
    {0,4},
    {1,4},
    {2,4},
    {3,4},
    {4,4},
    {5,4},
    {6,4},
    {7,4},
    {8,4},
    {9,4},

};

static TexAnim _RotateLeftDown[] = {
    {20,4},
    {21,4},
    {22,4},
    {23,4},
    {24,4},
    {25,4},
    {26,4},
    {27,4},
    {28,4},
    {29,4},
};

TexAnimData GRotateSlash::_anim_data[] = {
    ANIMDATA(_RotateRightUp),
    ANIMDATA(_RotateLeftDown),
};
