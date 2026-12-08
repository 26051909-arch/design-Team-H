#pragma once
#include"Base/Base.h"

class Trader : public Base {
private:
	//アニメーションの種類
	enum {
		eAnimIdleMae,
		eAnimIdleUshiro,
		eAnimIdleYoko,
	};

	CImage m_img;
	CImage m_item_img[10];
	bool m_is_near;	//プレイヤーが近くにいるかどうかのフラグ
	bool m_is_shop_open;	//売買画面が開いているかどうかのフラグ
	int  m_selected_item;   // ★追加：マウスで選択中のアイテム番号


public:
	Trader(const CVector2D& pos);

	void Update();
	void Draw();
	void Collision(Base* b);

	bool IsShopOpen()const {
		return m_is_shop_open;
	}

	bool m_yumiya_sold; // 弓矢を購入済みか

	static TexAnimData _anim_data[];
};