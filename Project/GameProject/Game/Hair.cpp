#include"Hair.h"
#include"Field.h"


Hair::Hair(const CVector2D& pos) : Base(eType_Hair)
{

	m_img_hair = COPY_RESOURCE("Hair", CImage);

	//サイズ設定
	//m_img_hair.SetSize(128, 128);
	//中心位置設定
	//m_img_hair.SetCenter(64, 64);

	m_img_hair.SetSize(104, 104);
	m_img_hair.SetCenter(52, 52);



	m_rect = CRect(-26, -26, 26, 26);


	m_pos_old = m_pos = pos;

	// 生成されたステージを記録
	m_stage = g_currentStage;
}


void Hair::Update()
{


}


void Hair::Draw()
{

	if (g_currentStage != m_stage)
		return;

	m_img_hair.SetPos(m_pos);
	m_img_hair.Draw();


	DrawRect();
}
