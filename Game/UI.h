#pragma once

class Flag;

class UI : public IGameObject
{
	public:
	UI();
	~UI();
	void Update();
	void Time();
	void Coin();
	void Life();
	void Score();
	void Render(RenderContext& rc);

	FontRender m_coinCount;
	FontRender m_life;
	FontRender m_timeCountUI;
	FontRender m_scoreCount;
	Flag* m_flag;
};

