#include"PSlash.h"


PSlash::PSlash(const CVector2D& pos, int direction) : Base(eType_PSlash)
{
    m_img = COPY_RESOURCE("PSlash", CImage);

}

void PSlash::Update()
{


}


void PSlash::Draw()
{


}


void PSlash::Collision(Base* b)
{


}




TexAnimData PSlash::_anim_data[] = {
};