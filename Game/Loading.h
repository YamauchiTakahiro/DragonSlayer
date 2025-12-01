#pragma once

class Flag;

class Loading : public IGameObject
{
public:
	Loading();
	~Loading();
	void Update();
	void Render(RenderContext& rc);
	void MoveGame();
	void MoveGrassLand();
	void MoveCastle();
	void TimeCount();

private:
	SpriteRender m_spriteRender;
	Flag* m_flag;
	bool m_requestDelete = false;
};

