#include "stdafx.h"
#include "Shell.h"

Shell::Shell()
{
	m_modelRender.Init("Assets/modelData/Items/Shell.tkm");
}


Shell::~Shell()
{
	if (m_collisionObject != nullptr) {
		delete m_collisionObject;
		m_collisionObject = nullptr;
	}
}


void Shell::Update()
{
	Move();
	Rotation();
	Hit();
	m_collisionObject->SetPosition(m_position);
	m_collisionObject->Update();
	
	m_modelRender.Update();
}


void Shell::Move()
{
	
}


void Shell::Rotation()
{
	
}


void Shell::OnCollision()
{
	
}


void Shell::Hit()
{
	
}