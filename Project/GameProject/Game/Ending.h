#pragma once
#include"Base/Base.h"


class Ending : public Base
{
private:

	//エンディングの種類
	enum
	{
		eEnding_1,	//髪０束・ボス戦無し
		eEnding_2,	//髪１～２２束・ボス戦敗北
		eEnding_3,	//髪１～２２束・ボス戦勝利
		eEnding_4,	//髪２３束・ボス戦勝利
	};


	//現在のエンディング
	int m_endingType;

	//フェードアウトの透明度
	float m_fadeAlpha;

	//フェードアウトが終わったか
	bool m_fadeEnd;

	// フェードアウト速度
	float m_fadeSpeed;

	int m_phase;       // フェードの段階
	

	// エンディング背景画像
	CImage m_img[4];

public:

	Ending(int endingType);
	void Update();
	void Draw();
};
