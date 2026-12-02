#pragma once
#include"Base/Base.h"

class Fire : public Base
{
private:
	//アニメーションの種類
	enum {
		eAnimUeshita,
		eAnimYoko,
	};


	//向き
	int m_direction;
	//反転フラグ
	bool m_flip;
	CImage m_img;

	// 移動速度
	float m_speed;

	// 移動ベクトル
	CVector2D m_vec;

public:

	//炎の向き
	enum {
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};

	Fire(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);
	void SetFireAnimation(int anim);

	//生成されてからの時間
	float m_time;

	// 現在のアニメーション
	int m_anim;

	// 火の玉が生成されたステージ
	int m_stage;

	static TexAnimData _anim_data[];

};
