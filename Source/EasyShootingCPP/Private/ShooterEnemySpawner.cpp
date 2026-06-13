#include "ShooterEnemySpawner.h"
#include "ShooterEnemy.h"
#include "ShooterGameState.h"

#include "Kismet/GameplayStatics.h"

AShooterEnemySpawner::AShooterEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AShooterEnemySpawner::BeginPlay()
{
	Super::BeginPlay();

	if (CenterPosition.IsNearlyZero())
	{
		CenterPosition = GetActorLocation();
	}
}

void AShooterEnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentTime += DeltaTime;
	
	float Difficult = 0.0f;
	if (AShooterGameState* GameState = Cast<AShooterGameState>(UGameplayStatics::GetGameState(this)))
	{
		Difficult = GameState->Difficult;
	}

	const float CurrentSpawnTime = FMath::Max(SpawnTime - Difficult * 0.01f,MinSpawnTime);

	if (CurrentTime > CurrentSpawnTime)
	{
		if (EnemyClass)
		{
			GetWorld()->SpawnActor<AShooterEnemy>(EnemyClass, GetSpawnLocation(), FRotator::ZeroRotator);
		}

		CurrentTime = 0.0f;
	}
}

FVector AShooterEnemySpawner::GetSpawnLocation() const
{
	const float RandomAngle = FMath::RandRange(0.0f, 360.0f);
	const FRotator RandomRotator(0.0f, RandomAngle, 0.0f);
	const FVector Direction = RandomRotator.Vector();

	const float RandomRadius = FMath::RandRange(SpawnRadiusMin, SpawnRadiusMax);

	return CenterPosition + Direction * RandomRadius;
}