#include"GNormalSlash.h"
#include"Player.h"


GNormalSlash::GNormalSlash(const CVector2D& pos, int direction) : Base(eType_GNormalSlash)
{
	m_img = COPY_RESOURCE("GNormalSlash", CImage);

    // 座標設定
    m_pos = pos;

    // サイズ設定
    m_img.SetSize(96, 96);

    // 中心位置設定
    m_img.SetCenter(48, 48);

    // 当たり判定用矩形
    m_rect = CRect(-48, -48, 48, 48);

    // 向きの初期化
    m_direction = direction;

    // 攻撃有効フラグ
    m_attack = true;

    // 左右反転
    m_flip = (m_direction == eDirection_Left);

    // アニメーション初期化
    m_anim = -1;


    // 向きに応じて斬撃の位置を調整
    switch (m_direction)
    {
    case eDirection_Mae:
        m_pos.y += 5;
        break;

    case eDirection_Ushiro:
        m_pos.y -= 90;
        break;

    case eDirection_Left:
        m_pos.x -= 50;
        m_pos.y -= 40;
        break;

    case eDirection_Right:
        m_pos.x += 40;
        m_pos.y -= 40;
        break;
    }

    m_pos_old = m_pos;


    // 向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetGNormalSlashAnimation(eAnimUshiro);
        break;

    case eDirection_Ushiro:
        SetGNormalSlashAnimation(eAnimMae);
        break;

    case eDirection_Left:
    case eDirection_Right:
        SetGNormalSlashAnimation(eAnimYoko);
        break;
    }
}



void GNormalSlash::Update()
{
    m_pos_old = m_pos;

    // アニメーション更新
    m_img.UpdateAnimation();

    // アニメーションが終了したら消滅
    if (m_img.CheckAnimationEnd())
    {
        SetKill();
    }

}


void GNormalSlash::Draw()
{
    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);

    m_img.Draw();


}


void GNormalSlash::Collision(Base* b)
{

    if (!m_attack)
        return;

    switch (b->m_type)
    {
    case eType_Player:

        if (Player* player = dynamic_cast<Player*>(b))
        {
            if (Base::CollisionRect(this, b))
            {
                // プレイヤーにダメージ
                player->TakeDamage(6, Player::eDamageType_GNormalSlash, m_direction);

                // 一度攻撃したら無効化
                m_attack = false;
            }
        }
        break;
    }

}


void GNormalSlash::SetGNormalSlashAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    // アニメーション番号を保存
    m_anim = anim;

    // 一度だけ再生
    m_img.ChangeAnimation(anim, false);


}


static TexAnim _Mae[] =
{
    {0,2},
    {1,2},
    {2,2},
    {3,2},
    {4,2},
    {5,2},
    {6,2},
    {7,2},
    {8,2},
    {9,2},
};

static TexAnim _Ushiro[] =
{
    {12,2},
    {13,2},
    {14,2},
    {15,2},
    {16,2},
    {17,2},
    {18,2},
    {19,2},
    {20,2},
    {21,2},
   
};

static TexAnim _Yoko[] =
{
   // {24,2},
    {25,2},
    {26,2},
    {27,2},
    {28,2},
    {29,2},
    {30,2},
    {31,2},
    {32,2},
    {33,2},
};


TexAnimData GNormalSlash::_anim_data[] =
{
    ANIMDATA(_Mae),
    ANIMDATA(_Ushiro),
    ANIMDATA(_Yoko),
};



