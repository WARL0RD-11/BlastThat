// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BThat_Paddle.generated.h"

UCLASS()
class BREAKTHAT_API ABThat_Paddle : public APawn
{
	GENERATED_BODY()

public:
	ABThat_Paddle();
	virtual void Tick(float DeltaTime) override;

	void Move(float Value);


	UPROPERTY(EditAnywhere, Category = "Movement")
	float BaseMoveSpeed = 100.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float CurrentMoveSpeed;


	UPROPERTY(EditAnywhere, Category = "Movement")
	float BoostMultiplier;

	UPROPERTY(EditAnywhere)
	float HalfWidth = 120.f;

	void LaunchBall();

	FVector GetLaunchDirection(float BallX) const;

	float GetHalfWidth() const { return PaddleMesh ? PaddleMesh->Bounds.BoxExtent.X * 2.f : 100.f; }

	void ActivateBoost();

	void DeactivateBoost();	

	UPROPERTY()
	TObjectPtr<UMaterialInterface> OriginalMaterial;


	UPROPERTY(EditDefaultsOnly, Category = "FX")
	TObjectPtr<UMaterialInterface> FastMaterial;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> PaddleMesh;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class ABThat_Ball> BallClass;

private:	
	ABThat_Ball* Ball;

	UPROPERTY(EditAnywhere, Category = "Boost")
	float BoostDuration = 4.f;

	FTimerHandle BoostTimer;
	
};
