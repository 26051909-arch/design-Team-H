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

	// 移動速度
	float m_speed;

	CImage m_img;
	CImage m_img2;


public:

	// 矢の向き
	enum
	{
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};

	int m_life_count;  // 矢の生存フレーム数


	Arow(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);
};
