#pragma once
#include"Base/Base.h"

class Splash:public Base
{
private:
	//アニメーションの種類
	enum {
		eAnimUshiro,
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

	//水しぶきの向き
	enum {
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};

	Splash(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);
	void SetSplashAnimation(int anim);


	// 現在のアニメーション
	int m_anim;

	CVector2D m_move_dir;

	static TexAnimData _anim_data[];

};
