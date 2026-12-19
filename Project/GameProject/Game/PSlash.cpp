#include"PSlash.h"
#include"DorobouY.h"
#include"DorobouT.h"
#include"Geninn.h"
#include"Born.h"

PSlash::PSlash(const CVector2D& pos, int direction) : Base(eType_PSlash)
{
    m_img = COPY_RESOURCE("PSlash", CImage);

    // 座標設定 
     m_pos = pos;

    // サイズ設定
    m_img.SetSize(96, 96);

    // 中心位置設定
    m_img.SetCenter(48, 48);

    //当たり判定用短形
    m_rect = CRect(-48, -48, 48, 48);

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

    m_pos_old = m_pos;

    // 左右反転
    m_flip = (m_direction == eDirection_Left);

    // アニメーション初期化
    m_anim = -1;

    // 向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        SetSlashAnimation(eAnimUshiro);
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



void PSlash::Update()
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


void PSlash::Draw()
{
    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);

    m_img.Draw();
   // DrawRect();


}


void PSlash::Collision(Base* b)
{

    if (!m_attack) return;
    switch (b->m_type) {
        //敵との判定
    case eType_DorobouY:
        //Enemy型へキャスト、型変換できたら
        if (DorobouY* dy = dynamic_cast<DorobouY*>(b)) {
            if (Base::CollisionRect(this, b)) {
                dy->TakeDamage(7 ,DorobouY::eDamageType_PSlash);
                m_attack = false;

            }
        }
        break;


    case eType_DorobouT:
        //Enemy型へキャスト、型変換できたら
        if (DorobouT* dt = dynamic_cast<DorobouT*>(b)) {
            if (Base::CollisionRect(this, b)) {
                dt->TakeDamage(7, DorobouT::eDamageType_PSlash);
                m_attack = false;

            }
        }
        break;

    case eType_Geninn:
        if (Geninn* g = dynamic_cast<Geninn*>(b)) {
            if (Base::CollisionRect(this, b)) {
                g->TakeDamage(7, Geninn::eDamageType_PSlash, m_direction);
                m_attack = false;

            }
        }
        break;


    case eType_Born:
        if (Born* bo = dynamic_cast<Born*>(b)) {
            if (Base::CollisionRect(this, b)) {
                bo->Cut();
                m_attack = false;
            }
        }
        break;
    }

}



void PSlash::SetSlashAnimation(int anim)
{
    // 現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    // アニメーション番号を保存
    m_anim = anim;

    // 一度だけ再生する
    m_img.ChangeAnimation(anim, false);
}


static TexAnim _Mae[] =
{
   // {0,2},
   // {1,2},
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
    {24,2},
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


TexAnimData PSlash::_anim_data[] = {
     ANIMDATA(_Mae),
    ANIMDATA(_Ushiro),
    ANIMDATA(_Yoko),
};