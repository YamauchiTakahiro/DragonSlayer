#pragma once

class Flag;

class GoalFlag : public IGameObject
{
public:
	GoalFlag();
	~GoalFlag();
	void Update();

	void SetPosition(const Vector3& position)
	{
		m_position = position;
		m_modelRender.SetPosition(position);
		m_collisionObject->SetPosition(position);
	}

	void SetRotation(const Quaternion& rotation)
	{
		m_rotation = rotation;
		m_modelRender.SetRotation(rotation);
		m_collisionObject->SetRotation(rotation);
	}

	void SetScale(const Vector3& scale)
	{
		m_scale = scale;
		m_modelRender.SetScale(scale);
	}

	void OnCollision();
	void Hit();
	void Render(RenderContext& rc);


	Vector3 m_position;
	Quaternion m_rotation;
	Vector3 m_scale;
	ModelRender m_modelRender;
	CollisionObject* m_collisionObject;
	Flag* m_flag;
};

