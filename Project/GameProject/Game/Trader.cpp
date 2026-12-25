#include "Trader.h"
#include "../Base/Base.h"
#include "Inventory.h"
#include"Player.h"
#include"Talk.h"
#include"Field.h"
#include<vector>

// 他のファイル（Field.cppなど）で定義されているステージ番号を参照
extern int g_currentStage;

// 商人との会話の進行段階
int g_trader_talk_count = 0;

// 会話終了後、部屋を出たか
bool g_trader_left_room_after_talk = false;

// ==========================================
// 商品データ定義（6種類・縦3×横2）
// ==========================================
struct ShopItem {
    const char* name; // アイテム名
    int price;        // 価格
};


//ショップアイテム値段
static ShopItem g_shopItems[] = {
    { "清めた水", 2 },
    { "薬",       3 },
    { "弓矢",     5 },
};


static const int ITEM_COUNT = sizeof(g_shopItems) / sizeof(g_shopItems[0]);


// ==========================================
// アニメーションデータ定義
// ==========================================
static TexAnim _idleMae[] = { {0, 12}, {1, 12} };
static TexAnim _idleUshiro[] = { {4, 12}, {5, 12} };
static TexAnim _idleYoko[] = { {8, 12}, {9, 12} };

TexAnimData Trader::_anim_data[] = {
    ANIMDATA(_idleMae),
    ANIMDATA(_idleUshiro),
    ANIMDATA(_idleYoko),
};

// ==========================================
// コンストラクタ
// ==========================================
Trader::Trader(const CVector2D& pos):Base(eType_Trader){
    m_img = COPY_RESOURCE("Trader", CImage);
    m_img.ChangeAnimation(eAnimIdleMae, true);

    // コンストラクタ内で読み込み [1, 2]
    //m_player_portrait.Load("Image/Player_Shop.png");
    //m_trader_portrait.Load("Image/Trader_Shop.png");

    m_pos_old = m_pos = pos;
    m_img.SetSize(96, 96);
    m_img.SetCenter(48, 94);
    m_rect = CRect(-32, -108, 32, 0);

    m_item_img[5] = COPY_RESOURCE("Water", CImage);
    m_item_img[6] = COPY_RESOURCE("Medicine", CImage);
    m_item_img[7] = COPY_RESOURCE("Yumiya", CImage);

    m_is_near = false;
    m_is_shop_open = false;
    m_selected_item = -1;
    m_yumiya_sold = false;
}

// ==========================================
// 更新処理
// ==========================================
void Trader::Update()
{
    if (g_currentStage != 5) {

        // 会話を一度でも終えていて、部屋を出た
        if (g_trader_talk_count > 0) {
            g_trader_left_room_after_talk = true;
        }

        m_is_near = false;
        m_is_shop_open = false;
        SetKill();
        return;
    }

    if (m_spend_timer > 0) {
        m_spend_timer--;
    }

    m_img.UpdateAnimation();

    // 1. プレイヤーとの距離判定（横幅150px、高さ250px以内）
    Base* player = Base::FindObject(eType_Player);
    if (player) {
        float diffX = fabsf(player->m_pos.x - m_pos.x);
        float diffY = fabsf(player->m_pos.y - m_pos.y);
        m_is_near = (diffX <= 150.0f && diffY <= 110.0f);
    }
    else {
        m_is_near = false;
    }


    // 会話中は商人の操作を停止
    if (Base::FindObject(eType_Talk) != nullptr) {
        return;
    }

    // プレイヤーが近くにいて、Zキーが押されたら会話開始
    if (!m_is_shop_open && m_is_near &&
        PUSH(CInput::eButton1)) {

        std::vector<TalkData> talkList;
        // 会話終了後、部屋を出ずに再度話しかけた場合
        if (g_trader_talk_count > 0 && !g_trader_left_room_after_talk)
        {
            talkList = {
                { eSpeaker_Trader, "ようこそ。" },
            };
        }
        else if (g_trader_talk_count == 0)
        {
            

            // 初めて商人の部屋に来たとき
            talkList = {
                {eSpeaker_Trader, "こんばんは。"},
                { eSpeaker_Player, "あなたは誰？\nここで何してるの？" },
                { eSpeaker_Trader, "僕は商人をしているものです。\n雨に降られてここに雨宿りしにきたんです。" },
                { eSpeaker_Trader, "あなたは？" },
                { eSpeaker_Player, "私は…\nちょっとね…。\n今は帰る為に下に降りる梯子を探してる。" },
                { eSpeaker_Trader, "梯子ですか？\n梯子なら奥の方の部屋にありますよ。\n僕もその梯子を上ってきたので" },
                { eSpeaker_Player, "そう…ありがとう。\nここでは何を売ってるの？" },
                { eSpeaker_Trader, "薬などを売っています。他には清めた水や弓矢を。" },
                { eSpeaker_Trader, "ここはまともに弔われていない遺体がありますからね。霊も多い。\nその為にも、清めた水を持っておくことをおすすめします。" },
                { eSpeaker_Trader, "弓矢は対人用です。\nここには霊だけで無く、追剥も多いですから。" },
                { eSpeaker_Player, "買いたいけど、生憎今はお金を持ってない。" },
                { eSpeaker_Trader, "お金じゃなくて構いませんよ。\nどうやら、ここには至る所に瑪瑙（めのう）が落ちているの\nでそれを渡して貰えれば数に見合う品を売りますよ。" },
                { eSpeaker_Player, "メノウって？" },
                { eSpeaker_Trader, "瑪瑙は茜色で縞模様の入った石のようなものです\nこの国ではあまり価値がありませんが、宋に売りに行くと\nこれが飛ぶように売れるんです" },
                { eSpeaker_Player, "分かった。品物が必要になったら、そのメノウを持ってくる" },
                { eSpeaker_Trader, "はい。お待ちしています。" },


            };

        }
        else if(g_trader_talk_count == 1) 
        {
            
                // 1回目に商人の部屋に来たとき
                talkList = {
                    {eSpeaker_Trader, "ようこそ。"},
                };
            
        }
        else if (g_trader_talk_count == 2)
        {

            // 2回目に商人の部屋に来たとき
            talkList = {
                { eSpeaker_Player, "あなたはずっと商人をしてるの？" },
                { eSpeaker_Trader, "実を言うと、私は数年前まで宋にある屠畜場で働いていたんです。"},
                { eSpeaker_Player, "どんな仕事なの？" },
                { eSpeaker_Trader, "豚や羊を処理して食用の肉に加工する仕事ですよ。\nやりがいを感じていたは良いものの、疫病のせいで家畜の供\n給が止まって失業しました。"},
                { eSpeaker_Player, "その後、すぐに商人に？" },
                { eSpeaker_Trader, "いいえ。仕事を失った後は荒れた都を宛てもなく放浪していま\nした。\n飢えと寒さでいつ野垂れ死にしてもおかしくない毎日でしたよ。"},
                { eSpeaker_Player, "そうなんだ…。" },
                { eSpeaker_Trader, "そんな放浪生活をしていた酷い雨の日に、雨宿りをする為\nにボロ屋に入ったんです。\nそこでとある老人に出会ったのです。"},
                { eSpeaker_Trader, "私の人生が再び輝きを取り戻したのは、あの日からなんです。"},

            };

        }
        else if (g_trader_talk_count == 3)
        {
            // 3回目に商人の部屋に来たとき
            talkList = {

                { eSpeaker_Trader, "ところで、遺体を見ることに抵抗は無いんですか？"},
                { eSpeaker_Player, "別に。昔から、死とは隣り合わせだったし。" },
                { eSpeaker_Trader, "というと…？"},
                { eSpeaker_Player, "私は元々捨て子だから。物心ついた時から、関係のよく分か\nらない女が親代わりみたいなものだったの。\nこき使われて、他人の物を盗んで生きてきた。" },
                { eSpeaker_Player, "そんな世界で生きてたら、死体なんていっぱい見る。" },

            };


        }
        else if (g_trader_talk_count == 4)
        {

            // 4回目に商人の部屋に来たとき
            talkList = {
                { eSpeaker_Player, "あなたが出会ったって老人はあなたにどんな影響を与えたの？" },
                { eSpeaker_Trader, "その老人は仙人だったんです。"},
                { eSpeaker_Player, "仙人…？おとぎ話でしょ？" },
                { eSpeaker_Trader, "まあ、そう言わずに聞いて下さい。\nその老人は石ころを手で包み込んでこすり合わせると、\n私の前で黄金に変えてしまいました。"},
                { eSpeaker_Trader, "老人は望めば、何でも黄金に変えてしまう力を持っていたん\nです。\nですが、老人の目には光がありませんでした。"},
                { eSpeaker_Player, "…意味分かんない。何が不満だったの？\nその力があれば、”あの人”みたいに誰かを騙したり、\n私みたいに奪って生きていかなくていいのに。" },

            };

        }
        else if (g_trader_talk_count == 5)
        {

            // 5回目に商人の部屋に来たとき
            talkList = {
                { eSpeaker_Trader, "「何でも手に入る生活はあまりにも退屈だ。失う痛みも無け\nれば、飢えも後ろめたさも無い。私は気付いた。\n価値とは失った後に自分の中に残る寂寞感なのだ。」"},
                { eSpeaker_Trader, "彼は黄金を奪おうとした私の心を見透かしたように言いまし\nた。\n自分と同じような「空っぽの地獄」に落としたく無かったの\nでしょう。"},
                { eSpeaker_Trader, "彼の話の後、僕は自分の人生をもう一度やり直してみようと\n思ったんです。"},
                { eSpeaker_Trader, "この世界で泥水をすすりながら生きたら、案外価値の\nある人生になるんじゃないかと思って。"},
                { eSpeaker_Player, "価値のある人生…。" },

            };

        }
        else if (g_trader_talk_count == 6)
        {

            // 6回目に商人の部屋に来たとき
            talkList = {
               
                { eSpeaker_Trader, "差し支えなければ、あなたの親代わりだった人のことを聞\nかせていただけませんか？"},
                { eSpeaker_Player, "あの人は、私に生き方を教えてくれた。いや、自然と学んだ\nと言う方が正しいかも。" },
                { eSpeaker_Player, "他人を騙すか、何かを奪うかしないと明日を生きられないって。\n正しい生き方で無いことは分かってるけど、私もあの人も\nその事にずっと無関心でいたの。" },
                { eSpeaker_Player, "あの人が死んだ時、私は泣いた。\nでも、それは手向けの為の涙じゃなかった。" },
                { eSpeaker_Player, "私には盗むという生きがい以外何も無いって気付いたから。\n今までずっと、誰かにすがって、罪を犯すことでしか生きて\nこられなかったから。" },
                { eSpeaker_Player, "空っぽで汚れた自分のまま、これから何十年も一人で生きて\nいかなきゃいけないのかと思ったら、どうしようもなく打ち\nひしがれて、涙が出たの。" },
                { eSpeaker_Player, "私が私じゃなかったら、もっと上手く生きれたかもしれない。\n…でも、それも詭弁なんだろうね。"},
            };

        }
        else if (g_trader_talk_count >= 7)
        {
            // 7回目以降に商人の部屋に来たとき
            talkList = {

                { eSpeaker_Trader, "ようこそ"},

            };
        }
        

        new Talk(talkList, ePartner_Trader, true);
    }


    // 2. Zキーでショップを閉じる
    if (m_is_shop_open && PUSH(CInput::eButton1)) {
        m_is_shop_open = false;
    }

    // 3. マウスの選択 ＆ 左クリックで購入
    m_selected_item = -1;
    if (m_is_shop_open) {
        CVector2D mousePos = CInput::GetMousePoint();

        // ★ Draw() とまったく同じ計算で真ん中の基準位置を出す
        CVector2D winSize(880, 560);
        CVector2D winPos(
            (SCREEN_WIDTH - winSize.x) / 2.0f,
            (SCREEN_HEIGHT - winSize.y) / 2.0f
        );

        float startX = winPos.x + 242.5f;
        float startY = winPos.y + 80.0f;
        float itemWidth = 190.0f;
        float itemHeight = 65.0f;
        float spacingX = 205.0f;
        float spacingY = 80.0f;

        for (int i = 0; i < ITEM_COUNT; ++i) {

            // 弓矢を購入済みなら選択できない
            if (i == 2 && m_yumiya_sold) {
                continue;
            }

            int col = i % 2;
            int row = i / 2;

            float boxX = startX + col * spacingX;
            float boxY = startY + row * spacingY;

            if (mousePos.x >= boxX && mousePos.x <= boxX + itemWidth &&
                mousePos.y >= boxY && mousePos.y <= boxY + itemHeight)
            {
                m_selected_item = i;

                if (PUSH(CInput::eMouseL)) {

                    // プレイヤーを取得
                    Player* player = dynamic_cast<Player*>(Base::FindObject(eType_Player));

                    if (player) {

                        // 瑪瑙が足りているか確認して消費
                        if (player->UseMenou(g_shopItems[i].price)) {
                            // ★ ここに2行だけ書く（if は不要！）
                            m_spend_amount = g_shopItems[i].price;
                            m_spend_timer = 60;

                            // Inventoryを探して購入したアイテムを追加
                            for (auto& b : Base::FindObjects(eType_UI)) {

                                if (Inventory* inv = dynamic_cast<Inventory*>(b)) {

                                    switch (i) {

                                    case 0: // 清めた水
                                        inv->AddItem(Inventory::eItem_Water, 1);
                                        break;

                                    case 1: // 薬
                                        inv->AddItem(Inventory::eItem_Medicine, 1);
                                        break;

                                    case 2: // 弓矢
                                        inv->AddItem(Inventory::eItem_Yumiya, 1);
                                        m_yumiya_sold = true;
                                        break;
                                    }

                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
// ==========================================
// 描画処理
// ==========================================
void Trader::Draw()
{
    if (g_currentStage != 5) return;

    CVector2D screenPos = GetScreenPos(m_pos);
    m_img.SetPos(screenPos);
    m_img.Draw();

    // 接近時吹き出し
    if (m_is_near && !m_is_shop_open) {
        Utility::DrawQuad(
            CVector2D(screenPos.x - 60, screenPos.y - 150),
            CVector2D(120, 36),
            CVector4D(0.0f, 0.0f, 0.0f, 0.75f)
        );
        if (FONT("MyFont")) {
            FONT("MyFont")->Draw(
                (int)(screenPos.x - 48),
                (int)(screenPos.y - 124),
                1.0f, 1.0f, 1.0f, "[Z] SHOP"
            );
        }
    }

    // ショップ画面描画
    if (m_is_shop_open) {
        CVector2D winSize(880, 560);
        // 画面の中央に配置
        CVector2D winPos(
            (SCREEN_WIDTH - winSize.x) / 2.0f,
            (SCREEN_HEIGHT - winSize.y) / 2.0f
        );

        
        // 背景と外枠
        Utility::DrawQuad(winPos, winSize,
            CVector4D(0.10f, 0.20f, 0.24f, 0.96f));

        // 外枠は落ち着いた金色
        Utility::DrawQuad(winPos, CVector2D(winSize.x, 4),
            CVector4D(0.85f, 0.68f, 0.35f, 1.0f));

        Utility::DrawQuad(winPos, CVector2D(4, winSize.y),
            CVector4D(0.85f, 0.68f, 0.35f, 1.0f));

        Utility::DrawQuad(
            CVector2D(winPos.x, winPos.y + winSize.y - 4),
            CVector2D(winSize.x, 4),
            CVector4D(0.85f, 0.68f, 0.35f, 1.0f));

        Utility::DrawQuad(
            CVector2D(winPos.x + winSize.x - 4, winPos.y),
            CVector2D(4, winSize.y),
            CVector4D(0.85f, 0.68f, 0.35f, 1.0f));

        if (FONT("MyFont36")) {
            FONT("MyFont36")->Draw((int)winPos.x + 340, (int)winPos.y + 45, 6.0f, 5.85f, 0.2f, "===　商人　===");
        }

        // プレイヤーを取得（所持金表示・購入可否判定で共通使用）
        Player* player = dynamic_cast<Player*>(Base::FindObject(eType_Player));

        // PLAYER枠
        CVector2D pBoxPos(winPos.x + 30, winPos.y + 190);
        CVector2D pBoxSize(180, 160);
        Utility::DrawQuad(pBoxPos, pBoxSize, CVector4D(0.1f, 0.14f, 0.22f, 0.85f));

        if (FONT("MyFont36")) {
           // FONT("MyFont")->Draw((int)pBoxPos.x + 35, (int)pBoxPos.y + 20, 0.7f, 0.9f, 1.0f, "[ PLAYER ]");

            if (player) {
                FONT("MyFont36")->Draw(
                    (int)pBoxPos.x + 38,
                    (int)pBoxPos.y + 95,
                    2.5f, 2.5f, 0.3f,
                    "瑪瑙: %dコ", player->GetMenou()
                );

                // 消費した瑪瑙（-Y）を上に浮かび上がらせてフェードアウト
                if (m_spend_timer > 0) {
                    float progress = 1.0f - (m_spend_timer / 60.0f);
                    float offsetY = progress * 30.0f;

                    float r = 1.0f + (0.10f - 1.0f) * progress;
                    float g = 0.20f + (0.14f - 0.20f) * progress;
                    float b = 0.20f + (0.22f - 0.20f) * progress;

                    FONT("MyFont36")->Draw(
                        (int)pBoxPos.x + 90,
                        (int)(pBoxPos.y + 70 - offsetY),
                        r, g, b,
                        "-%d", m_spend_amount
                    );
                }
            }
        }
        // プレイヤーのキャラ絵
        /*m_player_portrait.SetSize(128, 128);
        m_player_portrait.SetPos(pBoxPos.x + 26, pBoxPos.y + 75);
        m_player_portrait.Draw();*/

        // TRADER枠
        /*CVector2D tBoxPos(winPos.x + winSize.x - 210, winPos.y + 80);
        CVector2D tBoxSize(180, 360);
        Utility::DrawQuad(tBoxPos, tBoxSize, CVector4D(0.1f, 0.14f, 0.22f, 0.85f));*/

        /*if (FONT("MyFont")) {
            FONT("MyFont")->Draw((int)tBoxPos.x + 35, (int)tBoxPos.y + 20, 1.0f, 0.85f, 0.2f, "[ TRADER ]");
            FONT("MyFont")->Draw((int)tBoxPos.x + 25, (int)tBoxPos.y + 280, 0.8f, 0.8f, 0.8f, "Welcome!");
        }*/
        // 商人のキャラ絵
        /*m_trader_portrait.SetSize(128, 128);
        m_trader_portrait.SetPos(tBoxPos.x + 26, tBoxPos.y + 75);
        m_trader_portrait.Draw();*/

        // 商品枠（縦3×横2のグリッド描画：winPos基準で中央寄せ）
        float startX = winPos.x + 242.5f;
        float startY = winPos.y + 80.0f;
        float itemWidth = 190.0f;
        float itemHeight = 65.0f;
        float spacingX = 205.0f;
        float spacingY = 80.0f;

        for (int i = 0; i < ITEM_COUNT; ++i) {
            // 購入済みの弓矢は商品枠ごと描画しない
            if (i == 2 && m_yumiya_sold) {
                continue;
            }

            int col = i % 2;
            int row = i / 2;

            float boxX = startX + col * spacingX;
            float boxY = startY + row * spacingY;
            bool isSelected = (m_selected_item == i);

            CVector4D bgColor;
            CVector4D borderColor;

            if (isSelected) {
                bgColor = CVector4D(0.22f, 0.32f, 0.5f, 0.95f);
                borderColor = CVector4D(1.0f, 0.85f, 0.3f, 1.0f);
            }
            else {
                bgColor = CVector4D(0.12f, 0.15f, 0.22f, 0.85f);
                borderColor = CVector4D(0.35f, 0.4f, 0.5f, 0.8f);
            }

            // 枠を描画
            Utility::DrawQuad(CVector2D(boxX, boxY), CVector2D(itemWidth, itemHeight), bgColor);
            Utility::DrawQuad(CVector2D(boxX, boxY), CVector2D(itemWidth, 2), borderColor);
            Utility::DrawQuad(CVector2D(boxX, boxY), CVector2D(2, itemHeight), borderColor);
            Utility::DrawQuad(CVector2D(boxX, boxY + itemHeight - 2), CVector2D(itemWidth, 2), borderColor);
            Utility::DrawQuad(CVector2D(boxX + itemWidth - 2, boxY), CVector2D(2, itemHeight), borderColor);

            // テキストを描画
            if (FONT("MyFont")) {
                FONT("MyFont")->Draw((int)boxX + 10, (int)boxY + 12, 0.85f, 1.0f, 1.0f, g_shopItems[i].name);

                bool canBuy = (player && player->GetMenou() >= g_shopItems[i].price);
                if (canBuy) {
                    FONT("MyFont")->Draw((int)boxX + 10, (int)boxY + 40,
                        0.85f, 0.85f, 0.2f,
                        "瑪瑙 %d コ", g_shopItems[i].price);
                }
                else {
                    FONT("MyFont")->Draw((int)boxX + 10, (int)boxY + 40,
                        1.0f, 0.2f, 0.2f,
                        "瑪瑙 %d コ", g_shopItems[i].price);
                }
            }
        }

        // ショップのアイテム画像（商品枠に連動して配置）
        for (int i = 5; i < 8; i++) {
            int idx = i - 5; // 0:Water, 1:薬, 2:弓矢
            if (idx == 2 && m_yumiya_sold) continue;

            int col = idx % 2;
            int row = idx / 2;
            float boxX = startX + col * spacingX;
            float boxY = startY + row * spacingY;

            m_item_img[i].SetSize(64, 64);
            m_item_img[i].SetPos(boxX + 125.0f, boxY);
            m_item_img[i].Draw();
        }

        // 画面下部の説明文ウィンドウ
        CVector2D descPos(winPos.x + 30, winPos.y + 455);
        CVector2D descSize(winSize.x - 60, 85);

        Utility::DrawQuad(descPos, descSize, CVector4D(0.1f, 0.14f, 0.22f, 0.85f));
        Utility::DrawQuad(descPos, CVector2D(descSize.x, 2), CVector4D(0.35f, 0.4f, 0.5f, 0.8f));
        Utility::DrawQuad(CVector2D(descPos.x, descPos.y + descSize.y - 2), CVector2D(descSize.x, 2), CVector4D(0.35f, 0.4f, 0.5f, 0.8f));
        Utility::DrawQuad(descPos, CVector2D(2, descSize.y), CVector4D(0.35f, 0.4f, 0.5f, 0.8f));
        Utility::DrawQuad(CVector2D(descPos.x + descSize.x - 2, descPos.y), CVector2D(2, descSize.y), CVector4D(0.35f, 0.4f, 0.5f, 0.8f));

        // アイテムに触れているときだけ説明文を表示
        if (m_selected_item != -1 && FONT("MyFont")) {
            const char* descText = "";
            switch (m_selected_item) {
            case 0: descText = "亡霊に浴びせると成仏させることが出来る水"; break;
            case 1: descText = "HPを20回復できる"; break;
            case 2: descText = "人間相手に大ダメージを与える(矢の数は無限)"; break;
            }

            FONT("MyFont")->Draw(
                (int)descPos.x + 20,
                (int)descPos.y + 30,
                1.0f, 1.0f, 1.0f,
                "%s", descText
            );
        }
    }
}


void Trader::OpenShop()
{
    m_is_shop_open = true;
}


void Trader::Collision(Base* b)
{
}