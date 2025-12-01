#pragma once

class Player;
class Flag;

class Castle : public IGameObject
{
public:
	Castle();
	~Castle();
	void Update();
	void Position();
	void Rotation();
	void OnCollision();
	void Render(RenderContext& rc);

	void SetPosition(const Vector3& position)
	{
		m_position = position;
		m_modelRender.SetPosition(position);
	}

	void SetRotation(const Quaternion& rotation)
	{
		m_rotation = rotation;
		m_modelRender.SetRotation(rotation);
	}

	void SetScale(const Vector3& scale)
	{
		m_scale = scale;
		m_modelRender.SetScale(scale);
	}

	ModelRender m_modelRender;
	Vector3 m_position;
	Vector3 m_scale;
	Quaternion m_rotation;
	Player* m_player = nullptr;
	Flag* m_flag;
	PhysicsStaticObject m_physicsStaticObject;
};

