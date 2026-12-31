#pragma once
#include"Base/Base.h"
#include <vector>
#include <string>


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
	int m_phase;       // フェードの段階
	

	// エンディング背景画像
	CImage m_img[4];

	// エンディング文章
	std::vector<std::string> m_textList;

	// 現在の文章番号
	int m_textIndex;

	// 現在表示している文字数
	int m_dispLen;

	// 文字送りタイマー
	int m_textTimer;

	// 最後の文章まで終了したか
	bool m_textFinished;

	// 改行位置で待機しているか
	bool m_waitNextLine;


	// エンディング開始時の髪の束数
	int m_hairCount;

public:

	Ending(int endingType);
	void Update();
	void Draw();

	
};
