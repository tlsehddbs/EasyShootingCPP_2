// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ShooterGameState.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class EASYSHOOTINGCPP_API AShooterGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	AShooterGameState();
	
protected:
	virtual void BeginPlay() override;
	
private:
	virtual void Tick( float DeltaTime ) override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Game|Difficulty")
	float Difficult = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Game|Difficulty")
	float IncreaseDifficultRate = 0.08f;
};
