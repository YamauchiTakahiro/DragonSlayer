#pragma once
class CastleStage : public IGameObject
{
public:
	CastleStage();
	~CastleStage();
	void Update();

	void SetPosition(const Vector3& position)
	{
		m_position = position;
		m_modelRender.SetPosition(position);
	}

	//ï`âÊä÷êîÅB
	void Render(RenderContext& rc);


	ModelRender m_modelRender;
	Vector3 m_position;
	PhysicsStaticObject m_physicsStaticObject;
};