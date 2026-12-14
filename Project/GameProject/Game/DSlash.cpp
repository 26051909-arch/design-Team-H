#include"DSlash.h"
#include"Player.h"


DSlash::DSlash(const CVector2D& pos, int direction) : Base(eType_DSlash)
{
    m_img = COPY_RESOURCE("DSlash", CImage);


    // 座標設定 
    m_pos_old = m_pos = pos;

    // サイズ設定
    m_img.SetSize(128, 128);

    // 中心位置設定
    m_img.SetCenter(64, 64);

    //当たり判定用短形
    m_rect = CRect(-67, -67, 67, 67);

    // 向きの初期化
    m_direction = direction;


    //攻撃有効フラグ
    m_attack = true;

    // 左右反転
    m_flip = (m_direction == eDirection_Left);


    // アニメーション初期化
    m_anim = -1;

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

    // 向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetSlashAnimation(eAnimMae);
        break;

    case eDirection_Ushiro:
        SetSlashAnimation(eAnimMae);
        break;

    case eDirection_Left:
    case eDirection_Right:
        SetSlashAnimation(eAnimYoko);
        break;
    }


}



void DSlash::Update()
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


void DSlash::Draw()
{
    m_img.SetPos(m_pos);

    //左向きなら左右反転
    m_img.SetFlipH(m_flip);


    // 後ろ向きなら上下反転
    m_img.SetFlipV(m_direction == eDirection_Mae);


    m_img.Draw();
   // DrawRect();


}



void DSlash::Collision(Base* b)
{

    if (!m_attack) return;
    switch (b->m_type)
    {
        //プレイヤーとの判定
    case eType_Player:
        //Player型へキャスト、型変換できたら
        if (Player* p = dynamic_cast<Player*>(b)) {
            if (Base::CollisionRect(this, b)) {
                p->TakeDamage(4, Player::eDamageType_DSlash, m_direction);
                m_attack = false;

            }
        }
        break;
    }
}



void DSlash::SetSlashAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    // アニメーション番号を保存
    m_anim = anim;

    // 一度だけ再生する
    m_img.ChangeAnimation(anim, false);
}


static TexAnim _Mae[] = {
    //{0,2},
    //{1,2},
    {2,2},
    {3,2},
    {4,2},
    {5,2},
    {6,2},
    {7,2},
    {8,2},
    {9,2},
};


static TexAnim _Yoko[] = {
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

TexAnimData DSlash::_anim_data[] = {
     ANIMDATA(_Mae),
    ANIMDATA(_Yoko),
};