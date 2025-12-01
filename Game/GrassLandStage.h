#pragma once
class GrassLandStage : public IGameObject
{
public:
	GrassLandStage();
	~GrassLandStage();
	void Update();

	//ï`âÊä÷êîÅB
	void Render(RenderContext& rc);

	void SetPosition(const Vector3& position)
	{
		m_position = position;
	}

	void SetRotation(const Quaternion& rotation)
	{
		m_rotation = rotation;
	}

	void SetScale(const Vector3& scale)
	{
		m_modelRender.SetScale(scale);
	}

	ModelRender m_modelRender;
	Vector3 m_position;
	Quaternion m_rotation;
	PhysicsStaticObject m_physicsStaticObject;
};
