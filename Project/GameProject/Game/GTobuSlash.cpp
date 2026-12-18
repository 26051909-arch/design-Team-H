#include"GTobuSlash.h"
#include"Player.h"


GTobuSlash::GTobuSlash(const CVector2D& pos, int direction) : Base(eType_GTobuSlash)
{

    m_img = COPY_RESOURCE("GTobuSlash", CImage);

    m_img.SetSize(96, 96);
    m_img.SetCenter(48, 48);

    m_rect = CRect(-48, -48, 48, 48);

    // 座標設定
    m_pos_old = m_pos = pos;

    m_direction = direction;
    m_flip = false;
    m_attack = true;

    // 移動速度
    m_speed = 5.0f;

    // 生存時間（60フレームで約1秒）
    m_life_count = 180;

    // アニメーション
    m_anim = 0;
    SetGTobuSlashAnimation(m_anim);

    // 移動方向
    switch (m_direction)
    {
    case eDirection_Mae:
        m_move_dir = CVector2D(0, 1);
        break;

    case eDirection_Ushiro:
        m_move_dir = CVector2D(0, -1);
        break;

    case eDirection_Left:
        m_move_dir = CVector2D(-1, 0);
        m_flip = true;
        break;

    case eDirection_Right:
        m_move_dir = CVector2D(1, 0);
        break;
    }

}


void GTobuSlash::Update()
{
    m_pos_old = m_pos;

    // 移動
    m_pos += m_move_dir * m_speed;

    // アニメーション更新
    m_img.UpdateAnimation();

    // 生存時間を減らす
    m_life_count--;

    // 生存時間がなくなったら消滅
    if (m_life_count <= 0)
    {
        SetKill();
    }
}


void GTobuSlash::Draw()
{

    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);
    m_img.Draw();

}


void GTobuSlash::Collision(Base* b)
{
    if (!m_attack)
        return;

    switch (b->m_type)
    {
    case eType_Player:
        if (Player* player = dynamic_cast<Player*>(b))
        {
            // 実際に重なっているか確認
            if (Base::CollisionRect(this, b))
            {
                // プレイヤーにダメージ
                player->TakeDamage(
                    6,
                    Player::eDamageType_GTobuSlash,
                    m_direction
                );

                // 一度攻撃したら無効化
                m_attack = false;

                // 斬撃を消す
                SetKill();
            }
        }
        break;
    }
}


void  GTobuSlash::SetGTobuSlashAnimation(int anim)
{
    m_img.ChangeAnimation(anim, true);


}


static TexAnim _TobuSlash[] = {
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

TexAnimData GTobuSlash::_anim_data[] = {
    ANIMDATA(_TobuSlash),
};