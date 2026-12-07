#pragma once
#include"Base/Base.h"


class Born : public Base
{
private:
	CImage m_img_hairborn;		//髪のある骸骨
	CImage m_img_born;			//ただの骸骨


public:
	Born(const CVector2D& pos);
	void Cut();
	void Update();
	void Draw();
	

	// 生成されたステージ
	int m_stage;

	//カットフラグ
	bool m_cut;
};
