#include"Heal.h"


Heal::Heal(const CVector2D& pos) :Base(eType_Heal)
{

	m_img = COPY_RESOURCE("Heal", CImage);

	//座標設定
	m_pos = pos;


	//サイズ設定
	m_img.SetSize(128, 128);
	//中心位置設定
	m_img.SetCenter(64, 123);

}

void Heal::Update()
{

	// アニメーション更新
	m_img.UpdateAnimation();

	// アニメーションが終了したら消滅
	if (m_img.CheckAnimationEnd())
	{
		SetKill();
	}
}


void Heal::Draw()
{
	m_img.SetPos(m_pos);


	m_img.Draw();

}



static TexAnim _Heal[] =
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


TexAnimData Heal::_anim_data[] = {
	ANIMDATA(_Heal),
};

