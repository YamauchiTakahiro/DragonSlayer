#pragma once

#include"sound/SoundSource.h"
#include "Level3DRender/LevelRender.h"

class Player;
class Slim;
class GameCamera;
class CastleStage;
class GoalFlag;
class Boss;
class Flag;
class UI;

class CastleGame : public IGameObject
{
public:
	CastleGame();
	~CastleGame();
	bool Start();
	void Update();
	void Clear();
	void MoveLoading();
	void DeadPlayer();

private:
	Player* m_player;
	Slim* m_slim;
	GameCamera* m_gameCamera;
	CastleStage* m_castleStage;
	GoalFlag* m_goalFlag;
	Boss* m_boss;
	Flag* m_flag;
	UI* m_ui;
	SoundSource* m_gameBGM;//BGM
	ModelRender m_modelRender;
	LevelRender m_levelRender;
	RenderingEngine m_renderingEngine;//レンダリングエンジン
	bool m_requestDelete = false;
	bool m_playerDead = false;
};

