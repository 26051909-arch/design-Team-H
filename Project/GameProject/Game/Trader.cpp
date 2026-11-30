#include "Trader.h"

extern int g_currentStage;
int g_playerGold = 450;

struct ShopItem {
    const char* name;
    int price;
};

static ShopItem g_shopItems[] = {
    { "はさみ",    100 },
    { "Attack Boost", 250 },
    { "Speed Shoes",  200 },
};
static const int ITEM_COUNT = sizeof(g_shopItems) / sizeof(g_shopItems);

static TexAnim _idleMae[] = { {0, 12}, {1, 12} };
static TexAnim _idleUshiro[] = { {4, 12}, {5, 12} };
static TexAnim _idleYoko[] = { {8, 12}, {9, 12} };

TexAnimData Trader::_anim_data[] = {
    ANIMDATA(_idleMae),
    ANIMDATA(_idleUshiro),
    ANIMDATA(_idleYoko),
};

Trader::Trader(const CVector2D& pos) : Base(eType_Trader)
{
    m_img = COPY_RESOURCE("Trader", CImage);
    m_img.ChangeAnimation(eAnimIdleMae, true);

    m_pos_old = m_pos = pos;
    m_img.SetSize(128, 128);
    m_img.SetCenter(64, 123);
    m_rect = CRect(-32, -108, 32, 0);

    m_is_near = false;
    m_is_shop_open = false;
    m_selected_item = -1;
}

void Trader::Update()
{
    // ステージ5以外なら自滅
    if (g_currentStage != 5) {
        m_is_near = false;
        m_is_shop_open = false;
        SetKill();
        return;
    }

    m_img.UpdateAnimation();

    // 1. プレイヤーとの距離判定（横150px, 縦250px以内）
    Base* player = Base::FindObject(eType_Player);
    if (player) {
        float diffX = fabsf(player->m_pos.x - m_pos.x);
        float diffY = fabsf(player->m_pos.y - m_pos.y);
        m_is_near = (diffX <= 150.0f && diffY <= 250.0f);
    }
    else {
        m_is_near = false;
    }

    // 2. Zキーでショップ開閉
    if (PUSH(CInput::eButton1)) {
        if (m_is_shop_open) {
            m_is_shop_open = false; // 開いている時は閉じる
        }
        else if (m_is_near) {
            m_is_shop_open = true;  // 近くにいる時は開く
        }
    }

    // 3. マウスのホバー選択 ＆ 左クリックで購入処理
    m_selected_item = -1;
    if (m_is_shop_open) {
        CVector2D mousePos = CInput::GetMousePoint();

        float startX = 460.0f;
        float startY = 220.0f;
        float itemWidth = 200.0f;
        float itemHeight = 65.0f;
        float spacing = 80.0f;

        for (int i = 0; i < ITEM_COUNT; ++i) {
            float boxY = startY + i * spacing;

            if (mousePos.x >= startX && mousePos.x <= startX + itemWidth &&
                mousePos.y >= boxY && mousePos.y <= boxY + itemHeight)
            {
                m_selected_item = i; // ホバー表示用の番号

                // ★ 左クリック（eMouseL）で購入！
                if (PUSH(CInput::eMouseL)) {
                    if (g_playerGold >= g_shopItems[i].price) {
                        g_playerGold -= g_shopItems[i].price; // Goldを減らす
                    }
                }
            }
        }
    }
}
void Trader::Draw()
{
    if (g_currentStage != 5) return;

    // スクロール位置を考慮して商人描画
    CVector2D screenPos = GetScreenPos(m_pos);
    m_img.SetPos(screenPos);
    m_img.Draw();

    // ★ 接近時：頭上に [Z] SHOP 表示
    if (m_is_near && !m_is_shop_open) {
        Utility::DrawQuad(
            CVector2D(screenPos.x - 60, screenPos.y - 150),
            CVector2D(120, 36),
            CVector4D(0.0f, 0.0f, 0.0f, 0.75f)
        );
        if (FONT_T()) {
            FONT_T()->Draw(
                (int)(screenPos.x - 48),
                (int)(screenPos.y - 144),
                1.0f, 1.0f, 1.0f, "[Z] SHOP"
            );
        }
    }

    // ショップ画面描画
    if (m_is_shop_open) {
        CVector2D winPos(200, 140);
        CVector2D winSize(880, 560);

        Utility::DrawQuad(winPos, winSize, CVector4D(0.05f, 0.05f, 0.12f, 0.92f));

        Utility::DrawQuad(winPos, CVector2D(winSize.x, 4), CVector4D(0.9f, 0.75f, 0.2f, 1.0f));
        Utility::DrawQuad(winPos, CVector2D(4, winSize.y), CVector4D(0.9f, 0.75f, 0.2f, 1.0f));
        Utility::DrawQuad(CVector2D(winPos.x, winPos.y + winSize.y - 4), CVector2D(winSize.x, 4), CVector4D(0.9f, 0.75f, 0.2f, 1.0f));
        Utility::DrawQuad(CVector2D(winPos.x + winSize.x - 4, winPos.y), CVector2D(4, winSize.y), CVector4D(0.9f, 0.75f, 0.2f, 1.0f));

        if (FONT_T()) {
            FONT_T()->Draw((int)winPos.x + 340, (int)winPos.y + 25, 1.0f, 0.85f, 0.2f, "=== ITEM SHOP ===");
        }

        // PLAYER枠
        CVector2D pBoxPos(winPos.x + 30, winPos.y + 80);
        CVector2D pBoxSize(180, 360);
        Utility::DrawQuad(pBoxPos, pBoxSize, CVector4D(0.1f, 0.14f, 0.22f, 0.85f));

        if (FONT_T()) {
            FONT_T()->Draw((int)pBoxPos.x + 35, (int)pBoxPos.y + 20, 0.7f, 0.9f, 1.0f, "[ PLAYER ]");
            FONT_T()->Draw((int)pBoxPos.x + 55, (int)pBoxPos.y + 120, 1.0f, 1.0f, 1.0f, "( Hero )");
            FONT_T()->Draw((int)pBoxPos.x + 20, (int)pBoxPos.y + 280, 1.0f, 0.9f, 0.3f, "GOLD: %d G", g_playerGold);
        }

        // TRADER枠
        CVector2D tBoxPos(winPos.x + winSize.x - 210, winPos.y + 80);
        CVector2D tBoxSize(180, 360);
        Utility::DrawQuad(tBoxPos, tBoxSize, CVector4D(0.1f, 0.14f, 0.22f, 0.85f));

        if (FONT_T()) {
            FONT_T()->Draw((int)tBoxPos.x + 35, (int)tBoxPos.y + 20, 1.0f, 0.85f, 0.2f, "[ TRADER ]");
            FONT_T()->Draw((int)tBoxPos.x + 25, (int)tBoxPos.y + 120, 1.0f, 0.9f, 0.4f, "( Merchant )");
            FONT_T()->Draw((int)tBoxPos.x + 25, (int)tBoxPos.y + 280, 0.8f, 0.8f, 0.8f, "Welcome!");
        }

        // 商品リスト
        float startX = 460.0f;
        float startY = 220.0f;
        float itemWidth = 200.0f;
        float itemHeight = 65.0f;
        float spacing = 80.0f;

        for (int i = 0; i < ITEM_COUNT; ++i) {
            float boxY = startY + i * spacing;
            bool isSelected = (m_selected_item == i);

            CVector4D bgColor = isSelected ? CVector4D(0.22f, 0.32f, 0.5f, 0.95f) : CVector4D(0.12f, 0.15f, 0.22f, 0.85f);
            CVector4D borderColor = isSelected ? CVector4D(1.0f, 0.85f, 0.3f, 1.0f) : CVector4D(0.35f, 0.4f, 0.5f, 0.8f);

            Utility::DrawQuad(CVector2D(startX, boxY), CVector2D(itemWidth, itemHeight), bgColor);
            Utility::DrawQuad(CVector2D(startX, boxY), CVector2D(itemWidth, 2), borderColor);
            Utility::DrawQuad(CVector2D(startX, boxY), CVector2D(2, itemHeight), borderColor);
            Utility::DrawQuad(CVector2D(startX, boxY + itemHeight - 2), CVector2D(itemWidth, 2), borderColor);
            Utility::DrawQuad(CVector2D(startX + itemWidth - 2, boxY), CVector2D(2, itemHeight), borderColor);

            if (FONT_T()) {
                FONT_T()->Draw((int)startX + 15, (int)boxY + 12, 1.0f, 1.0f, 1.0f, g_shopItems[i].name);
                FONT_T()->Draw((int)startX + 15, (int)boxY + 36, 1.0f, 0.85f, 0.2f, "%d G", g_shopItems[i].price);
            }
        }
    }
}

void Trader::Collision(Base* b)
{
    // 距離判定はUpdate内で行うため空でOK
}