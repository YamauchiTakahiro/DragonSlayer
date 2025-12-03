#pragma once

class Player;
class Flag;

class Slim : public IGameObject
{
public:
	Slim();
	~Slim();
	void Update();
	void Move();
	void Rotate();
	void SlimAnimation();
	void OnCollision();
	void Hit();
	void Time();
	void SlimDieTime();
	void Die();
	void Render(RenderContext& rc);


	void SetPosition(const Vector3& position)
	{
		m_position = position;
		m_modelRender.SetPosition(position);
		m_characterController.SetPosition(position);
	}

	void SetRotation(const Quaternion& rotation)
	{
		m_rotation = rotation;
	}

	enum {
		enSlim_Run,
		enSlim_Walk,
		enslim_Idle,
		enSlim_Die,
		enSlim_Num
	};

private:
	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Run,
		enAnimationClip_Die,
		enAnimationClip_Num,
	};
	AnimationClip m_animationClips[enAnimationClip_Num];
	ModelRender m_modelRender;
	CharacterController m_characterController;
	Vector3 m_position;
	Quaternion m_rotation;
	Vector3 m_moveSpeed;
	CollisionObject* m_collisionObject = nullptr;
	Player* m_player;
	Flag* m_flag;
	float m_time = 0.0f;
	float m_slimDieTime = 0.0f;
	int m_slimState = 0;
	bool m_isDie = false;
};


