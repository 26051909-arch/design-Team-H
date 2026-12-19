#include "PGuard.h"


PGuard::PGuard(const CVector2D& pos, int direction)
    : Base(eType_PGuard)
{
    m_img = COPY_RESOURCE("PGuard", CImage);

    m_pos_old = m_pos = pos;

    m_img.SetSize(96, 96);
    m_img.SetCenter(48, 94);

    m_direction = direction;
    m_anim = -1;

    m_flipH = false;
    m_flipV = false;

    m_visible = false;

    // 向きによってアニメーションと反転を設定
    switch (m_direction)
    {
    case eDirection_Mae:
        m_anim = eAnimMae;
        break;

    case eDirection_Ushiro:
        m_anim = eAnimMae;
        m_flipV = true;
        break;

    case eDirection_Right:
        m_anim = eAnimMigi;
        break;

    case eDirection_Left:
        m_anim = eAnimMigi;
        m_flipH = true;
        break;
    }

    int anim = m_anim;
    m_anim = -1;
    SetPGuardAnimation(anim);
}


// アニメーション変更
void PGuard::SetPGuardAnimation(int anim)
{
    if (m_anim == anim)
        return;

    m_anim = anim;
    m_img.ChangeAnimation(anim, true);
}


// 更新
void PGuard::Update()
{

    if (!m_visible)
        return;

    m_img.UpdateAnimation();
}


// 描画
void PGuard::Draw()
{
    if (!m_visible)
        return;

    m_img.SetPos(m_pos);

    m_img.SetFlipH(m_flipH);
    m_img.SetFlipV(m_flipV);

    m_img.Draw();
}

void PGuard::SetGuardPosition(const CVector2D& pos, int direction)
{
    // プレイヤーの現在位置に合わせる
    m_pos = pos;

    // 現在の向きに合わせる
    m_direction = direction;

    // 反転フラグを初期化
    m_flipH = false;
    m_flipV = false;

    // 向きに応じたアニメーションを設定
    int anim = -1;

    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimMae;
        m_flipV = true;
        break;

    case eDirection_Right:
        anim = eAnimMigi;
        break;

    case eDirection_Left:
        anim = eAnimMigi;
        m_flipH = true;
        break;
    }

    if (anim != -1)
    {
        m_anim = -1;
        SetPGuardAnimation(anim);
    }
}


static TexAnim _guardMae[] =
{
    
    {0,3},
    {1,3},
    {2,3},
    {3,3},
    {4,3},
    {5,3},
    {6,3},
    {7,3},
    {8,3},
    {9,3},
   /* {10,3},
    {11,3},
    {12,3},*/
};

static TexAnim _guardMigi[] =
{

    {0,3},
    {1,3},
    {2,3},
    {3,3},
    {4,3},
    {5,3},
    {6,3},
    {7,3},
    {8,3},
    {9,3},

};


TexAnimData PGuard::_anim_data[] =
{
    ANIMDATA(_guardMae),
    ANIMDATA(_guardMigi),
};