#include"Born.h"
#include"Field.h"
#include"Hair.h"



Born::Born(const CVector2D& pos) : Base(eType_Born)
{

	m_img_hairborn = COPY_RESOURCE("HairBorn", CImage);
	m_img_born = COPY_RESOURCE("Born", CImage);


	//サイズ設定
	m_img_hairborn.SetSize(112, 112);
	m_img_born.SetSize(112, 112);
	//中心位置設定
	m_img_hairborn.SetCenter(56, 56);
	m_img_born.SetCenter(56, 56);
	m_rect = CRect(-35, -35, 35, 35);

	m_pos_old = m_pos = pos;

	// 生成されたステージを記録
	m_stage = g_currentStage;

	m_cut = false;

}


void Born::Cut()
{
	// すでに切られていたら何もしない
	if (m_cut)
		return;

	m_cut = true;

	// 調べる方向（上・下・右・左）
	CVector2D directions[4] =
	{
		CVector2D(0, -MAP_TIP_SIZE),
		CVector2D(0,  MAP_TIP_SIZE),
		CVector2D(MAP_TIP_SIZE, 0),
		CVector2D(-MAP_TIP_SIZE, 0)
	};

	for (int i = 0; i < 4; i++)
	{
		CVector2D checkPos = m_pos + directions[i];

		int tile = GetMapTile(g_currentStage,
			(int)(checkPos.y / MAP_TIP_SIZE),
			(int)(checkPos.x / MAP_TIP_SIZE));

		// 通行可能な場所ならHairを生成
		if (tile == 1 || (tile >= 7 && tile <= 10))
		{
			new Hair(checkPos);
			break;
		}
	}
}



void Born::Update()
{
	

}


void Born::Draw()
{
	// 自分の所属ステージではない場合は描画しない
	if (g_currentStage != m_stage)
		return;


	if (!m_cut) {
		m_img_hairborn.SetPos(m_pos);
		m_img_hairborn.Draw();


		// プレイヤーを取得
		Base* player = Base::FindObject(eType_Player);

		if (player != nullptr && g_currentStage == 1)
		{
			// プレイヤーと骨の距離を調べる
			float distanceX = abs(player->m_pos.x - m_pos.x);
			float distanceY = abs(player->m_pos.y - m_pos.y);

			// 骨に近づいている場合だけ表示
			if (distanceX <= 150.0f && distanceY <= 90.0f)
			{
				if (FONT("MyFont36"))
				{
					FONT("MyFont36")->Draw(
						(int)m_pos.x - 70,
						(int)m_pos.y + 60,
						1.0f, 1.0f,
						1.0f,
						"[マウス左]"
					);
				}
			}
		}
	}
	else {

		m_img_born.SetPos(m_pos);
		m_img_born.Draw();
	}


	//DrawRect();

}