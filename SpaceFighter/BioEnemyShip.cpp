
#include "BioEnemyShip.h"
#include "Level.h"


BioEnemyShip::BioEnemyShip()
{
	SetSpeed(150);
	SetMaxHitPoints(1);
	SetCollisionRadius(20);
}


void BioEnemyShip::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		
		float x = sin(gameTime.GetTotalTime() * Math::PI + GetIndex());
		x *= GetSpeed() * gameTime.GetElapsedTime() * 1.4f;

		// to change the actual patern of the ship's movement, you would need to add a 'y' component
		float y = cos(gameTime.GetTotalTime() * Math::PI + GetIndex()); //added a 'y' component to the movement pattern
		y *= GetSpeed() * gameTime.GetElapsedTime() * 1.4f;
		TranslatePosition(x, y);
		//needed forward movement, otherwise the ship would just move in a circle
		TranslatePosition(0, GetSpeed() * gameTime.GetElapsedTime() * .5f); 


		if (!IsOnScreen()) Deactivate();
	}

	EnemyShip::Update(gameTime);
}


void BioEnemyShip::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture, GetPosition(), Color::WHITE * alpha, m_pTexture->GetCenter(), Vector2::ONE, Math::PI, 1);
	}
}
