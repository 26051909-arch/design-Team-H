#include"Arow.h"
#include"Player.h"
#include"Field.h"
#include"DorobouY.h"
#include"DorobouT.h"
#include"Geninn.h"


Arow::Arow(const CVector2D& pos, int direction) : Base(eType_Arow)
{

	m_img = COPY_RESOURCE("Arow", CImage);
    m_img2 = COPY_RESOURCE("Arow2", CImage);


	//座標設定
	m_pos_old = m_pos = pos;

    //サイズ設定
    m_img.SetSize(64, 64);
    m_img2.SetSize(64, 64);

    //中心位置設定
    m_img.SetCenter(32, 32);
    m_img2.SetCenter(32, 32);

    m_rect = CRect(-32, -32, 32, 32);

    //向きの初期化
    m_direction = direction;

    // 左右反転
    m_img.SetFlipH(m_direction == eDirection_Right);

    // 上下反転
    m_img2.SetFlipV(m_direction == eDirection_Mae);

    // 移動速度
    m_speed = 6.8f;

    // 生存時間カウント
    m_life_count = 0;

}


void Arow::Update()
{

    // 生存時間をカウント
    m_life_count++;

    // 90フレーム経過したら消滅
    if (m_life_count >= 90)
    {
        SetKill();
        return;
    }


    if (m_pos.x < -70 || m_pos.x > SCREEN_WIDTH + 70 ||
        m_pos.y < -70 || m_pos.y > SCREEN_HEIGHT + 70) {
        SetKill();
        return;
    }

    m_pos_old = m_pos;

    // 向きに合わせて移動
    switch (m_direction)
    {
    case eDirection_Mae:
        m_pos.y += m_speed;
        break;

    case eDirection_Ushiro:
        m_pos.y -= m_speed;
        break;

    case eDirection_Left:
        m_pos.x -= m_speed;
        break;

    case eDirection_Right:
        m_pos.x += m_speed;
        break;
    }


}


void Arow::Draw()
{
    if (m_direction == eDirection_Left ||
        m_direction == eDirection_Right)
    {
        // 左右向きの矢
        m_img.SetPos(m_pos);
        m_img.Draw();
    }
    else
    {
        // 上下向きの矢
        m_img2.SetPos(m_pos);
        m_img2.Draw();
    }
}


void Arow::Collision(Base* b)
{
    switch (b->m_type)
    {

    case eType_DorobouY:
        //Enemy型へキャスト、型変換できたら
        if (DorobouY* dy = dynamic_cast<DorobouY*>(b)) {
            if (Base::CollisionRect(this, b)) {
                dy->TakeDamage(20, DorobouY::eDamageType_Arow);
                m_attack = false;
                SetKill();
            }
        }
        break;


    case eType_DorobouT:
        //Enemy型へキャスト、型変換できたら
        if (DorobouT* dt = dynamic_cast<DorobouT*>(b)) {
            if (Base::CollisionRect(this, b)) {
                dt->TakeDamage(20, DorobouT::eDamageType_Arow);
                m_attack = false;

                SetKill();

            }
        }
        break;

    case eType_Geninn:
        if (Geninn* g = dynamic_cast<Geninn*>(b)) {
            if (Base::CollisionRect(this, b)) {
                g->TakeDamage(13, Geninn::eDamageType_Arow, m_direction);
                m_attack = false;

                SetKill();

            }
        }
        break;
    }

}