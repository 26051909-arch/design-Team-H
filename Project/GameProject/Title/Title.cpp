#include "Title.h"
#include"Game/Opening.h"

// 雨のアニメーション
static TexAnim _rain[] =
{
    { 0, 2 },
    { 1, 2 },
    { 2, 2 },
    { 3, 2 },
    { 4, 2 },
    { 5, 2 },
    { 6, 2 },
    { 7, 2 },
    { 8, 2 },
    { 9, 2 },
    {10, 2 },
    {11, 2 },
    {12, 2 },
    {13, 2 },
    {14, 2 },
    {15, 2 },
    {16, 2 },
    {17, 2 },
   

};

TexAnimData Title::_anim_data[] = {
    ANIMDATA(_rain),
};

// コンストラクタ
Title::Title() : Base(eType_Title)
{
    // 画像の読み込み
    m_rashomon_img = COPY_RESOURCE("Rashomon", CImage);
   // m_ground_img = COPY_RESOURCE("TitleGround", CImage);
    m_rain_img = COPY_RESOURCE("TitleRain", CImage);
   // m_title_img = COPY_RESOURCE("TitleName", CImage);

    // 画面サイズに合わせる
    m_rashomon_img.SetSize(1920, 1080);
   // m_ground_img.SetSize(1920, 1080);
    m_rain_img.SetSize(1920, 1080);
   // m_title_img.SetSize(800, 300);

    // 画像の中心
    m_rashomon_img.SetCenter(960, 540);
   // m_ground_img.SetCenter(960, 540);
    m_rain_img.SetCenter(960, 540);
   // m_title_img.SetCenter(400, 150);

    // 画像の表示位置
    m_rashomon_img.SetPos(CVector2D(960, 540));
   // m_ground_img.SetPos(CVector2D(960, 540));
    m_rain_img.SetPos(CVector2D(960, 540));
   // m_title_img.SetPos(CVector2D(960, 250));


    // 雨のアニメーション設定
    m_rain_img.ChangeAnimation(0, true);
}



// 更新
void Title::Update()
{
    // 雨のアニメーション更新
    m_rain_img.UpdateAnimation();


    // Enterキーを押したらオープニングへ
    if (PUSH(CInput::eButton10))
    {
        // タイトル画面を終了
        SetKill();

        // オープニング画面を生成
        new Opening();
    }
}



// 描画
void Title::Draw()
{
    // 背景
    m_rashomon_img.Draw();

    // 地面
  //  m_ground_img.Draw();

    // 雨
    m_rain_img.Draw();

    // 題名
  //  m_title_img.Draw();
}