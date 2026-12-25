#pragma once
#include"Base/Base.h"


class Player : public Base {
private:

	//アニメーションの種類
	enum {
		eAnimIdleMae = 0,
		eAnimIdleUshiro,
		eAnimIdleYoko,
		eAnimWarkMae,
		eAnimRunMae,
		eAnimWarkUshiro,
		eAnimRunUshiro,
		eAnimWarkYoko,
		eAnimRunYoko,
		eAnimAttackMae,
		eAnimAttackUshiro,
		eAnimAttackYoko,
		eAnimGardMae,
		eAnimGardUshiro,
		eAnimGardYoko,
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
		eState_Attack,
		eState_Gard,
		eState_Damage,
		eState_Death,
	};


	//各状態での挙動
	void StateIdle();
	void StateAttack();
	void StateGard();
	void StateDamage();
	void StateDown();



	//状態変数
	int m_state;
	//向き
	int m_direction;
	//反転フラグ
	bool m_flip;

	//体力
	int m_hp;
	int m_max_hp;

	float m_stamina;
	float m_max_stamina;
	bool m_is_tired;

	CImage m_img;
	bool m_is_ground;

public:


	//プレイヤーの向き
	enum {
		eDirection_Mae,
		eDirection_Ushiro,
		eDirection_Left,
		eDirection_Right,
	};


	enum eDamageType
	{
		eDamageType_DSlash,
		eDamageType_Fire,
		eDamageType_GNormalSlash,
		eDamageType_GTobuSlash,
		eDamageType_GRotateSlash,
	};
	eDamageType m_damageType;


	Player(const CVector2D& pos, int direction);
	void Update();
	void Draw();
	void Collision(Base* b);
	//アニメーション変更
	void SetPlayerAnimation(int anim);


	//ダメージ処理
	void TakeDamage(float damage, int type, int m_direction);

	float GetHP() {
		return m_hp;
	}

	//髪の数を取得
	int GetHair() {
		return m_hair_count;
	}

	//メノウの数を取得
	int GetMenou() {
		return m_menou_count;
	}

	//メノウを消費する
	bool UseMenou(int amount) {
		if (m_menou_count < amount) {
			return false;
		}

		m_menou_count -= amount;
		return true;
	}

	bool HasTalkedToTrader() const {
		return m_traderTalkPlayed;
	}

	void SetTalkedToTrader() {
		m_traderTalkPlayed = true;
	}


	//HP回復処理
	bool Heal(float amount);

	//現在のアニメーション
	int m_anim;

	//ゲット髪
	int m_hair_count;
	// エンディングの種類
	enum eEndingRoute {
		eEnding_None,
		eEnding_NoHair,    // 髪0束
		eEnding_Normal,    // 髪1～23束
		eEnding_AllHair    // 髪23束
	};

	// 現在のエンディングルート
	eEndingRoute m_endingRoute;


	//ゲットメノウ
	int m_menou_count;

	int m_arrow_cooldown; // 弓矢の再発射までの時間

	// ダメージ後の無敵時間
	int m_invincibleTimer;

	int m_damageDirection;

	// 斬撃を生成したか
	bool m_slash_created;

	//ガードしているか
	bool gird_flag;

	// ステージの会話を再生したか
	bool m_stage2TalkPlayed;
	bool m_stage3TalkPlayed;
	bool m_stage4TalkPlayed;
	bool m_stage5TalkPlayed;
	bool m_stage999TalkPlayed;

	// 商人と会話したことがあるか
	bool m_traderTalkPlayed;

	//メノウを初めて拾ったかどうか
	bool m_menou_get;

	//髪の毛を初めて拾ったかどうか
	bool m_hair_get;

	float m_damage_timer = 0.0f;

	//過去の位置
	CVector2D m_pos_old;

	static TexAnimData _anim_data[];
};
