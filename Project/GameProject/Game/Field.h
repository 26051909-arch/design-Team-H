#pragma once
#include "Base/Base.h"

// マップのサイズ設定（横21マス、縦12マス、1マス92px）
#define MAP_WIDTH    21
#define MAP_HEIGHT   12
#define MAP_TIP_SIZE 92
extern int g_currentStage;
class Field : public Base {
private:
    CImage m_mapTip;                     // マップチップ画像オブジェクト
    int stage[MAP_HEIGHT][MAP_WIDTH];    // マップ配置データ（0:床, 1以上:壁など）
    CImage m_img;

public:
    // コンストラクタ（初期化）
    Field();

    // 毎フレーム呼ばれる更新・描画関数
    void Update() override;
    void Draw() override;

    // 当たり判定用関数
    int CollisionPoint(const CVector2D& pos);
    int CollisionRect(const CVector2D& pos, const CRect& rect);
    int GetTip(const CVector2D& pos);


    bool m_stage5CharacterCreated = false;

   

};
extern int g_currentStage;

extern int g_traderRoomEnterCount;


int GetMapTile(int stage, int row, int col);	//これは動かさない