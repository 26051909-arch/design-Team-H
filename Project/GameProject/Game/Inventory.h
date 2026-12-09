#pragma once
#include "../Base/Base.h"

class Inventory : public Base {
public:
    // アイテムの種類（番号と名前を対応させる）
    enum {
        eItem_Water,    // 清めた水
        eItem_Medicine, // 薬
        eItem_Yumiya,   // 弓矢
        eItem_Hasami,   // ハサミ
        eItem_Menou,    // 瑪瑙
        eItem_Hair,     // 髪
        eItem_Max       // アイテム総数（6個）
    };

private:
    bool m_is_open;                 // 一覧を開いているか
    CImage m_item_img[eItem_Max];   // アイテム画像
    int m_item_count[eItem_Max];    // 各アイテムの所持数
    int m_select;

public:
    Inventory();
    void Update() override;
    void Draw() override;

    // 開閉状態を取得する（プレイヤーの移動停止などに使う）
    bool IsOpen() const { return m_is_open; }

    //１度でも入手したことがあるかカウント
    bool m_item_discovered[eItem_Max];

    //現在装備しているアイテム
    int m_equipped_item;

    int m_max_hair_count;  // 髪の最大所持数


    int GetEquippedItem() const {
        return m_equipped_item;
    }

    void SetEquippedItem(int item)
    {
        m_equipped_item = item;
    }

    void SetMaxHairCount(int count) {
        m_max_hair_count = count;
    }

    // アイテムを増減する（Shopで買ったときなどに呼ぶ用）
    void AddItem(int item_id, int count = 1);
    int GetItemCount(int item_id) const;
    void SetDiscovered(int item_id);
};