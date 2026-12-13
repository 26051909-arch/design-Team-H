#pragma once
#include"Base/Base.h"


class DorobouT : public Base {
private:

	//アニメーションの種類
	enum {
		eAnimWarkMae,
		eAnimChaseMae,
		eAnimWarkUshiro,
		eAnimChaseUshiro,
		eAnimWarkYoko,
		eAnimChaseYoko,
		eAnimAttackMae,
		eAnimAttackUshiro,
		eAnimAttackYoko,
		eAnimDamageMae,
		eAnimDamageUshiro,
		eAnimDamageYoko,
		eAnimDeathMae,
		eAnimDeathUshiro,
		eAnimDeathYoko,
	};


	//状態
	enum {
		eState_Idle,
		eState_Chase,
		eState_Attack,
		eState_Damage,
		eState_Death,
	};


	//各状態での挙動
	void StateIdle();
	void StateChase();
	void StateAttack();
	void StateDamage();
	void StateDeath();


	//状態変数
	int m_state;
	//向き
	int m_direction;
	//反転フラグ
	bool m_flip;

	float  m_sight_len;   // 視界の長さ（例: 250px）仮
	float  m_sight_height;// 視界の上下幅（例: 40px）仮

	//体力
	float m_hp;

	CImage m_img;

public:

	//泥棒の向き
	enum {
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};


	enum eDamageType
	{
		eDamageType_PSlash,
		eDamageType_Arow,
	};
	eDamageType m_damageType;


	DorobouT(const CVector2D& pos, int direction);
	//視界の判定
	bool CheckSight();
	//視界の描画
	void DrawSight();
	void Update();
	void Draw();
	void Collision(Base* b);
	//アニメーション変更
	void SetPlayerAnimation(int anim);


	//ダメージ処理
	void TakeDamage(int damage, int type);

	//現在のアニメーション
	int m_anim;

	// 生成されたステージ
	int m_stage;

	bool m_attack_started;
	bool m_attack_created = false;

	// 攻撃後の待機時間
	float m_attack_cooldown;

	float GetSightLength();



	// 生成時の座標を保存
	CVector2D m_startPos;

	// 生成時の向きを保存
	int m_startDirection;

	static TexAnimData _anim_data[];

};

