#include"Born.h"
#include"Field.h"



Born::Born(const CVector2D& pos) : Base(eType_Born)
{

	m_img_hairborn = COPY_RESOURCE("HairBorn", CImage);
	m_img_born = COPY_RESOURCE("Born", CImage);


	//サイズ設定
	m_img_hairborn.SetSize(128, 128);
	m_img_born.SetSize(128, 128);
	//中心位置設定
	m_img_hairborn.SetCenter(64, 64);
	m_img_born.SetCenter(64, 64);
	m_rect = CRect(-32, -32, 32, 32);

	m_pos_old = m_pos = pos;

	// 生成されたステージを記録
	m_stage = g_currentStage;

	m_cut = false;

}


void Born::Cut()
{

	m_cut = true;
}



void Born::Update()
{
	

}


void Born::Draw()
{
	// 自分の所属ステージではない場合は描画しない
	if (g_currentStage != m_stage)
		return;


	if (!m_cut) {
		m_img_hairborn.SetPos(m_pos);
		m_img_hairborn.Draw();
	}
	else {

		m_img_born.SetPos(m_pos);
		m_img_born.Draw();
	}


	//DrawRect();

}