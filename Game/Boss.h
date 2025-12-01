#pragma once

class Player;
class Flag;

class Boss : public IGameObject
{
public:
	Boss();
	~Boss();
	bool Start();
	void Update();
	void SetPosition(const Vector3& position)
	{
		m_position = position;
		m_modelRender.SetPosition(position);
		m_characterController.SetPosition(position);
	}
	void SetRotation(const Quaternion& rot)
	{
		m_rotation = rot;
		m_modelRender.SetRotation(rot);
	}

	void SetScale(const Vector3& scale)
	{
		m_modelRender.SetScale(scale);
	}
	void Move();
	void Rotation();
	void Attack();
	void BossAnimation();
	void OnCollisiom();
	void BossState();
	void AttackCollision();
	void Hit();
	void Time();
	void AttackInterval();
	void HitInterval();
	void ToPlayer();
	void Dead();
	void Render(RenderContext& rc);

private:
	enum EnAnimationClip {
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Run,
		enAnimationClip_AttackMouth,
		enAnimationClip_AttackFlame,
		enAnimationClip_Die,
		enAnimationClip_Num,
	};
	AnimationClip m_animationClips[enAnimationClip_Num];
	Vector3 m_position;
	Vector3 m_toPlayer;
	float m_distToPlayer;
	Quaternion m_rotation;
	ModelRender m_modelRender;
	CharacterController m_characterController;
	CollisionObject* m_collisionObject = nullptr;
	CollisionObject* m_attackCollisionObject = nullptr;
	Vector3 m_moveSpeed;
	Player* m_player = nullptr;
	Flag* m_flag = nullptr;
	int m_bossHP = 10;
	int m_bossState = 0;
	float m_time;
	float m_attackInterval = 0.0f;
	float m_hitInterval = 0.0f;
};

