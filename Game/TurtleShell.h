#pragma once

class Player;
class Flag;

class TurtleShell : public IGameObject
{
public:
	TurtleShell();
	~TurtleShell();
	void Update();
	void Move();
	void Rotation(); 
	void TurtleShellAnimation();
	void OnCollision();
	void Hit();
	void Time();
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

		m_modelRender.SetRotation(rotation);
	}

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
	CollisionObject* m_collisionObject = nullptr;
	CharacterController m_characterController;
	Player* m_player;
	Flag* m_flag;
	Vector3 m_moveSpeed;
	Vector3 m_position;
	Quaternion m_rotation;
	float m_time = 0.0f;
	int m_turtleShellState = 0;
};

