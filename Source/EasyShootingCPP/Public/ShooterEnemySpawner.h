// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShooterEnemySpawner.generated.h"

class AShooterEnemy;

UCLASS()
class EASYSHOOTINGCPP_API AShooterEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	AShooterEnemySpawner();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
public:
	UFUNCTION(BlueprintCallable, Category="Spawner")
	FVector GetSpawnLocation() const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawner")
	TSubclassOf<AShooterEnemy> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawner")
	float SpawnTime = 3.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawner")
	float CurrentTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawner")
	float SpawnRadiusMin = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawner")
	float SpawnRadiusMax = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawner")
	FVector CenterPosition = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawner")
	float MinSpawnTime = 0.5f;
};
