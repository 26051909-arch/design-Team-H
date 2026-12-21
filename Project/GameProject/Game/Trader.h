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

	//CImage m_player_portrait; // ★ プレイヤーの立ち絵（ショップ用）
	//CImage m_trader_portrait; // ★ 商人の立ち絵（ショップ用）

	int  m_selected_item;   // ★追加：マウスで選択中のアイテム番号

	int m_spend_amount = 0; // 消費した瑪瑙の数（Y）
	int m_spend_timer = 0;  // フェードアウト用の残り時間（フレーム）

public:
	Trader(const CVector2D& pos);

	void Update();
	void Draw();
	void Collision(Base* b);

	void OpenShop();

	bool IsShopOpen()const {
		return m_is_shop_open;
	}

	bool m_yumiya_sold; // 弓矢を購入済みか

	static TexAnimData _anim_data[];
};