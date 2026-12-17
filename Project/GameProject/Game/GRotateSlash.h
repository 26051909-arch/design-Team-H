#pragma once
#include"Base/Base.h"


class GRotateSlash : public Base{

private:
	//アニメーションの種類
	enum {
		eAnimRightUp,		//右上
		eAnimRightDown,		//右下
		eAnimLeftUp,		//左上
		eAnimLeftDown,		//左下
	};


	int m_dir;
	//回転斬撃の消滅までのタイマー
	int m_timer = 0;

	CImage m_img;

public:

	GRotateSlash(const CVector2D& pos);
	void Update();
	void Draw();
	void Collision(Base* b);
	void SetGRotateSlashAnimation(int anim);


	// 現在のアニメーション
	int m_anim;

	static TexAnimData _anim_data[];

};
