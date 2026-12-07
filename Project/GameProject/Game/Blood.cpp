#include"Blood.h"


Blood::Blood(const CVector2D& pos, int direction) : Base(eType_Blood)
{
    m_img = COPY_RESOURCE("Blood", CImage);

    //座標設定
    m_pos_old = m_pos = pos;
    //サイズ設定
    m_img.SetSize(128, 48);
    //中心位置設定
    m_img.SetCenter(64, 45);


    //向きの初期化
    m_direction = direction;

    // 左右反転
    m_flip = (m_direction == eDirection_Left);

    // アニメーション初期化
    m_anim = -1;


    switch (m_direction)
    {
    case eDirection_Mae:
        m_pos.x -= 10;
        m_pos.y += 5;
        break;

    case eDirection_Ushiro:
        m_pos.y -= 25;
        break;

    case eDirection_Left:
        m_pos.x += 50;
        m_pos.y -= 40;
        break;

    case eDirection_Right:
        m_pos.x -= 40;
        m_pos.y -= 40;
        break;
    }

    // 向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetSlashAnimation(eAnimYoko);
        break;

    case eDirection_Ushiro:
        SetSlashAnimation(eAnimYoko);
        break;

    case eDirection_Left:
    case eDirection_Right:
        SetSlashAnimation(eAnimYoko);
        break;
    }
}

void Blood::Update()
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


void Blood::Draw()
{
    m_img.SetPos(m_pos);

    //左向きなら左右反転
    m_img.SetFlipH(m_flip);

    m_img.Draw();

}



void Blood::SetSlashAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    // アニメーション番号を保存
    m_anim = anim;

    // 一度だけ再生する
    m_img.ChangeAnimation(anim, false);
}


static TexAnim _Yoko[] =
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


TexAnimData Blood::_anim_data[] = {
    ANIMDATA(_Yoko),
};