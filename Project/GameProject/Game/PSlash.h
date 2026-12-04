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
	//攻撃有効フラグ
	bool m_attack;


	CImage m_img;

public:

	// 斬撃の向き
	enum
	{
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};


	PSlash(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);

	void SetSlashAnimation(int anim);

	// 現在のアニメーション
	int m_anim;


	static TexAnimData _anim_data[];

};
