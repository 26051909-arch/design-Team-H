#include"Game/DorobouY.h"


DorobouY::DorobouY(const CVector2D& pos, int direction) : Base(eType_DorobouY)
{
    m_img = COPY_RESOURCE("Ghost", CImage);
    //ç¿ïWê›íË
    m_pos_old = m_pos = pos;
}