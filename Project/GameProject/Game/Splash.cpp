#include"Splash.h"
#include"GhostY.h"
#include"GhostT.h"


Splash::Splash(const CVector2D& pos, int direction) :Base(eType_Splash)
{
	m_img = COPY_RESOURCE("Splash", CImage);
    //座標設定
    m_pos_old = m_pos = pos;

    // サイズ設定
    m_img.SetSize(128, 128);

    // 中心位置設定
    m_img.SetCenter(64, 64);

    //当たり判定用短形
    m_rect = CRect(-64, -64, 64, 64);

    // 向きの初期化
    m_direction = direction;


    // 移動速度
    m_speed = 7.0f;

    // 左右反転
    m_flip = (m_direction == eDirection_Left);

    // アニメーション初期化
    m_anim = -1;

    // 向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetSplashAnimation(eAnimUshiro);
        break;

    case eDirection_Ushiro:
        SetSplashAnimation(eAnimUshiro);
        break;

    case eDirection_Left:
    case eDirection_Right:
        SetSplashAnimation(eAnimYoko);
        break;
    }


    // 移動方向を初期化
    switch (m_direction)
    {
    case eDirection_Mae:
        // 前向き：下に進む
        m_move_dir = CVector2D(0, 1);
        break;

    case eDirection_Ushiro:
        // 後ろ向き：上に進む
        m_move_dir = CVector2D(0, -1);
        break;

    case eDirection_Left:
        // 左向き：左に進む
        m_move_dir = CVector2D(-1, 0);
        break;

    case eDirection_Right:
        // 右向き：右に進む
        m_move_dir = CVector2D(1, 0);
        break;
    }


    //生成位置の設定
    switch (m_direction)
    {
    case eDirection_Mae:
        m_pos.y -= 25;
        break;

    case eDirection_Ushiro:
        //m_pos.y -= 90;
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
}


void Splash::Update()
{
    m_pos_old = m_pos;

    // 移動
    m_pos += m_move_dir * m_speed;

    // アニメーション更新
    m_img.UpdateAnimation();

    // アニメーションが終了したら消滅
    if (m_img.CheckAnimationEnd())
    {
        SetKill();
    }
}


void Splash::Draw()
{

    m_img.SetPos(m_pos);

    //左向きなら左右反転
    m_img.SetFlipH(m_flip);


    // 後ろ向きなら上下反転
    m_img.SetFlipV(m_direction == eDirection_Ushiro);


    m_img.Draw();
    // DrawRect();


}


void Splash::Collision(Base* b)
{
    switch (b->m_type) {
    case eType_GhostY:
        //GhostY型へキャスト、型変換できたら
        if (GhostY* gy = dynamic_cast<GhostY*>(b)) {
            if (Base::CollisionRect(this, b)) {
                gy->TakeDamage(10);

                //当たったら削除
                SetKill();

            }
        }
        break;



    case eType_GhostT:
        //GhsotT型へキャスト、型変換できたら
        if (GhostT* gt = dynamic_cast<GhostT*>(b)) {
            if (Base::CollisionRect(this, b)) {
                gt->TakeDamage(10);

                //当たったら削除
                SetKill();

            }
        }
        break;
    }

}


void Splash::SetSplashAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    // アニメーション番号を保存
    m_anim = anim;

    // 一度だけ再生する
    m_img.ChangeAnimation(anim, false);
}




static TexAnim _Ushiro[] =
{
    {0,5},
    {1,5},
    {2,5},
    {3,5},
    {4,5},
    {5,5},
    {6,5},
    {7,5},

};


static TexAnim _Yoko[] =
{
    
    {8,2},
    {9,2},
    {10,2},
    {11,2},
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
    {22,2},

};



TexAnimData Splash::_anim_data[] = {
    ANIMDATA(_Ushiro),
    ANIMDATA(_Yoko),
};