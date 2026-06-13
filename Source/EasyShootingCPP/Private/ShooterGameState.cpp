// Fill out your copyright notice in the Description page of Project Settings.

#include "ShooterGameState.h"

AShooterGameState::AShooterGameState()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AShooterGameState::BeginPlay()
{
	Super::BeginPlay();

	Difficult = 1.0f;
	IncreaseDifficultRate = 0.4f;
}

void AShooterGameState::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Difficult += DeltaTime * IncreaseDifficultRate;
}
