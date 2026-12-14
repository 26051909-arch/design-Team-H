#include"Fire.h"
#include"Player.h"
#include"Field.h"


Fire::Fire(const CVector2D& pos, int direction) : Base(eType_Fire)
{
    m_img = COPY_RESOURCE("Fire", CImage);
    //座標設定
    m_pos_old = m_pos = pos;

    //サイズ設定
    m_img.SetSize(128, 128);
    //中心位置設定
    m_img.SetCenter(64, 123);
    m_rect = CRect(-35, -108, 35, 0);

    //向きの初期化
    m_direction = direction;

    //反転フラグの初期化
    m_flip = (m_direction == eDirection_Left);


    // 移動速度
    m_speed = 7.0f;

    // 生成時間
    m_time = 0;

    // アニメーションの初期化
    m_anim = -1;

    // 生成されたステージを保存
    m_stage = g_currentStage;


    //向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
    case eDirection_Ushiro:
        SetFireAnimation(eAnimUeshita);
        break;


    case eDirection_Left:
    case eDirection_Right:
        SetFireAnimation(eAnimYoko);
        break;
    }
}


void Fire::Update()
{

    // プレイヤーが別のステージに移動したら消滅
    if (g_currentStage != m_stage)
    {
        SetKill();
        return;
    }

    m_pos_old = m_pos;

    // プレイヤーを取得
    Player* player = dynamic_cast<Player*>(
        Base::FindObject(eType_Player)
        );

    if (player == nullptr)
        return;

    // プレイヤーとの距離
    float dx = player->m_pos.x - m_pos.x;
    float dy = player->m_pos.y - m_pos.y;

    float distance = sqrt(dx * dx + dy * dy);


    // 距離がほぼ0なら停止
    if (distance < 0.001f)
        return;

    // 移動方向を正規化
    m_vec.x = dx / distance;
    m_vec.y = dy / distance;

    // 移動
    m_pos.x += m_vec.x * m_speed;
    m_pos.y += m_vec.y * m_speed;


    // 向きを変更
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


    // 左右の反転
    m_flip = (m_direction == eDirection_Left);


    // アニメーション変更
    if (m_direction == eDirection_Left ||
        m_direction == eDirection_Right)
    {
        SetFireAnimation(eAnimYoko);
    }
    else
    {
        SetFireAnimation(eAnimUeshita);
    }

    // アニメーション更新
    m_img.UpdateAnimation();


    // 生成時間
    m_time += 1.0f / 60.0f;

    // 10秒経過したら消滅
    if (m_time >= 10.0f)
    {
        SetKill();
    }
}


void Fire::Draw()
{
    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);

    m_img.Draw();

}


void Fire::Collision(Base* b)
{
    switch (b->m_type) {
    case eType_Player:
        //Player型へキャスト、型変換できたら
        if (Player* p = dynamic_cast<Player*>(b)) {
            if (Base::CollisionRect(this, b)) {
                p->TakeDamage(10, Player::eDamageType_Fire, m_direction);
                SetKill();

            }
        }
        break;
    }


}



void Fire::SetFireAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    // アニメーション番号を保存
    m_anim = anim;

    // アニメーション変更
    m_img.ChangeAnimation(anim);
}



static TexAnim _Ueshita[] =
{
    {0,3},
    {1,3},
    {2,3},
    {3,3},

};


static TexAnim _Yoko[] =
{
    {6,3},
    {7,3},
    {8,3},
    {9,3},

};


TexAnimData Fire::_anim_data[] = {
    ANIMDATA(_Ueshita),
    ANIMDATA(_Yoko),
};