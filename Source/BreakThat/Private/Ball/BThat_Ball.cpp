// Fill out your copyright notice in the Description page of Project Settings.


#include "Ball/BThat_Ball.h"
#include "Breakable/BThat_Brick.h"
#include "Player/BThat_Paddle.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "End/BThat_Death.h"
#include "GameMode/BlastThat_GameModeBase.h"



ABThat_Ball::ABThat_Ball()
{
    PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
    RootComponent = Mesh;

    Mesh->SetNotifyRigidBodyCollision(true);
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Mesh->SetCollisionObjectType(ECC_PhysicsBody);
    Mesh->SetCollisionResponseToAllChannels(ECR_Block);

    Mesh->SetNotifyRigidBodyCollision(true);
    Mesh->SetGenerateOverlapEvents(true);


    bStuck = true;

	Paddle = nullptr;

	PaddleOffsetX = 20.f;
	PaddleOffsetY = 0.f;

    MoveSpeed = BaseSpeed;
	SpeedMultiplier = 0.5f;
}

void ABThat_Ball::BeginPlay()
{
	Super::BeginPlay();

    Paddle = Cast<ABThat_Paddle>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

    if (Mesh)
    {
        OriginalMaterial = Mesh->GetMaterial(0);
    }
	
}

void ABThat_Ball::HandleHit(const FHitResult& Hit)
{
	TObjectPtr<AActor> HitActor = Hit.GetActor();

    if(!HitActor)
    {
        return;
	}

    if(HitActor->IsA<ABThat_Death>())
    {
        ABlastThat_GameModeBase* GM = Cast<ABlastThat_GameModeBase>(UGameplayStatics::GetGameMode(GetWorld()));
		if (GM)
        {
			GM->HandleDeath();  
        }
        return;
	}


    if (ABThat_Paddle* PaddleHit = Cast<ABThat_Paddle>(HitActor))
    {
        if (PaddleSound)
        {
            UGameplayStatics::PlaySoundAtLocation(
                GetWorld(),
                PaddleSound,
                GetActorLocation()
            );
        }

        FVector PaddleLoc = PaddleHit->GetActorLocation();
        FVector BallLoc = GetActorLocation();

        // Hit offset along paddle's width (Y axis)
        float HitOffset = BallLoc.Y - PaddleLoc.Y;
        float PaddleHalfWidth = PaddleHit->GetHalfWidth() * 0.5f;

        float NormalizedOffset = FMath::Clamp(HitOffset / PaddleHalfWidth, -1.f, 1.f);

        // Max deflection angle in degrees
        float MaxAngle = 75.f;

        // Compute bounce angle relative to +X forward
        float BounceAngleRad = FMath::DegreesToRadians(NormalizedOffset * MaxAngle);

        // Compute new direction using cos/sin (X = cos, Y = sin)
        FVector NewDir;
        NewDir.X = FMath::Cos(BounceAngleRad);
        NewDir.Y = FMath::Sin(BounceAngleRad);
        NewDir.Z = 0.f;

        // Add paddle horizontal velocity influence along Y
        FVector PaddleVelocity = PaddleHit->GetVelocity();
        NewDir.Y += PaddleVelocity.Y * 0.15f;
        NewDir.Normalize();

        // Apply speed
        Velocity = NewDir * MoveSpeed;

        // Push ball out of paddle slightly to prevent sticking
        SetActorLocation(GetActorLocation() + NewDir * 2.f);

        return;
    }

    if (ABThat_Brick* Brick = Cast<ABThat_Brick>(HitActor))
    {
        if(BrickSound)
        {
            UGameplayStatics::PlaySoundAtLocation(
                GetWorld(),
                BrickSound,
                GetActorLocation()
            );
		}
        Brick->TakeHit();
    }

    if (WallSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            GetWorld(),
            WallSound,
            GetActorLocation()
        );
    }

    FVector FlatVelocity(Velocity.X, Velocity.Y, 0.f);
    FVector FlatNormal(Hit.ImpactNormal.X, Hit.ImpactNormal.Y, 0.f);

    FlatNormal.Normalize();

    FVector Reflected =
        UKismetMathLibrary::MirrorVectorByNormal(FlatVelocity, FlatNormal);

    Velocity = Reflected.GetSafeNormal() * MoveSpeed;
    Velocity.Z = 0.f;
}


void ABThat_Ball::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (bStuck && Paddle)
    {
        FVector Loc = Paddle->GetComponentByClass<UStaticMeshComponent>()->GetComponentLocation();
        Loc.X += PaddleOffsetX;
		Loc.Y += PaddleOffsetY;
        SetActorLocation(Loc);
        return;
    }
    
    FHitResult Hit;
    AddActorWorldOffset(Velocity * DeltaTime, true, &Hit);

    if (Hit.bBlockingHit)
    {
        HandleHit(Hit);
    }

}

void ABThat_Ball::Launch(const FVector& Direction)
{
    bStuck = false;
    Velocity = Direction * MoveSpeed;
}

void ABThat_Ball::StickToPaddle(AActor* CPaddle)
{
    Paddle = CPaddle;
    bStuck = true;
}

void ABThat_Ball::ApplySlow(float SlowMultiplier, float Duration)
{
    if (!GetWorld()->GetTimerManager().IsTimerActive(SlowTimer))
    {
        MoveSpeed = BaseSpeed;
    }

    MoveSpeed = BaseSpeed * SlowMultiplier;

    GetWorld()->GetTimerManager().ClearTimer(SlowTimer);

    GetWorld()->GetTimerManager().SetTimer(
        SlowTimer,
        this,
        &ABThat_Ball::ClearSlow,
        Duration,
        false
    );

    if (Mesh && SlowMaterial)
    {
        Mesh->SetMaterial(0, SlowMaterial);
    }
}

void ABThat_Ball::ClearSlow()
{
    MoveSpeed = BaseSpeed;

    if (Mesh && OriginalMaterial)
    {
        Mesh->SetMaterial(0, OriginalMaterial);
    }
}