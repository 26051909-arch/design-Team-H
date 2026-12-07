#pragma once
#include"Base/Base.h"


class Blood : public Base
{
private:
	//アニメーションの種類
	enum {
		eAnimYoko,
	};

	//向き
	int m_direction;
	//反転フラグ
	bool m_flip;

	CImage m_img;

public:

	// 血の向き
	enum
	{
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};

	Blood(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void SetSlashAnimation(int anim);


	// 現在のアニメーション
	int m_anim;


	static TexAnimData _anim_data[];
};