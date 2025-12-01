#pragma once

class Player;
class Flag;

class GrassLand : public IGameObject
{
public:
	GrassLand();
	~GrassLand();
	void Update();
	void Position();
	void Rotation();
	void OnCollision();

	//ï`âÊä÷êîÅB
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

	ModelRender m_modelRender;
	Vector3 m_position;
	Quaternion m_rotation;
	Player* m_player;
	Flag* m_flag;
	PhysicsStaticObject m_physicsStaticObject;
};

