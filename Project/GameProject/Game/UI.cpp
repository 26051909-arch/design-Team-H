#include"UI.h"
#include"Trader.h"
#include"Talk.h"


UI::UI() : Base(eType_UI)
{
    m_img_attack = COPY_RESOURCE("UI_Attack", CImage);
    m_img_guard = COPY_RESOURCE("UI_Guard", CImage);
    m_img_dash = COPY_RESOURCE("UI_Dash", CImage);
    m_img_item = COPY_RESOURCE("UI_Item", CImage);
    m_img_return = COPY_RESOURCE("UI_Return", CImage);


    // フォントリソースの取得
    m_font = GET_RESOURCE("TitleFont", CFont);


    m_img_attack.SetSize(160, 60);
    m_img_guard.SetSize(160, 60);
    m_img_dash.SetSize(160, 60);
    m_img_item.SetSize(160, 60);
    m_img_return.SetSize(160, 60);


}

void UI::Update()
{

    
}


void UI::Draw()
{

    // 会話中なら操作UIを表示しない
    if (Base::FindObject(eType_Talk) != nullptr)
    {
        return;
    }


    // ★ 画面左下の基準位置
    // 例: 画面幅1920x1080の場合、Y=880あたりから下に並べる
    int startX = 75;                     // 左端からの距離
    int startY = SCREEN_HEIGHT - 55;    // 下端からの距離
    int lineSpacing = 340;                // 1コ目の先頭から２コ目の先頭の距離
    int labelWidth = 100;                // 「マウス左」テキストの横幅分の余白

    int font_x = 20;                    //フォントのX座標
    int font_y = 30;                    //フォントのY座標



    // ★ 商人オブジェクトを探してショップが開いているかチェック
    Trader* trader = (Trader*)Base::FindObject(eType_Trader);
    bool is_shop_open = (trader != nullptr && trader->IsShopOpen());


    //ショップ画面が開いている時
    if (is_shop_open)
    {
        // [ Z ] + [戻る画像] だけを表示
        if (FONT("MyFont36")) {
            FONT("MyFont36")->Draw(startX - font_x + 27, startY + font_y, 1.0f, 1.0f, 0.2f, "[ Z ]");
        }
        m_img_return.SetPos(startX + labelWidth, startY);
        m_img_return.Draw();
    }


    else {
        //通常プレイ中（ショップが開いていない時）

        // 1コ目: 攻撃 [マウス左] + [攻撃画像]
        if (FONT("MyFont36")) {
            FONT("MyFont36")->Draw(startX - font_x - 19, startY + font_y, 1.0f, 1.0f, 0.2f, "[マウス左]");
        }
        m_img_attack.SetPos(startX + labelWidth, startY);
        m_img_attack.Draw();


        // 2コ目: 防御 [マウス右] + [防御画像]
        if (FONT("MyFont36")) {
            FONT("MyFont36")->Draw(startX + lineSpacing * 1 - font_x - 20, startY + font_y, 1.0f, 1.0f, 0.2f, "[マウス右長押し]");
        }
        m_img_guard.SetPos(startX + labelWidth + lineSpacing * 1 + 76, startY);
        m_img_guard.Draw();


        // 3コ目: ダッシュ [Shift] + [ダッシュ画像]
        if (FONT("MyFont36")) {
            FONT("MyFont36")->Draw(startX + lineSpacing * 2 - font_x + 40, startY + font_y, 0.2f, 1.0f, 1.0f, "[スペース]");
        }
        m_img_dash.SetPos(startX + labelWidth + lineSpacing * 2 + 60, startY);
        m_img_dash.Draw();


        // 4コ目: 持ち物 [Eキー] + [持ち物画像]
        if (FONT("MyFont36")) {
            FONT("MyFont36")->Draw(startX + lineSpacing * 3 - font_x + 29, startY + font_y, 0.2f, 1.0f, 0.2f, "[ TAB ]");
        }
        m_img_item.SetPos(startX + labelWidth + lineSpacing * 3, startY);
        m_img_item.Draw();
    }
}