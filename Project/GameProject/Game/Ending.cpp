#include"Ending.h"


Ending::Ending(int endingType) : Base(eType_Ending)
{
    // エンディングの種類
    m_endingType = endingType;

    // フェードアウト初期値
    m_fadeAlpha = 0.0f;
    m_fadeEnd = false;
    m_fadeSpeed = 0.015f;

    // 背景画像の読み込み
    m_img[0] = COPY_RESOURCE("Ending1", CImage);
    m_img[1] = COPY_RESOURCE("Ending2", CImage);
    m_img[2] = COPY_RESOURCE("Ending3", CImage);
    m_img[3] = COPY_RESOURCE("Ending4", CImage);
}



void Ending::Update()
{
    // フェードアウトが終わっていなければ進める
    if (!m_fadeEnd)
    {
        m_fadeAlpha += m_fadeSpeed;

        // 透明度が最大になったら終了
        if (m_fadeAlpha >= 1.0f)
        {
            m_fadeAlpha = 1.0f;
            m_fadeEnd = true;
        }
    }


}


void Ending::Draw()
{
    // エンディング背景を描画
    m_img[m_endingType].Draw();

    // 画面全体に黒い半透明の四角形を重ねる
    Utility::DrawQuad(
        CVector2D(0, 0),
        CVector2D(SCREEN_WIDTH, SCREEN_HEIGHT),
        CVector4D(0.0f, 0.0f, 0.0f, m_fadeAlpha)
    );

}