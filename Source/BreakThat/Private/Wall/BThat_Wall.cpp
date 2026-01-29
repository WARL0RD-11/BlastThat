// Fill out your copyright notice in the Description page of Project Settings.


#include "Wall/BThat_Wall.h"



ABThat_Wall::ABThat_Wall()
{

	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Wall Mesh"));
	RootComponent = Mesh;

	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Mesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldStatic);
	Mesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
	Mesh->SetGenerateOverlapEvents(false);

	Mesh->SetSimulatePhysics(false);

}

void ABThat_Wall::BeginPlay()
{
	Super::BeginPlay();
	
}

