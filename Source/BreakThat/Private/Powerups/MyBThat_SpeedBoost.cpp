// Fill out your copyright notice in the Description page of Project Settings.


#include "Powerups/MyBThat_SpeedBoost.h"
#include "Player/BThat_Paddle.h"

void AMyBThat_SpeedBoost::OnCollected(ABThat_Paddle* Paddle)
{
	Paddle->ActivateBoost();
}
