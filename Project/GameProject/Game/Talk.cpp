#include"Talk.h"


// 【主人公】口閉じ・口パク
static TexAnim _player_idle[] = {
    { 0, 10 }, // 0番: 口を閉じた絵
};
static TexAnim _player_talk[] = {
    { 0, 6 },  // 0番: 口閉じ（6フレーム）
    { 1, 6 },  // 1番: 口開き（6フレーム）
};
TexAnimData Talk::_player_anim_data[] = {
    ANIMDATA(_player_idle), // eAnimIdle (0)
    ANIMDATA(_player_talk), // eAnimTalk (1)
};


// 【商人】口閉じ・口パク
static TexAnim _trader_idle[] = {
    { 0, 10 },
};
static TexAnim _trader_talk[] = {
    { 0, 6 },
    { 1, 6 },
};
TexAnimData Talk::_trader_anim_data[] = {
    ANIMDATA(_trader_idle),
    ANIMDATA(_trader_talk),
};


// 【下人】口閉じ・口パク
static TexAnim _genin_idle[] = {
    { 0, 10 },
};
static TexAnim _genin_talk[] = {
    { 0, 6 },
    { 1, 6 },
};
TexAnimData Talk::_geninn_anim_data[] = {
    ANIMDATA(_genin_idle),
    ANIMDATA(_genin_talk),
};


Talk::Talk(const std::vector<TalkData>& list, int partner)
    : Base(eType_Talk)
{

    m_font = GET_RESOURCE("MyFont", CFont);

}

void Talk::Update()
{


}


void Talk::Draw()
{


}