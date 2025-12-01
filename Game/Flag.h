#pragma once
class Flag : public IGameObject
{
public:
	Flag();
	~Flag();
	void Update();

	bool m_clearFlag = false;
	bool m_castleClearFlag = false;
	bool m_gameClearFlag = false;
	bool m_grassLandClearFlag = false;
	bool m_GrassLandMoveFlag = false;
	bool m_CastleMoveFlag = false;
	bool m_clearMove = false;
	bool m_damageFlag = false;
	bool m_numPlayer = false;
	bool m_numGameCamera = false;
	bool m_stageMoveFlag = false;
	bool m_requestDelete = false;
	bool m_jump = false;
	bool m_doubleJump = true;
	bool m_fallingFlag = false;
	int m_playerLife = 3;
	int m_enemyCount = 0;
	int m_coinCount = 0;
	int m_score = 0;
	float m_timeCount = 50.0f;
	float m_loadTime = 0.0f;
};

