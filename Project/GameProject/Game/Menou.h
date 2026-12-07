#pragma once
#include"Base/Base.h"


class Menou : public Base
{
private:
	CImage m_img;		//瑪瑙の画像

public:
	Menou(const CVector2D& pos);
	void Update();
	void Draw();

	// 生成されたステージ
	int m_stage;
};
