#include"Menou.h"
#include"Field.h"


Menou::Menou(const CVector2D& pos) : Base(eType_Menou)
{
	m_img = COPY_RESOURCE("Menou", CImage);

	m_img.SetSize(52, 52);
	m_img.SetCenter(26, 26);



	m_rect = CRect(-13, -13, 13, 13);


	m_pos_old = m_pos = pos;

	// 生成されたステージを記録
	m_stage = g_currentStage;
}



void Menou::Update()
{


}


void Menou::Draw()
{

	if (g_currentStage != m_stage)
		return;

	m_img.SetPos(m_pos);
	m_img.Draw();


	//DrawRect();


}