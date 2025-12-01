#pragma once

class Flag;

class GameUI : public IGameObject
{
public:
	GameUI();
	~GameUI();
	void Coin();
	void Life();
	void StageMove();
	void Update();
	void Render(RenderContext& rc);

	Flag* m_flag;
	SpriteRender m_Button;
	FontRender m_coinCount;
	FontRender m_life;
};

