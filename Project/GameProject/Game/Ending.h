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

	// リザルト画面の背景画像
	CImage m_resultImg;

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

	// リザルト画面のカウント用
	int m_displayHairCount;   // 表示中の髪の束数
	int m_displayTime;        // 表示中のクリア時間
	int m_resultTimer;        // カウント用タイマー

	// リザルト画面の強調演出用
	int m_highlightIndex;     // 0:エンド名 1:髪 2:時間
	int m_highlightTimer;     // 強調演出のタイマー
	bool m_countFinished;     // カウント終了フラグ

	bool m_highlightFinished;	//3項目すべて強調が終わったかフラグ


	// ランキング登録済みか
	bool m_rankingRegistered;

public:

	Ending(int endingType);
	void Update();
	void Draw();

	
};
