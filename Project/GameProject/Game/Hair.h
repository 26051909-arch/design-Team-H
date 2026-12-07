#pragma once
#include"Base/Base.h"


class Hair : public Base
{
private:

	CImage m_img_hair;		//髪の毛の画像

public:
	Hair(const CVector2D& pos);
	void Update();
	void Draw();

	// 生成されたステージ
	int m_stage;
};
