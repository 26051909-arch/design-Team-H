#include"Game/DorobouY.h"


DorobouY::DorobouY(const CVector2D& pos, int direction) : Base(eType_DorobouY)
{
    m_img = COPY_RESOURCE("Ghost", CImage);
    //座標設定
    m_pos_old = m_pos = pos;
}


void DorobouY::StateIdle()
{

}


void DorobouY::StateChase()
{

}


void DorobouY::StateAttack()
{

}


void DorobouY::StateDeath()
{

}



// 更新処理
void DorobouY::Update()
{
    // ここにDorobouYの移動やアニメーション処理
}



// 描画処理
void DorobouY::Draw()
{
    // 描画処理（画像を出す処理など）
}



// 当たり判定処理
void DorobouY::Collision(Base* b)
{
    // プレイヤーや壁との当たり判定処理
}



void DorobouY::SetPlayerAnimation(int anim)
{

}


void DorobouY::TakeDamage(float damage)
{

}