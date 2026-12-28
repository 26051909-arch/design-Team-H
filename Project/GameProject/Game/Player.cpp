#include "Player.h"
#include "Field.h"
#include "Trader.h"
#include"PSlash.h"
#include"Born.h"
#include"Hair.h"
#include"Blood.h"
#include"Inventory.h"
#include"Splash.h"
#include"Arow.h"
#include"Geninn.h"
#include "PGuard.h"
#include"Talk.h"
#include"Trader.h"





Player::Player(const CVector2D& pos, int direction) : Base(eType_Player)
{
    m_max_hp = 100; // ★ 最大HPを100に設定
    m_hp = m_max_hp; // 初期HPを最大値に

    m_max_stamina = 100.0f;      // 最大スタミナを100に設定
    m_stamina = m_max_stamina;   // 最初は満タン

    m_is_tired = false;
    m_pos_old = m_pos;
    m_is_ground = true;
    m_rect = CRect(-38, -60, 38, 0);
    m_img = COPY_RESOURCE("Player", CImage);
    //座標設定
    m_pos_old = m_pos = pos;
    //サイズ設定
    m_img.SetSize(96, 96);
    //中心位置設定
    m_img.SetCenter(48, 94);



    //体力の初期化(最大100)
    m_hp = 100.0f;
    //通常状態へ
    m_state = eState_Idle;
    //向きの初期化
    m_direction = direction;

    m_damageDirection = eDirection_Mae;

    //反転フラグの初期化
    m_flip = (m_direction == eDirection_Right);

    m_endingRoute = eEnding_None;

    //髪の数
    m_hair_count = 0;
    //メノウの数
    m_menou_count = 0;

    m_arrow_cooldown = 0;

    m_invincibleTimer = 0;

    //ステージ別会話シーンの初期化
    m_stage2TalkPlayed = false;
    m_stage3TalkPlayed = false;
    m_stage4TalkPlayed = false;
    m_stage999TalkPlayed = false;


    //商人と会話したことあるか
    m_traderTalkPlayed = false;

    //メノウとったかの確認
    m_menou_get = false;

    //髪の毛をとったかの確認
    m_hair_get = false;

    //ガードフラグ
    gird_flag = false;

    m_anim = -1;

    //向きに応じたアニメーション設定
    switch (m_direction)
    {
    case eDirection_Mae:
        m_img.ChangeAnimation(eAnimIdleMae);
        break;

    case eDirection_Ushiro:
        m_img.ChangeAnimation(eAnimIdleUshiro);
        break;

    case eDirection_Left:
    case eDirection_Right:
        m_img.ChangeAnimation(eAnimIdleYoko);
        break;
    }



    std::vector<TalkData> talkList =
    {
        { eSpeaker_Player, "どのくらい寝てたんだろう" },
        { eSpeaker_Player, "……" },
        { eSpeaker_Player, "私はこれからどうやって生きていけばいいんでしょうか？" },
       
    };

    new Talk(talkList);

}

void Player::StateIdle()
{
    //歩き・走りの移動速度
    float walk_speed = 4.5f;
    const float run_speed = 9.0f;






    //Spaceを押している間は走る（★「&& !m_is_tired」を追加！古いほうは消す）
    bool run_flag = HOLD(CInput::eButton5) && !m_is_tired;







    // ★ この行を残す！（run_flag によって移動速度を決める）
    float move_speed = run_flag ? run_speed : walk_speed;

    //移動量
    float move_x = 0.0f;
    float move_y = 0.0f;

    //移動フラグ
    bool move_flag = false;


    //右移動
    if (HOLD(CInput::eRight))
        move_x += 1.0f;


    //左移動
    if (HOLD(CInput::eLeft))
        move_x -= 1.0f;

    //上移動
    if (HOLD(CInput::eUp))
        move_y -= 1.0f;

    //下移動
    if (HOLD(CInput::eDown))
        move_y += 1.0f;


    //移動しているか確認
    move_flag = (move_x != 0.0f || move_y != 0.0f);

    if (move_flag)
    {
        //斜め移動の速度調整
        if (move_x != 0.0f && move_y != 0.0f)
        {
            move_x *= 0.7071f;
            move_y *= 0.7071f;
        }


        //座標更新
        m_pos.x += move_x * move_speed;
        m_pos.y += move_y * move_speed;

        //向きの変更
        if (move_y < 0)
            m_direction = eDirection_Ushiro;
        else if (move_y > 0)
            m_direction = eDirection_Mae;
        else if (move_x < 0)
            m_direction = eDirection_Left;
        else if (move_x > 0)
            m_direction = eDirection_Right;

        //反転フラグ
        m_flip = (m_direction == eDirection_Right);

    }

    //アニメーションの選択
    int anim = -1;

    if (move_flag)
    {
        switch (m_direction)
        {
        case eDirection_Mae:
            anim = run_flag ? eAnimRunMae : eAnimWarkMae;
            break;

        case eDirection_Ushiro:
            anim = run_flag ? eAnimRunUshiro : eAnimWarkUshiro;
            break;

        case eDirection_Left:
        case eDirection_Right:
            anim = run_flag ? eAnimRunYoko : eAnimWarkYoko;
            break;
        }
    }
    else
    {
        switch (m_direction)
        {
        case eDirection_Mae:
            anim = eAnimIdleMae;
            break;

        case eDirection_Ushiro:
            anim = eAnimIdleUshiro;
            break;

        case eDirection_Left:
        case eDirection_Right:
            anim = eAnimIdleYoko;
            break;
        }
    }

    if (anim != -1)
        SetPlayerAnimation(anim);

    //攻撃
    if (PUSH(CInput::eMouseL)) {
        // 斬撃生成フラグをリセット
        m_slash_created = false;

        //攻撃状態へ移行
        m_state = eState_Attack;
    }


    //防御
    if (PUSH(CInput::eMouseR)) {

       
        PGuard* guard = dynamic_cast<PGuard*>(Base::FindObject(eType_PGuard));

        if (guard == nullptr)
        {
            guard = new PGuard(m_pos, m_direction);
        }

        // 現在のプレイヤーの位置と向きを反映
        guard->SetGuardPosition(m_pos, m_direction);

        // 表示する
        guard->SetVisible(true);
        

        //防御状態へ移行
        m_state = eState_Gard;
    }

}



void Player::StateAttack()
{
    // Inventoryを取得
    Inventory* inventory = nullptr;

    for (auto& b : Base::FindObjects(eType_UI))
    {
        inventory = dynamic_cast<Inventory*>(b);

        if (inventory != nullptr)
            break;
    }

    // Inventoryが見つからない場合
    if (inventory == nullptr)
    {
        m_state = eState_Idle;
        return;
    }

    // 現在装備しているアイテム
    int equippedItem = inventory->GetEquippedItem();

   
    // --------------------------------
// 弓矢の場合
// --------------------------------
    if (equippedItem == Inventory::eItem_Yumiya)
    {

        // クールタイム中なら矢を撃たずに戻る
        if (m_arrow_cooldown > 0)
        {
            m_state = eState_Idle;
            return;
        }


        // プレイヤーの向きに合わせた矢の生成方向
        int direction = Arow::eDirection_Mae;

        // 矢の生成位置
        CVector2D arrowPos = m_pos;

        switch (m_direction)
        {
        case eDirection_Mae:
            direction = Arow::eDirection_Mae;
            arrowPos.y += 40.0f;
            break;

        case eDirection_Ushiro:
            direction = Arow::eDirection_Ushiro;
            arrowPos.y -= 80.0f;
            break;

        case eDirection_Left:
            direction = Arow::eDirection_Left;
            arrowPos.x -= 40.0f;
            arrowPos.y -= 20.0f;

            break;

        case eDirection_Right:
            direction = Arow::eDirection_Right;
            arrowPos.x += 40.0f;
            arrowPos.y -= 20.0f;

            break;
        }

        // 矢を生成
        new Arow(arrowPos, direction);

        // 0.6秒のクールタイムを設定（60FPS × 0.6秒）
        m_arrow_cooldown = 36;


        // 通常状態へ戻す
        m_state = eState_Idle;

        return;
    }

    // --------------------------------
    // ハサミ・清めた水の攻撃
    // --------------------------------

    int anim = -1;

    // 向きに応じた攻撃アニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimAttackMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimAttackUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimAttackYoko;
        break;
    }

    // 攻撃アニメーションの開始
    if (m_anim != anim && anim != -1)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);
    }

    // --------------------------------
    // 真ん中のコマで攻撃を生成
    // --------------------------------
    if (!m_slash_created &&
        m_img.GetIndex() == 1 &&
        m_img.GetCount() == 0)
    {
        // 清めた水の場合
        if (equippedItem == Inventory::eItem_Water)
        {
            // 所持数がある場合だけ攻撃
            if (inventory->GetItemCount(Inventory::eItem_Water) > 0)
            {
                // Splashを生成
                new Splash(m_pos, m_direction);

                // 清めた水を1個消費
                inventory->AddItem(Inventory::eItem_Water, -1);

                // 0個になったらハサミに戻す
                if (inventory->GetItemCount(Inventory::eItem_Water) <= 0)
                {
                    inventory->SetEquippedItem(Inventory::eItem_Hasami);
                }
            }
            else
            {
                // 水がなければハサミに戻す
                inventory->SetEquippedItem(Inventory::eItem_Hasami);
            }
        }
        // ハサミの場合
        else if (equippedItem == Inventory::eItem_Hasami)
        {
            int direction = PSlash::eDirection_Mae;

            switch (m_direction)
            {
            case eDirection_Mae:
                direction = PSlash::eDirection_Mae;
                break;

            case eDirection_Ushiro:
                direction = PSlash::eDirection_Ushiro;
                break;

            case eDirection_Left:
                direction = PSlash::eDirection_Left;
                break;

            case eDirection_Right:
                direction = PSlash::eDirection_Right;
                break;
            }

            new PSlash(m_pos, direction);
        }

        m_slash_created = true;
    }

    // アニメーションが終了したら通常状態へ
    if (m_img.CheckAnimationEnd())
    {
        m_state = eState_Idle;
    }
}




void Player::StateGard()
{
    //右クリックを離したら通常状態へ戻る
    if (!HOLD(CInput::eMouseR))
    {

        PGuard* guard = dynamic_cast<PGuard*>(Base::FindObject(eType_PGuard));

        if (guard != nullptr)
        {
            guard->SetVisible(false);
        }

        gird_flag = false;

        m_state = eState_Idle;
        return;
    }


    int anim = -1;

    //向きに応じた防御アニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimGardMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimGardUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimGardYoko;
        break;
    }

    //アニメーション変更
    if (anim != -1)
        SetPlayerAnimation(anim);

    gird_flag = true;

}


void Player::StateDamage()
{

    // PGuardを非表示にする
    PGuard* guard = dynamic_cast<PGuard*>(Base::FindObject(eType_PGuard));

    if (guard != nullptr)
        guard->SetVisible(false);

    gird_flag = false;


    int anim = -1;

    //向きに応じたダメージアニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimDamageMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimDamageUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimDamageYoko;
        break;
    }


    //攻撃アニメーションの開始
    if (m_anim != anim && anim != -1)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);

        // Slashから受けたダメージならBloodを生成
        if (m_damageType == eDamageType_DSlash)
        {
            new Blood(m_pos, m_direction);
        }
        else if (m_damageType == eDamageType_GNormalSlash)
        {
            new Blood(m_pos, m_direction);
        }
        else if (m_damageType == eDamageType_GTobuSlash)
        {
            new Blood(m_pos, m_direction);
        }
        else if (m_damageType == eDamageType_GRotateSlash)
        {
            new Blood(m_pos, m_direction);
        }
    }

    // アニメーションが終了したら状態を切り替える
    if (m_img.CheckAnimationEnd())
    {
        // 右クリックを押し続けていたらガード状態へ
        if (PUSH(CInput::eMouseR))
        {
            
            m_state = eState_Gard;
        }
        else
        {

            // 押していなければアイドル状態へ
            m_state = eState_Idle;
        }
    }

}


void Player::StateDown()
{

    int anim = -1;

    //向きに応じた死亡アニメーション
    switch (m_direction)
    {
    case eDirection_Mae:
        anim = eAnimDeathMae;
        break;

    case eDirection_Ushiro:
        anim = eAnimDeathUshiro;
        break;

    case eDirection_Left:
    case eDirection_Right:
        anim = eAnimDeathYoko;
        break;
    }


    //死亡アニメーションの開始
    if (m_anim != anim && anim != -1)
    {
        m_anim = anim;
        m_img.ChangeAnimation(anim, false);
    }


    //アニメーション終了確認
    if (m_img.CheckAnimationEnd()) {
        // ステージ999以外で死亡した場合は復活
        if (g_currentStage != 999)
        {

            // ステージ5以外で倒されたか確認
            bool needTalk = (g_currentStage != 5);


            // ステージ5に移動
            g_currentStage = 5;

            // プレイヤーの復活位置
            m_pos = CVector2D(960, 340);
            m_pos_old = m_pos;

            // HPを全回復
            m_hp = m_max_hp;

            // 移動ベクトルをリセット
            m_vec = CVector2D(0, 0);

            // 通常状態に戻す
            m_state = eState_Idle;

            // アニメーションを初期化
            m_anim = -1;

            // ステージ5以外で倒された場合の会話
            if (needTalk)
            {
                std::vector<TalkData> talkList = {
                   { eSpeaker_Player, "ん…。" },
                   { eSpeaker_Trader, "目が覚めましたか？\nメノウを探していたらあなたが倒れているのを見つけたん\nです。" },
                   { eSpeaker_Player, "…助けてくれてありがとう。" },

                  

                };

                new Talk(talkList, ePartner_Trader, false);
            }
        }
        else
        {
            Geninn* geninn = dynamic_cast<Geninn*>(
                Base::FindObject(eType_Geninn)
                );

            if (geninn != nullptr)
            {
                geninn->SetPlayerDefeat();
            }

           // SetKill();
        }
    }
}



void Player::Update()
{

    // 会話中はプレイヤーの操作を停止
    if (Base::FindObject(eType_Talk) != nullptr) {
        return;
    }



    // ショップが開いている間は操作・移動をストップする
    Trader* trader = dynamic_cast<Trader*>(Base::FindObject(eType_Trader));
    if (trader && trader->IsShopOpen()) {
        return; // ショップが開いていたらここで更新処理を抜ける（動けない）
    }


    // 無敵時間を減らす
    if (m_invincibleTimer > 0)
    {
        m_invincibleTimer--;
    }


    // --------------------------------------------------
   // ★ スタミナの消費と回復処理（立ち止まり時は回復スピードUP）
   // --------------------------------------------------
   // 1. まず「移動キーのどれかを押しているか」を判定
    bool isMoving = (HOLD(CInput::eLeft) || HOLD(CInput::eRight) || HOLD(CInput::eUp) || HOLD(CInput::eDown));

    // 2. Button5を押しながら移動していて、息切れ中でなければ「走り」
    bool isRunning = (HOLD(CInput::eButton5) && isMoving && !m_is_tired);

    if (isRunning) {
        // 走っているときはスタミナを減らす
        m_stamina -= 0.33f;
        if (m_stamina <= 0.0f) {
            m_stamina = 0.0f;
            m_is_tired = true; // 息切れ状態にする
        }
    }
    else {
        // ★ 走っていないときの回復量を変える！
        if (!isMoving) {
            // 立ち止まっているときは「早く」回復（例：0.4f）
            m_stamina += 0.4f;
        }
        else {
            // 歩いているときは「ゆっくり」回復（今まで通り 0.15f）
            m_stamina += 0.15f;
        }

        if (m_stamina >= m_max_stamina) {
            m_stamina = m_max_stamina;
        }

        // スタミナが最大まで回復したら息切れ解除
        if (m_is_tired && m_stamina >= 70) {
            m_is_tired = false;
        }
    }

    // 持ち物一覧が開いている間は操作をストップする
    for (auto& b : Base::FindObjects(eType_UI)) {
        if (Inventory* inv = dynamic_cast<Inventory*>(b)) {
            if (inv->IsOpen()) return;
        }
    }


    m_pos_old = m_pos;

    // (Debug用)
    if (PUSH(CInput::eShift)) { 
        g_currentStage =12;
        // ステージ右の真ん中の上の部屋にプレイヤー出現位置に移動
        m_pos = CVector2D(9.75 * MAP_TIP_SIZE, 4 * MAP_TIP_SIZE);
        m_pos_old = m_pos;

    }


    // 弓矢のクールタイムを減らす
    if (m_arrow_cooldown > 0)
    {
        m_arrow_cooldown--;
    }

       
    m_pos_old = m_pos;

    switch (m_state)
    {
    case eState_Idle:
        StateIdle();
        break;

    case eState_Attack:
        StateAttack();
        break;

    case eState_Gard:
        StateGard();
        break;

    case eState_Damage:
        StateDamage();
        break;

    case eState_Death:
        StateDown();
        break;
    }


    //アニメーション更新
    m_img.UpdateAnimation();


    // 商人との距離によって当たり判定を変更
    if (g_currentStage == 5) {
        bool nearTrader = false;

        for (auto b : Base::FindObjects(eType_Trader)) {
            float distanceX = abs(m_pos.x - b->m_pos.x);
            float distanceY = abs(m_pos.y - b->m_pos.y);

            if (distanceX < 150.0f && distanceY < 250.0f) {
                nearTrader = true;
                break;
            }
        }

        if (nearTrader) {
            m_rect = CRect(-38, -85, 38, 0);
        }
        else {
            m_rect = CRect(-38, -60, 38, 0);
        }
    }
    else {
        m_rect = CRect(-28, -60, 32, 0);
    }

}




void Player::Draw()
{
    m_img.SetPos(m_pos);
    m_img.SetFlipH(m_flip);

    m_img.Draw();
    
    //DrawRect();

    
     // --------------------------------------------------
    // ★ 黒い壁の上でもくっきり見えるHPバー設定
    // --------------------------------------------------
    CVector2D hpPos(50.0f, 20.0f);   // 位置
    CVector2D hpSize(400.0f, 11.0f); // サイズ

    // 1. HPの割合（0.0f 〜 1.0f）を計算
    float hpRate = (float)m_hp / 100.0f;
    if (hpRate < 0.0f) hpRate = 0.0f;
    if (hpRate > 1.0f) hpRate = 1.0f;

    // 2. HP残量に応じたバーの色
    CVector4D barColor;
    if (hpRate > 0.5f) {
        barColor = CVector4D(0.2f, 0.85f, 0.2f, 1.0f);  // 緑
    }
    else if (hpRate > 0.25f) {
        barColor = CVector4D(0.95f, 0.8f, 0.1f, 1.0f);  // 黄
    }
    else {
        barColor = CVector4D(0.9f, 0.15f, 0.15f, 1.0f);  // 赤
    }

    // ★ 3. 外枠（くっきり見える「白枠」＆太さを4pxに拡大！）
    Utility::DrawQuad(hpPos - CVector2D(4, 4), hpSize + CVector2D(8, 8), CVector4D(1.0f, 1.0f, 1.0f, 1.0f));

    // ★ 4. 下地背景（黒壁と同化しないよう「濃いネイビー」か「ダークグレー」にする）
    Utility::DrawQuad(hpPos, hpSize, CVector4D(0.15f, 0.15f, 0.25f, 1.0f));

    // 5. 残りHPバー描画
    if (hpRate > 0.0f) {
        CVector2D currentHpSize(hpSize.x * hpRate, hpSize.y);
        Utility::DrawQuad(hpPos, currentHpSize, barColor);
    }

    // 6. テキスト描画
    if (FONT_T()) {
        int textY = (int)hpPos.y + 13;

        // 左の「HP」
        int leftTextX = (int)(hpPos.x - 35.0f);
        FONT_T()->Draw(leftTextX, textY, 1.0f, 1.0f, 1.0f, "HP");

        // 右の数字「100」
        int rightTextX = (int)(hpPos.x + hpSize.x + 8.0f);
        FONT_T()->Draw(rightTextX, textY, 1.0f, 1.0f, 1.0f, "%d", m_hp);
    }

    // --------------------------------------------------
  // ★ 画面左上のスタミナゲージ描画（HPバーのサイズ感に揃えた版）
  // --------------------------------------------------
    CVector2D stPos(50.0f, 45.0f);   // HPバー(Y:20)のすぐ下 (Y:45)
    CVector2D stSize(400.0f, 11.0f); // HPバーと同じ幅400・高さ11

    // 1. スタミナの割合（0.0f 〜 1.0f）を計算
    float stRate = m_stamina / m_max_stamina;
    if (stRate < 0.0f) stRate = 0.0f;
    if (stRate > 1.0f) stRate = 1.0f;

    // 2. バーの色（水色／ピンチ時はオレンジ）
    CVector4D stColor;
    if (stRate > 0.25f) {
        stColor = CVector4D(0.1f, 0.75f, 0.95f, 1.0f); // 水色
    }
    else {
        stColor = CVector4D(0.95f, 0.5f, 0.1f, 1.0f);  // オレンジ
    }

    // 3. 外枠（白枠）
    Utility::DrawQuad(stPos - CVector2D(4, 4), stSize + CVector2D(8, 8), CVector4D(1.0f, 1.0f, 1.0f, 1.0f));

    // 4. 下地背景（濃いネイビー）
    Utility::DrawQuad(stPos, stSize, CVector4D(0.15f, 0.15f, 0.25f, 1.0f));

    // 5. 残りスタミナバー描画
    if (stRate > 0.0f) {
        CVector2D currentStSize(stSize.x * stRate, stSize.y);
        Utility::DrawQuad(stPos, currentStSize, stColor);
    }

    // 6. テキスト描画（左に「ST」、右に数値）
    if (FONT_T()) {
        int textY = (int)stPos.y + 13; // HPバーと同じ高さ調整 (+13)

        // 左の「ST」
        int leftTextX = (int)(stPos.x - 35.0f);
        FONT_T()->Draw(leftTextX, textY, 1.0f, 1.0f, 1.0f, "ST");

        // 右の数値
        int rightTextX = (int)(stPos.x + stSize.x + 8.0f);
        FONT_T()->Draw(rightTextX, textY, 1.0f, 1.0f, 1.0f, "%d", (int)m_stamina);
    }

}     // Player::Draw 関数の終わり


void Player::TakeDamage(float damage, int type, int direction)
{
    // すでに死亡していたら何もしない
    if (m_state == eState_Death)
        return;

    // 無敵時間中ならダメージを受けない
    if (m_invincibleTimer > 0)
        return;

    // ガード中ならガード判定
    if (m_state == eState_Gard)
    {
        bool guardSuccess = false;

        switch (m_direction)
        {
        case eDirection_Mae:
            guardSuccess = (direction == eDirection_Ushiro);
            break;

        case eDirection_Ushiro:
            guardSuccess = (direction == eDirection_Mae);
            break;

        case eDirection_Left:
            guardSuccess = (direction == eDirection_Right);
            break;

        case eDirection_Right:
            guardSuccess = (direction == eDirection_Left);
            break;
        }

        // ガード成功
        if (guardSuccess)
        {
            if (type == eDamageType_Fire)
            {
                m_hp = max(m_hp - 5, 0);
                new Blood(m_pos, m_direction);
            }
            else if (type == eDamageType_DSlash)
            {
                m_hp = max(m_hp - 1, 0);
                new Blood(m_pos, m_direction);
            }
            else if (type == eDamageType_GNormalSlash)
            {
                m_hp = max(m_hp - 2, 0);
                new Blood(m_pos, m_direction);
            }
            else if (type == eDamageType_GTobuSlash)
            {
                m_hp = max(m_hp - 2, 0);
                new Blood(m_pos, m_direction);
            }

            if (m_hp <= 0)
                m_state = eState_Death;

            return;
        }
    }

    // 通常ダメージ
    m_hp = max(m_hp - damage, 0);

    // ダメージの種類を保存
    m_damageType = (eDamageType)type;

    // 攻撃方向を保存
    m_damageDirection = direction;

    // 無敵時間を設定（0.6秒）
    m_invincibleTimer = 35;

    // HPが0になったら死亡
    if (m_hp <= 0)
        m_state = eState_Death;
    else
        m_state = eState_Damage;
}


// HP回復処理
bool Player::Heal(float amount)
{
    // HPが0以下、または満タンなら回復しない
    if (m_hp <= 0 || m_hp >= m_max_hp) {
        return false;
    }

    // HPを回復
    m_hp += amount;

    // 最大HPを超えないようにする
    if (m_hp > m_max_hp) {
        m_hp = m_max_hp;
    }

    return true;
}



void Player::Collision(Base* b) {
    switch (b->m_type) {
    case eType_Field:
        if (Field* f = dynamic_cast<Field*>(b)) {

            //  足元 体の中央付近のマップチップ番号を取得
            //int tip = f->GetTip(m_pos + CVector2D(0, -32));

            int tip = f->GetTip(m_pos + CVector2D(0, -10));

            // 左右の少しずれた位置も確認
            int tipLeft = f->GetTip(m_pos + CVector2D(-25, -10));
            int tipRight = f->GetTip(m_pos + CVector2D(25, -10));

            // どれか1つでもドアに触れていればワープ
            if (tipLeft == 7 || tipLeft == 8 || tipLeft == 9 || tipLeft == 10)
                tip = tipLeft;

            if (tipRight == 7 || tipRight == 8 || tipRight == 9 || tipRight == 10)
                tip = tipRight;

            // ワープ処理用の共通関数（C2360エラー回避のため switch の前で定義）
            auto Warp = [&](int nextStage, float tileX, float tileY) {





                    // ★ ステージ12に入ったら通常BGMを停止
                    if (nextStage == 12 && g_currentStage != 12) {
                        SOUND("BGM")->Stop();
                    }

  
                    
                    //★ ステージ999に入ったらボスBGMを再生
                    else if (nextStage == 999 && g_currentStage != 999) {
                        SOUND("BGM")->Stop();         // 念のため通常BGMを止める
                        SOUND("BossBGM")->Play(true); // ボスBGMをループ再生
                    }



                    // ★ ステージ12から出たとき（999以外に戻ったとき）は通常BGMを再開
                    else if (g_currentStage == 12 && nextStage != 12) {
                        SOUND("BGM")->Play(true);
                    }


                g_currentStage = nextStage;
                m_pos = CVector2D(tileX * MAP_TIP_SIZE, tileY * MAP_TIP_SIZE);
                m_pos_old = m_pos;
                };

            //  現在のステージごとに整理！
            switch (g_currentStage) {

                // --------------------------------------------------
                // ステージ 1
                // --------------------------------------------------
            case 1:
                if (tip == 7) {
                    Warp(2, 9.5f, 10.0f); // 2へ（下ドア前）

                    // ステージ2に初めて入ったときだけ会話を再生
                    if (!m_stage2TalkPlayed) {
                        std::vector<TalkData> talkList = {
                            { eSpeaker_Player, "？" },
                            { eSpeaker_Player, "何だろ…あれ" },
                          //  { eSpeaker_Player, "とにかく、先へ進んでみるか。" },
                        };

                        new Talk(talkList, ePartner_None);

                        m_stage2TalkPlayed = true;
                    }
                }

                break;

                // --------------------------------------------------
                // ステージ 2
                // --------------------------------------------------
            case 2:
                if (tip == 8) Warp(1, 10.5f, 2.5f); // 1へ（上ドア前）
                if (tip == 7) {
                    Warp(3, 9.5f, 11.0f); // 3へ（下ドア前）

                    // ステージ3に初めて入ったときだけ会話を再生
                    if (!m_stage3TalkPlayed) {
                        std::vector<TalkData> talkList = {
                            { eSpeaker_Player, "あの人、浮いてる？" },
                            { eSpeaker_Player, "不気味…気づかれないようにしよ" },

                        };

                        new Talk(talkList, ePartner_None);

                        m_stage3TalkPlayed = true;
                    }

                }
                break;

                // --------------------------------------------------
                // ステージ 3
                // --------------------------------------------------
            case 3:
                if (tip == 8)  Warp(2, 9.5f, 2.5f);  // 2へ（上ドア前）
                if (tip == 10) {
                    Warp(4, 13.0f, 6.9f); // 4へ（右端）


                    // ステージ4に初めて入ったときだけ会話を再生
                    if (!m_stage4TalkPlayed) {
                        std::vector<TalkData> talkList = {
                            { eSpeaker_Player, "…！" },
                            { eSpeaker_Player, "追剥がいる" },
                            { eSpeaker_Player, "見つかると危険かも" },


                        };

                        new Talk(talkList, ePartner_None);

                        m_stage4TalkPlayed = true;
                    }

                }
                break;

                // --------------------------------------------------
                // ステージ 4
                // --------------------------------------------------
            case 4:
                if (tip == 9) Warp(3, 1.5f, 2.92f); // 3へ（左ドア前）
                if (tip == 7) {
                    Warp(5, 9.5f, 11.0f);  // 5へ

                    // ステージ5に初めて入ったときだけ会話を再生
                    if (!m_stage5TalkPlayed) {
                        std::vector<TalkData> talkList = {
                            { eSpeaker_Player, "そういえば、私が上ってきた梯子はどこだっけ…" },
                            { eSpeaker_Player, "…？\n誰かいる。" },


                        };

                        new Talk(talkList, ePartner_None);

                        m_stage5TalkPlayed = true;
                    }
                }

                break;

                // --------------------------------------------------
                // ステージ 5（商人）
                // --------------------------------------------------
            case 5:
                if (tip == 8)  Warp(4, 7.5f, 2.0f);   // 4へ（上ドア前）
                if (tip == 9)  Warp(26, 1.5f, 6.9f);  // 26へ（右ルート）
                if (tip == 10) Warp(16, 19.5f, 9.8f); // 16へ（左ルート）
                break;

                // --------------------------------------------------
                // ステージ 16（左ルート 1段目・内側）
                // --------------------------------------------------
            case 16:
                if (tip == 9)  Warp(5, 2.0f, 2.95f);  // 右ドア  商人(ステージ5)へ戻る
                if (tip == 7)  Warp(19, 3.5f, 10.5f); // 上ドア  ステージ19へ
                if (tip == 10) Warp(17, 19.4f, 6.8f); // 左ドア  ステージ17へ
                break;

                // --------------------------------------------------
                // ステージ 26（右ルート 1段目・内側）
                // --------------------------------------------------
            case 26:
                if (tip == 10) Warp(5, 19.5f, 2.95f); // 左ドア  商人(ステージ5)へ戻る
                if (tip == 7)  Warp(29, 6.5f, 11.0f); // 上ドア  ステージ29へ
                if (tip == 9)  Warp(27, 1.4f, 6.9f); // 右ドア  ステージ27へ
                break;

                // --------------------------------------------------
                // ステージ 17（左ルート）
                // ドア: 7(上), 9(右), 10(左)
                // --------------------------------------------------
            case 17:
                if (tip == 7)  Warp(110, 7.5f, 11.0f);  // 上ドア → ステージ110へ
                if (tip == 9)  Warp(16, 1.4f, 4.7f);   // 右ドア → ステージ16へ戻る
                if (tip == 10) Warp(18, 19.5f, 6.8f);  // 左ドア → ステージ18へ
                break;

                // --------------------------------------------------
                // ステージ 27（右ルート　１段目・真ん中）
                // ドア: 7(上), 9(右), 10(左)
                // --------------------------------------------------
            case 27:
                if (tip == 7)  Warp(210, 7.5f,11.0f);  // 上ドア → ステージ210へ
                if (tip == 9)  Warp(28, 1.5f, 6.9f);   // 右ドア → ステージ28へ
                if (tip == 10) Warp(26, 19.5f, 4.9f);  // 左ドア → ステージ26へ戻る
                break;

                // --------------------------------------------------
                // ステージ 18（左ルート 1段目）
                // ドア: 7(上), 9(右)
                // --------------------------------------------------
            case 18:
                if (tip == 7) Warp(111, 7.5f, 11.0f); // 上ドア → ステージ111へ
                if (tip == 9) Warp(17, 1.8f, 3.9f);  // 右ドア → ステージ17へ戻る
                break;

                // --------------------------------------------------
                // ステージ 28（右ルート １段目・奥）
                // ドア: 7(上), 10(左)
                // --------------------------------------------------
            case 28:
                if (tip == 7)  Warp(211, 7.5f, 11.0f); // 上ドア → ステージ211へ
                if (tip == 10) Warp(27, 19.5f, 4.9f); // 左ドア → ステージ27へ戻る
                break;

                // --------------------------------------------------
                // ステージ 19（左ルート 2段目）
                // ドア: 8(下), 10(左)
                // --------------------------------------------------
            case 19:
                if (tip == 8)  Warp(16, 9.5f, 1.9f);   // 下ドア → ステージ16へ戻る
                if (tip == 10) Warp(110, 19.5f, 4.8f); // 左ドア → ステージ110へ
                break;

                // --------------------------------------------------
                // ステージ 29（右ルート 2段目）
                // ドア: 8(下), 9(右)
                // --------------------------------------------------
            case 29:
                if (tip == 8) Warp(26, 2.5f, 1.8f);    // 下ドア → ステージ26へ戻る
                if (tip == 9) Warp(210, 1.3f, 5.8f);  // 右ドア → ステージ210へ
                break;

                // --------------------------------------------------
                // ステージ 110（左ルート 2段目）
                // ドア: 8(下), 9(右), 10(左)
                // --------------------------------------------------
            case 110:
                if (tip == 8)  Warp(17, 6.5f, 1.7f);    // 下ドア → ステージ17へ
                if (tip == 9)  Warp(19, 1.5f, 4.7f);    // 右ドア → ステージ19へ戻る
                if (tip == 10) Warp(111,19.5f, 4.8f);  // 左ドア → ステージ111へ
                break;

                // --------------------------------------------------
                // ステージ 210（右ルート ２段目・真ん中）
                // ドア: 8(下), 9(右), 10(左)
                // --------------------------------------------------
            case 210:
                if (tip == 7){  Warp(12, 15.5f, 8.8f);  // 上ドア → 合流地点(12)へ

                std::vector<TalkData> talkList = {
                      { eSpeaker_Player, "あの奥に下に降りる梯子があったはず。" },
                      { eSpeaker_Player, "ちゃんと準備してから進もう。" },
                };

                new Talk(talkList, ePartner_None);
                }

                if (tip == 8)  Warp(27, 13.5f, 2.0f);    // 下ドア → ステージ27へ
                if (tip == 9)  Warp(211, 1.6f, 3.9f);   // 右ドア → ステージ211へ
                if (tip == 10) Warp(29, 19.5f, 5.8f);   // 左ドア → ステージ29へ戻る
                break;

                // --------------------------------------------------
                // ステージ 111（左ルート 2段目一番奥）
                // ドア: 7(上), 8(下), 9(右)
                // --------------------------------------------------
            case 111:
                if (tip == 7) {
                    Warp(12, 5.5f, 8.8f);   // 上ドア → 合流地点(12)へ

                        std::vector<TalkData> talkList = {
                            { eSpeaker_Player, "あの奥に下に降りる梯子があったはず。" },
                            { eSpeaker_Player, "ちゃんと準備してから進もう。" },
                        };

                        new Talk(talkList, ePartner_None);
                }
                if (tip == 8) Warp(18, 8.5f, 1.8f);    // 下ドア → ステージ18へ！
                if (tip == 9) Warp(110, 1.4f, 3.8f);   // 右ドア → ステージ110へ
                break;

                // --------------------------------------------------
                // ステージ 211（右ルート ２段目・奥）
                // ドア: 7(上), 8(下), 9(右), 10(左)
                // --------------------------------------------------
            case 211:
                if (tip == 8)  Warp(28, 8.5f, 1.8f);    // 下ドア → ステージ28へ！
                if (tip == 10) Warp(210, 19.5f, 2.9f);  // 左ドア → ステージ210へ
                break;

                // --------------------------------------------------
                // ステージ 12（Boss前 合流地点）
                // ドア: 7(上), 8(下×2)
                // --------------------------------------------------
            case 12:
                if (tip == 10) Warp(111, 11.6f, 1.8f);
                if (tip == 9)  Warp(210, 9.5f, 1.8f);

                if (tip == 7 && !m_stage999TalkPlayed)
                {
                    Warp(999, 10.5f, 11.0f);

                    std::vector<TalkData> talkList;

                    // 髪の束を1本も持っていない場合
                    if (m_hair_count == 0)
                    {
                        talkList = {
                            { eSpeaker_Genin, "女一人、こんな場所で何をしている。" },
                            { eSpeaker_Player, "何って…主を弔いに来ただけ。\n今はその帰り。" },
                            { eSpeaker_Genin, "奇特だな。今のこの都で、死人に手を合わせる余裕がある奴\nがいるとは。" },
                            { eSpeaker_Player, "余裕なんてない。明日からどうやって生きていけばいいのか\nも分からないのに。\n家に死体を置いておくと変な臭いがしてくるから、ここに弔い\nに来たの。" },
                            { eSpeaker_Player, "あなたこそ、こんなとこで何をしてるの。" },
                            { eSpeaker_Genin, "俺も、お前と似たようなものだ。主人に暇を出されて、行き場\nが無い。" },
                            { eSpeaker_Genin, "このまま飢えて死ぬか、悪人になって生き延びるか。\nそんな事を考えていたら、雨になってな。\nここで雨を凌いでいる。" },
                            { eSpeaker_Genin, "お前はこれからどうするつもりだ。" },
                            { eSpeaker_Player, "分からない。\nでも、盗みをして生きていくことはもうこりごり。\n綺麗ごとなんて言わないけど、これからは真っ当に生きたい。" },
                            { eSpeaker_Player, "自分の決定的な事を現状に委ねたくない。\n" },
                            { eSpeaker_Player, "今までずっと、流されるままに罪を重ねてきた。\nでも、「奪う人間になる」って自分で決めた事を飢えや貧しさ\nのせいにしたくない。" },
                            { eSpeaker_Genin, "そうか。\n……。" },
                            { eSpeaker_Genin, "お前の話を聞いていたら、迷っていた自分が馬鹿らしくなって\nきた。" },
                            { eSpeaker_Genin, "…？\nどうやら、雨が止んだようだな。\nさっさと降りた方がいい。ここは、お前のような人間が長居\nする場所じゃない。" },
                            { eSpeaker_Player, "そうする。\nあなたも、あんまり変な気は起こさないでね。" },
                            { eSpeaker_Genin, "…ああ。今日のお前の言葉をちゃんと覚えておくよ。" },


                        };
                        new Talk(talkList, ePartner_None, false, 0);
                    }
                    // 髪の束を1本以上持っている場合
                    else
                    {
                        talkList = {
                       
                            { eSpeaker_Genin, "女一人、こんなところで何をしている。" },
                            { eSpeaker_Player, "…。" },
                            { eSpeaker_Genin, "その手に持っているのは髪か？\nまさか、死人の髪ではないだろうな？" },
                            { eSpeaker_Genin, "噂には聞いていたが…。\nこれだけ無法な土地になれば、おかしなことではないな。" },
                            { eSpeaker_Player, "あなたは？" },
                            { eSpeaker_Genin, "俺は主人に暇を出されて、行き場が無くなったんだ。" },
                            { eSpeaker_Genin, "このまま飢えて死ぬか、悪人になって生き延びるか。\nそんな事を考えていたら、雨になってな。\nここで雨を凌いでいる。" },
                            { eSpeaker_Genin, "で、その髪をどうするつもりだ？" },
                            { eSpeaker_Player, "これはカツラにして売るの。" },
                            { eSpeaker_Genin, "正気か？いくら何でも罰当たりすぎるだろう。\n…お前は死体から髪を取って心が痛まないのか？" },
                            { eSpeaker_Player, "心が痛む痛まないの話じゃない。"},
                            { eSpeaker_Player, "私の主は生きてた頃は蛇を「干魚だ」なんて嘘を\nついて売りさばいてた。" },
                            { eSpeaker_Player, "まともに生きれない人間はこうやって生きるしかない。\n仕方ないでしょう。" },
                            { eSpeaker_Genin, "なるほどな。仕方ないか…。" },
                            { eSpeaker_Genin, "俺にも、どうやらまともに生きる道は残されていないようだ。\nお前の言う通り、生きる為には仕方がない。" },
                            { eSpeaker_Player, "何…急に…" },
                            { eSpeaker_Genin, "なら、俺が今ここでお前から着物と髪を奪い取っても、\n恨んでくれるなよ。" },
                            { eSpeaker_Genin, "俺もそうしなければ、飢え死にする体なんだ。\n恨むなら、この理不尽な世の中を恨むんだな。" },
                            { eSpeaker_Player, "…！" },





                        };
                    }

                    new Talk(talkList, ePartner_Genin, false, -1, true);

                    m_stage999TalkPlayed = true;
                }

                break;

            } // switch (g_currentStage) の終わり

            // 壁・床の押し戻し判定（ワープ後に実行）
            int t;
            // X軸（横壁）
            t = f->CollisionRect(CVector2D(m_pos.x, m_pos_old.y), m_rect);
            if (t != 0) m_pos.x = m_pos_old.x;

            // Y軸（床・天井）
            t = f->CollisionRect(CVector2D(m_pos_old.x, m_pos.y), m_rect);
            if (t != 0) {
                m_pos.y = m_pos_old.y;
                m_vec.y = 0;
                m_is_ground = true;
            }
        } // if (Field* f = ...) の終わり
        break; // case eType_Field の break

    case eType_Trader:
        if (Base::CollisionRect(this, b)) {
            m_pos = m_pos_old;
        }
        break;

/*
    case eType_DorobouY:
        if (Base::CollisionRect(this, b)) {
            m_pos = m_pos_old;
        }
        break;

*/
   /* case eType_Born:
        if (Base::CollisionRect(this, b)) {
            m_pos = m_pos_old;
        }
        break;*/

    case eType_Hair:
        if (Base::CollisionRect(this, b)) {
            m_pos = m_pos_old;
            m_hair_count += 1;

            Inventory* inventory =
                dynamic_cast<Inventory*>(Base::FindObject(eType_UI));

            if (inventory != nullptr) {
                inventory->SetDiscovered(Inventory::eItem_Hair);
            }

            b->SetKill();

            // 髪を初めて拾ったときだけ再生
            if (!m_hair_get) {
                std::vector<TalkData> talkList = {
                    { eSpeaker_Player, "綺麗な髪。" },
                    { eSpeaker_Player, "売ればお金になりそう。" },
                    { eSpeaker_Player, "…ごめんなさい。" },
                    { eSpeaker_Player, "私には何も無いから、こんな風に意地汚く生きていく\nしかないんです。" },
                    { eSpeaker_Player, "……\n他の場所を探せば髪の毛の残った死体があるかも。" },

                };

                new Talk(talkList, ePartner_None);

                m_hair_get = true;
            }
        }
        break;


    case eType_Menou:
        if (Base::CollisionRect(this, b)) {
            m_pos = m_pos_old;
            m_menou_count += 1;

            // 瑪瑙を入手済みにする
            Inventory* inventory =
                dynamic_cast<Inventory*>(Base::FindObject(eType_UI));

            if (inventory != nullptr) {
                inventory->SetDiscovered(Inventory::eItem_Menou);
            }
           

            b->SetKill();
            

            // メノウを初めて拾ったときだけ再生
            if (!m_menou_get) {
                std::vector<TalkData> talkList = {
                    { eSpeaker_Player, "綺麗…石かな？" },

                };

                new Talk(talkList, ePartner_None);

                m_menou_get = true;
            }
        }
        break;

    } // switch (b->m_type) の終わり



}



void Player::SetPlayerAnimation(int anim)
{
    //現在と同じアニメーションなら何もしない
    if (m_anim == anim)
        return;

    m_anim = anim;

    //アニメーション変更
    m_img.ChangeAnimation(anim);
}




static TexAnim _idleMae[] = {
    {0,12},
    {1,12},
   // {2,5},
};

static TexAnim _idleUshiro[] = {
    {6,12},
    {7,12},
   // {8,5},
};

static TexAnim _idleYoko[] = {
    {12,12},
    {13,12},
   // {14,5},
};

static TexAnim _warkMae[] = {
   // {18,6},
    {19,6},
    {20,6},
    {21,6},
   // {22,6},
};

static TexAnim _runMae[] = {
   // {18,4},
    {19,4},
    {20,4},
    {21,4},
   // {22,4},
};

static TexAnim _warkUshiro[] = {
  //  {24,6},
    {25,6},
    {26,6},
    {27,6},
};

static TexAnim _runUshiro[] = {
  //  {24,4},
    {25,4},
    {26,4},
    {27,4},
};

static TexAnim _warkYoko[] = {
  /*  {30,6},
    {31,6},
    {32,6},
    {33,6},*/

    {33,6},
    {32,6},
    {30,6},
    {31,6},
};

static TexAnim _runYoko[] = {
    /*{30,4},
    {31,4},
    {32,4},
    {33,4},*/

    {33,4},
    {32,4},
    {30,4},
    {31,4},
};

static TexAnim _attackMae[] = {
    {36,4},
    {37,4},
    {38,4},
   // {39,3},
   // {40,3},
   // {41,3},
};

static TexAnim _attackUshiro[] = {
    {42,3},
    {43,3},
    {44,3},
   // {45,3},
   // {46,3},
   // {47,3},
};

static TexAnim _attackYoko[] = {
    {48,3},
    {49,3},
    {50,3},
   // {51,3},
   // {52,3},
   // {53,3},
};

static TexAnim _gardMae[] = {
   {54,3},
   // {55,3},
   // {56,3},
   // {57,3},
   // {58,3},
};

static TexAnim _gardUshiro[] = {
    {60,3},
    //{61,3},
    //{62,3},
    //{63,3},
    //{64,3},
};

static TexAnim _gardYoko[] = {
    {66,3},
    //{67,3},
    //{68,3},
    //{69,3},
    //{70,3},
};

static TexAnim _damageMae[] = {
    {0,4},
    {2,4},
    {1,4},
    {2,4},
    {0,4},
    {2,4},

};

static TexAnim _damageUshiro[] = {
    {6,4},
    {2,4},
    {7,4},
    {2,4},
    {6,4},
    {2,4},
   
};

static TexAnim _damageYoko[] = {
    {12,4},
    {2,4},
    {13,4},
    {2,4},
    {12,4},
};

static TexAnim _deathMae[] = {
    {90,6},
    {91,6},
    {92,6},
    {93,6},
    {94,6},
   // {95,6},
};

static TexAnim _deathUshiro[] = {
    {96,6},
    {97,6},
    {98,6},
    {99,6},
    {100,6},
   // {101,6},
};

static TexAnim _deathYoko[] = {
    {102,6},
    {103,6},
    {104,6},
    {105,6},
   // {106,6},
   // {107,6},
};


TexAnimData Player::_anim_data[] = {
    ANIMDATA(_idleMae),	
    ANIMDATA(_idleUshiro),
    ANIMDATA(_idleYoko),
    ANIMDATA(_warkMae),
    ANIMDATA(_runMae),
    ANIMDATA(_warkUshiro),
    ANIMDATA(_runUshiro),
    ANIMDATA(_warkYoko),
    ANIMDATA(_runYoko),	
    ANIMDATA(_attackMae),
    ANIMDATA(_attackUshiro),
    ANIMDATA(_attackYoko),
    ANIMDATA(_gardMae),
    ANIMDATA(_gardUshiro),
    ANIMDATA(_gardYoko),
    ANIMDATA(_damageMae),
    ANIMDATA(_damageUshiro),
    ANIMDATA(_damageYoko),
    ANIMDATA(_deathMae),
    ANIMDATA(_deathUshiro),
    ANIMDATA(_deathYoko),
	
};