#include "Inventory.h"
#include"Player.h"

Inventory::Inventory() : Base(eType_UI)
{

    m_is_open = false;
    m_select = -1;

    // 最初からハサミを装備
    m_equipped_item = eItem_Hasami;


    // 髪の最大所持数
    m_max_hair_count = 10;



    // 所持数をすべて0で初期化
    for (int i = 0; i < eItem_Max; i++) {
       
        m_item_count[i] = 0;
        m_item_discovered[i] = false;

    }

    // main.cpp の ADD_RESOURCE で登録したアイテム画像を複製
    m_item_img[eItem_Water] = COPY_RESOURCE("Water", CImage);
    m_item_img[eItem_Medicine] = COPY_RESOURCE("Medicine", CImage);
    m_item_img[eItem_Yumiya] = COPY_RESOURCE("Yumiya", CImage);
    m_item_img[eItem_Hasami] = COPY_RESOURCE("Hasami", CImage);
    m_item_img[eItem_Menou] = COPY_RESOURCE("Menou", CImage);
    m_item_img[eItem_Hair] = COPY_RESOURCE("Hair", CImage);

    // 画像サイズを統一
    for (int i = 0; i < eItem_Max; i++) {
        m_item_img[i].SetSize(64, 64);
    }
}


void Inventory::Update()
{
    // ★ Tabキー（割り当てたボタン番号）を押したら開閉を切り替え
    if (PUSH(CInput::eButton7)) {
        m_is_open = !m_is_open;
    }



    // Playerの所持数を確認
    Player* player =
        dynamic_cast<Player*>(Base::FindObject(eType_Player));

    if (player != nullptr) {

        // 瑪瑙を一度でも入手していたら記録
        if (player->GetMenou() > 0) {
            m_item_discovered[eItem_Menou] = true;
        }

        // 髪を一度でも入手していたら記録
        if (player->GetHair() > 0) {
            m_item_discovered[eItem_Hair] = true;
        }
    }


    // 閉じているときは選択・使用操作をしない
    if (!m_is_open) return;

    // --------------------------------------------------
    // 1. マウス座標を取得する
    // --------------------------------------------------
    // ※ もし Trader.cpp で別の書き方をしている場合はそちらに合わせてください
    CVector2D mousePos = CInput::GetMousePoint();

    // --------------------------------------------------
    // 2. マウスが乗っているアイテム枠を探す
    // --------------------------------------------------
    CVector2D winPos(460.0f, 180.0f);
    m_select = -1; // 一旦リセット

    for (int i = 0; i < eItem_Max; i++) {
        int col = i % 2;
        int row = i / 2;

        float x = winPos.x + 70.0f + col * 460.0f;
        float y = winPos.y + 120.0f + row * 170.0f;

        // Draw() で描いているスロット枠と同じ矩形（左, 上, 右, 下）を作る
        CRect slotRect(x - 10.0f, y - 10.0f, (x - 10.0f) + 400.0f, (y - 10.0f) + 120.0f);

        // 矩形とマウス座標が重なっているか判定
        if (CCollision::CollisionRectPoint(slotRect, mousePos)) {
            m_select = i;
            break;
        }
    }

    // 3. 左クリックでアイテムを使用・装備する
    if (m_select >= 0 && PUSH(CInput::eMouseL)) {

        // --------------------------------
        // 薬を使用する
        // --------------------------------
        if (m_select == eItem_Medicine) {

            // 薬を持っているか確認
            if (player != nullptr &&
                m_item_count[eItem_Medicine] > 0) {

                // HPを20回復できた場合だけ薬を1個消費   <-ここで薬の回復量も調整
                if (player->Heal(20.0f)) {
                    AddItem(eItem_Medicine, -1);
                }
            }
        }

        // --------------------------------
        // 清めた水・弓矢・ハサミを装備する
        // --------------------------------
        else if (m_select == eItem_Water ||
            m_select == eItem_Yumiya ||
            m_select == eItem_Hasami) {

            // ハサミは初期装備なので常に装備可能
            if (m_select == eItem_Hasami) {
                m_equipped_item = eItem_Hasami;
            }
            // 清めた水と弓矢は所持数が1以上なら装備可能
            else if (m_item_count[m_select] > 0) {
                m_equipped_item = m_select;
            }
        }
    }
}

void Inventory::Draw()
{
    // 閉じているときは描画しない
    if (!m_is_open) return;

    // --------------------------------------------------
    // 1. 背景ウィンドウ
    // --------------------------------------------------
    CVector2D winPos(460.0f, 180.0f);
    CVector2D winSize(1000.0f, 700.0f);

    // 外枠（茜色）と内側背景（朱色）
    Utility::DrawQuad(winPos - CVector2D(4, 4),
        winSize + CVector2D(8, 8),
        CVector4D(0.35f, 0.07f, 0.08f, 1.0f));
    Utility::DrawQuad(winPos, winSize, CVector4D(0.65f, 0.16f, 0.12f, 0.95f));

    // タイトル文字
    if (FONT_T()) {
        FONT_T()->Draw((int)winPos.x + 40, (int)winPos.y + 50, 1.0f, 1.0f, 1.0f, "【 持ち物一覧 】  (Tabで閉じる / 矢印で選択 / 左クリックで使用)");
    }

    // --------------------------------------------------
    // 2. アイテム一覧の表示（2列 × 3行）
    // --------------------------------------------------
    const char* item_names[eItem_Max] = {
        "清めた水",
        "薬",
        "弓矢",
        "ハサミ",
        "瑪瑙",
        "髪"
    };

    // Playerを取得
    Player* player = dynamic_cast<Player*>(Base::FindObject(eType_Player));


    for (int i = 0; i < eItem_Max; i++) {


        // 基本的にはInventory側の所持数を使う
        int itemCount = m_item_count[i];

        // 髪の毛と瑪瑙だけPlayer側から取得する
        if (player != nullptr) {

            if (i == eItem_Menou) {
                itemCount = player->GetMenou();
            }
            else if (i == eItem_Hair) {
                itemCount = player->GetHair();
            }
        }


        // 一度も入手していないアイテムは表示しない
        /*if (i != eItem_Hasami) {
           
            // 瑪瑙と髪はPlayer側の所持数で判定
            if (i == eItem_Menou || i == eItem_Hair) {
                if (itemCount <= 0 && !m_item_discovered[i]) {
                    continue;
                }
            }
            else {
                if (!m_item_discovered[i]) {
                    continue;
                }
            }
        }*/


        // 一度も入手していないアイテムは表示しない
        if (i != eItem_Hasami && !m_item_discovered[i]) {
            continue;
        }


        int col = i % 2; // 列（0 か 1）
        int row = i / 2; // 行（0, 1, 2）

        float x = winPos.x + 70.0f + col * 460.0f;
        float y = winPos.y + 120.0f + row * 170.0f;

        // 選択中のスロットは明るい黄色、それ以外は薄いグレー
        CVector4D slot_color = (i == m_select)
            ? CVector4D(0.55f, 0.5f, 0.2f, 0.9f)
            : CVector4D(0.25f, 0.25f, 0.35f, 0.8f);

        Utility::DrawQuad(CVector2D(x - 10, y - 10), CVector2D(400, 120), slot_color);

        // アイテム画像
        m_item_img[i].SetPos(x + 10, y + 18);
        m_item_img[i].Draw();

        // アイテム名と所持数
        if (FONT_T()) {
            FONT_T()->Draw((int)x + 100, (int)y + 45, 1.0f, 1.0f, 1.0f, "%s", item_names[i]);

            
            // ハサミ・弓矢は装備中のときだけ表示
            if (i == eItem_Hasami || i == eItem_Yumiya) {

                if (i == m_equipped_item) {
                    FONT_T()->Draw((int)x + 300, (int)y + 90,
                        0.9f, 0.9f, 0.3f, "装備中");
                }

            }
            // 清めた水は装備中でも所持数を表示
            else if (i == eItem_Water) {

                // 装備中の表示
                if (i == m_equipped_item) {
                    FONT_T()->Draw((int)x + 300, (int)y + 90,
                        0.9f, 0.9f, 0.3f, "装備中");
                }

                // 所持数の表示
                if (itemCount <= 0) {
                    FONT_T()->Draw((int)x + 100, (int)y + 90,
                        1.0f, 0.2f, 0.2f, "所持数 : 0");
                }
                else {
                    FONT_T()->Draw((int)x + 100, (int)y + 90,
                        1.0f, 1.0f, 0.0f, "所持数 : %d", itemCount);
                }

            }
            // 瑪瑙専用の表示
            else if (i == eItem_Menou) {

                if (itemCount <= 0) {
                    FONT_T()->Draw((int)x + 100, (int)y + 90,
                        1.0f, 0.2f, 0.2f, "所持数 : 0");
                }
                else {
                    FONT_T()->Draw((int)x + 100, (int)y + 90,
                        1.0f, 1.0f, 0.0f, "所持数 : %d", itemCount);
                }

            }
            // 髪専用の表示
            else if (i == eItem_Hair) {

                FONT_T()->Draw((int)x + 100, (int)y + 90,
                    1.0f, 1.0f, 0.0f,
                    "所持数 : %d / %d", itemCount, m_max_hair_count);

            }
            // その他のアイテム
            else if (itemCount <= 0) {

                FONT_T()->Draw((int)x + 100, (int)y + 90,
                    1.0f, 0.2f, 0.2f, "所持数 : 0");

            }
            else {

                FONT_T()->Draw((int)x + 100, (int)y + 90,
                    1.0f, 1.0f, 0.0f, "所持数 : %d", itemCount);

            }
        }
    }
}

void Inventory::AddItem(int item_id, int count)
{
    if (item_id >= 0 && item_id < eItem_Max) {
        m_item_count[item_id] += count;
        // 常に必ず0以上を保証
        if (m_item_count[item_id] < 0) {
            m_item_count[item_id] = 0;
        }

        // 1個以上入手したことがあれば記録
        if (count > 0) {
            m_item_discovered[item_id] = true;
        }
    }
}

int Inventory::GetItemCount(int item_id) const
{
    if (item_id >= 0 && item_id < eItem_Max) {
        return m_item_count[item_id];
    }
    return 0;
}

void Inventory::SetDiscovered(int item_id)
{
    if (item_id >= 0 && item_id < eItem_Max) {
        m_item_discovered[item_id] = true;
    }
}