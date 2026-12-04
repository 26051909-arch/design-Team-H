#pragma once
#include"Base/Base.h"


class PSlash : public Base
{
private:
	//アニメーションの種類
	enum {
		eAnimMae,
		eAnimUshiro,
		eAnimYoko,
	};



	//向き
	int m_direction;
	//反転フラグ
	bool m_flip;

	CImage m_img;

public:
	PSlash(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);

	static TexAnimData _anim_data[];

};
