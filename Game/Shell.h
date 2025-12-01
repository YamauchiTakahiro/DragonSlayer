#pragma once
class Shell : public IGameObject
{
public:
	Shell();
	~Shell();
	void Update();
	void Move();
	void Rotation();
	void OnCollision();
	void Hit();
	ModelRender m_modelRender;
	CollisionObject* m_collisionObject = nullptr;
	CharacterController m_characterController;
	Vector3 m_moveSpeed;
	Vector3 m_position;
	Quaternion m_rotation;
};

