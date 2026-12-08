#pragma once
#include"Base/Base.h"


class Arow : public Base
{
private:

	//向き
	int m_direction;
	//反転フラグ
	bool m_flip;
	//攻撃有効フラグ
	bool m_attack;


	CImage m_img;

public:

	// 矢の向き
	enum
	{
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};


	Arow(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);
};
