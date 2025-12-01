#pragma once

#include"sound/SoundSource.h"
#include "Level3DRender/LevelRender.h"

class Player;
class BackGround;
class GameCamera;
class GrassLand;
class Castle;
class Flag;
class GameUI;

class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start();
	void Update();
	void MoveLoading();

	Player* m_player;
	BackGround* m_backGround;
	GameCamera* m_gameCamera;
	GrassLand* m_grassLand;
	Castle* m_castle;
	Flag* m_flag;
	GameUI* m_gameUI;
	SoundSource* m_gameBGM;//BGM
	LevelRender m_levelRender;
	RenderingEngine m_renderingEngine;//レンダリングエンジン
	bool m_GrassLandGameFlag = false;
	bool m_CastleGameFlag = false;
	bool m_requestDelete = false;
};

