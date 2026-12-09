#pragma once
#include"Base/Base.h"


class Heal : public Base {
private:
	CImage m_img;

public:
	Heal(const CVector2D& pos);
	void Update();
	void Draw();


	static TexAnimData _anim_data[];

};
