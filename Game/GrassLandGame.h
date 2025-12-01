#pragma once

#include"sound/SoundSource.h"
#include "Level3DRender/LevelRender.h"

class Player;
class Slim;
class GameCamera;
class GrassLandStage;
class TurtleShell;
class Flag;
class UI;
class GoalFlag;

class GrassLandGame : public IGameObject
{
public:
	//メンバ関数
	GrassLandGame();
	~GrassLandGame();
	bool Start();
	void Update();
	void MoveLoading();
	void DeadPlayer();


	//メンバ変数
private:
	Player* m_player;
	std::vector<Slim*> m_slims;
	GameCamera* m_gameCamera;
	GrassLandStage* m_grassLandStage;
	TurtleShell* m_turtleShell;
	Flag* m_flag;
	UI* m_ui;
	GoalFlag* m_goalFlag;
	SoundSource* m_gameBGM;//BGM
	LevelRender m_levelRender;
	RenderingEngine m_renderingEngine;//レンダリングエンジン
	bool m_requestDelete = false;
	bool m_playerDead = false;
};


