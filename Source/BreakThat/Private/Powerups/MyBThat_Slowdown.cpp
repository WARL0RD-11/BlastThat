// Fill out your copyright notice in the Description page of Project Settings.


#include "Powerups/MyBThat_Slowdown.h"
#include "Kismet/GameplayStatics.h"
#include "Ball/BThat_Ball.h"	

void AMyBThat_Slowdown::OnCollected(ABThat_Paddle* Paddle)
{ 
	TArray<AActor*> Balls;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABThat_Ball::StaticClass(), Balls);

	for (AActor* Actor : Balls)
	{
		if (ABThat_Ball* Ball = Cast<ABThat_Ball>(Actor))
		{
			Ball->ApplySlow(SlowMultiplier, Duration);
		}
	}
}
